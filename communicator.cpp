#include "communicator.h"
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <memory>
#include <stdexcept>
#include <system_error>

static constexpr long TIMEOUT_SEC = 180;             ///< аймаут приёма 3 минуты
static constexpr size_t SALT_HASH_LEN_MIN = 16 + 64; ///< минимальная длина MSG (SALT16+HASH)

/// Контекст для диагностических сообщений
static std::string ctx(const char* fn, const std::string& a, uint16_t p) {
    return std::string(fn) + " [сервер " + a + ":" + std::to_string(p) + "]: ";
}

Communicator::Communicator(const std::string& addr, uint16_t port)
    : serverAddress(addr), serverPort(port) {}

Communicator::~Communicator() {
    if (socket_fd >= 0) ::close(socket_fd);
}

void Communicator::connect() {
    const std::string C = "Communicator::connect";
    if (socket_fd >= 0)
        throw std::logic_error(C + ": соединение уже установлено");
    if (serverAddress.empty())
        throw std::invalid_argument(C + ": адрес сервера не задан");

    // --- подготовить адрес сервера (поддержка и IP, и имени хоста) ---
    addrinfo hints{};
    hints.ai_family   = AF_INET;       // IPv4
    hints.ai_socktype = SOCK_STREAM;   // TCP
    addrinfo* res = nullptr;
    const int rc = ::getaddrinfo(serverAddress.c_str(),
                                 std::to_string(serverPort).c_str(), &hints, &res);
    if (rc != 0)
        throw std::runtime_error(ctx("Communicator::connect: getaddrinfo",
                                     serverAddress, serverPort) + gai_strerror(rc));
    std::unique_ptr<addrinfo, decltype(&::freeaddrinfo)> guard(res, ::freeaddrinfo);

    // --- создать сокет ---
    socket_fd = ::socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0)
        throw std::system_error(errno, std::generic_category(),
                                ctx("Communicator::connect: socket", serverAddress, serverPort));

    const timeval tv{TIMEOUT_SEC, 0};
    if (::setsockopt(socket_fd, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv) < 0 ||
        ::setsockopt(socket_fd, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof tv) < 0)
        throw std::system_error(errno, std::generic_category(),
                                ctx("Communicator::connect: setsockopt", serverAddress, serverPort));

    // --- подготовить и привязать свой адрес ---
    std::unique_ptr<sockaddr_in> self_addr(new sockaddr_in);
    self_addr->sin_family      = AF_INET;
    self_addr->sin_port        = 0;                  // автовыбор порта
    self_addr->sin_addr.s_addr = htonl(INADDR_ANY);  // автовыбор адреса
    if (::bind(socket_fd, reinterpret_cast<const sockaddr*>(self_addr.get()),
               sizeof(sockaddr_in)) < 0)
        throw std::system_error(errno, std::generic_category(),
                                ctx("Communicator::connect: bind", serverAddress, serverPort));

    // --- установить соединение ---
    if (::connect(socket_fd, res->ai_addr, res->ai_addrlen) < 0)
        throw std::system_error(errno, std::generic_category(),
                                ctx("Communicator::connect", serverAddress, serverPort));
}

void Communicator::disconnect() {
    if (socket_fd >= 0) {
        const int rc = ::close(socket_fd);
        socket_fd = -1;
        if (rc < 0)
            throw std::system_error(errno, std::generic_category(),
                                    "Communicator::disconnect: close");
    }
}

void Communicator::sendAll(const void* buf, size_t size) {
    if (socket_fd < 0) throw std::logic_error("Communicator::sendAll: нет соединения");
    const char* p = static_cast<const char*>(buf);
    size_t sent = 0;
    while (sent < size) {
        // MSG_NOSIGNAL: при обрыве соединения не получать SIGPIPE, а вернуть ошибку
        const ssize_t n = ::send(socket_fd, p + sent, size - sent, MSG_NOSIGNAL);
        if (n < 0) {
            if (errno == EINTR) continue;
            throw std::system_error(errno, std::generic_category(),
                "Communicator::sendAll: отправлено " + std::to_string(sent)
                + " из " + std::to_string(size) + " байт");
        }
        if (n == 0)
            throw std::runtime_error("Communicator::sendAll: send вернул 0, отправлено "
                                     + std::to_string(sent) + " из " + std::to_string(size));
        sent += static_cast<size_t>(n);
    }
}

void Communicator::recvAll(void* buf, size_t size) {
    if (socket_fd < 0) throw std::logic_error("Communicator::recvAll: нет соединения");
    char* p = static_cast<char*>(buf);
    size_t got = 0;
    while (got < size) {
        const ssize_t n = ::recv(socket_fd, p + got, size - got, 0);
        if (n < 0) {
            if (errno == EINTR) continue;
            throw std::system_error(errno, std::generic_category(),
                "Communicator::recvAll: получено " + std::to_string(got)
                + " из " + std::to_string(size) + " байт");
        }
        if (n == 0)
            throw std::runtime_error("Communicator::recvAll: соединение закрыто сервером, получено "
                                     + std::to_string(got) + " из " + std::to_string(size) + " байт");
        got += static_cast<size_t>(n);
    }
}

void Communicator::drainLineEnd() {
    // После OK/ERR сервер по протоколу молчит до получения счётчика векторов,
    // поэтому в буфере приёма может лежать только необязательный терминатор строки.
    // MSG_DONTWAIT исключает блокировку, MSG_PEEK — потерю байта полезной нагрузки.
    for (int i = 0; i < 2; ++i) {          // максимум "\r\n"
        char c = 0;
        const ssize_t n = ::recv(socket_fd, &c, 1, MSG_PEEK | MSG_DONTWAIT);
        if (n == 1 && (c == '\n' || c == '\r')) {
            recvAll(&c, 1);                // съедаем ровно терминатор
            continue;
        }
        break;                             // EAGAIN / 0 / полезный байт — не трогаем
    }
}

std::string Communicator::readStatus() {
    // ответ — ровно "OK" (2 байта) либо "ERR" (3 байта), без терминатора
    char buf[2] = {0, 0};
    recvAll(buf, 2);
    std::string s(buf, 2);
    if (s == "ER") { char c = 0; recvAll(&c, 1); s += c; }
    drainLineEnd();
    return s;
}

void Communicator::sendData(const void* buffer, size_t size) { sendAll(buffer, size); }
void Communicator::receiveData(void* buffer, size_t size)   { recvAll(buffer, size); }

void Communicator::authenticate(const std::string& msg) {
    if (msg.size() <= SALT_HASH_LEN_MIN)
        throw std::invalid_argument("Communicator::authenticate: некорректное MSG, длина "
                                    + std::to_string(msg.size()));
    sendAll(msg.data(), msg.size());          // шаг 4: MSG в текстовой форме
    const std::string reply = readStatus();   // шаг 5
    if (reply == "OK")  return;
    if (reply == "ERR")
        throw std::runtime_error(
            "Communicator::authenticate: сервер отклонил аутентификацию (ERR), MSG длиной "
            + std::to_string(msg.size()));
    throw std::runtime_error("Communicator::authenticate: неожиданный ответ сервера '"
                             + reply + "'");
}

std::vector<float> Communicator::sendVectors(const BinaryData& data) {
    static_assert(sizeof(float) == 4, "ТЗ 4.2.3: float должен занимать 4 байта");

    const uint32_t count = static_cast<uint32_t>(data.size());
    sendAll(&count, sizeof count);                       // шаг 6

    std::vector<float> results;
    results.reserve(count);

    for (uint32_t i = 0; i < count; ++i) {
        const uint32_t S = static_cast<uint32_t>(data[i].size());
        sendAll(&S, sizeof S);                           // шаг 7
        if (S > 0)
            sendAll(data[i].data(), static_cast<size_t>(S) * sizeof(float)); // шаг 8, одним блоком

        float res = 0.0f;
        recvAll(&res, sizeof res);                       // шаг 9
        results.push_back(res);
    }                                                    // шаг 10
    return results;
}
