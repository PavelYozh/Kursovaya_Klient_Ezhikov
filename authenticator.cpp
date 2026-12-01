#include "authenticator.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <cstdint>
#include <cryptopp/osrng.h>
#include <cryptopp/sha.h>
#include <cryptopp/hex.h>
#include <cryptopp/filters.h>

namespace CPP = CryptoPP;

static constexpr size_t SALT_HEX_LEN = 16; ///< 16 hex-цифр = 64 бита
static constexpr size_t HASH_HEX_LEN = 64; ///< SHA-256: 32 байта = 64 hex-цифры

Authenticator::Authenticator(const std::string& authFile) : authFile(authFile) {}

void Authenticator::loadCredentials() {
    std::ifstream f(authFile);
    if (!f)
        throw std::ios_base::failure(
            "Authenticator::loadCredentials: не удалось открыть файл '" + authFile + "'");

    std::string line;
    bool got = false;
    while (std::getline(f, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back(); // защита от CRLF
        if (!line.empty()) { got = true; break; }
    }
    if (!got)
        throw std::runtime_error(
            "Authenticator::loadCredentials: файл '" + authFile + "' пуст");

    const size_t pos = line.find(':');
    if (pos == std::string::npos)
        throw std::runtime_error("Authenticator::loadCredentials: файл '" + authFile
                                 + "': ожидается формат LOGIN:PASSWORD, ':' не найден");
    login    = line.substr(0, pos);
    password = line.substr(pos + 1);
    if (login.empty() || password.empty())
        throw std::runtime_error("Authenticator::loadCredentials: файл '" + authFile
                                 + "': пустой LOGIN или PASSWORD");
}

std::string Authenticator::generateSalt() {
    // случайное число разрядностью 64 бита
    uint64_t salt = 0;
    CPP::AutoSeededRandomPool prng;
    prng.GenerateBlock(reinterpret_cast<CPP::byte*>(&salt), sizeof salt);

    // ровно 16 hex-цифр, дополнение слева нулями, допустимые цифры 0-9 A-F
    std::ostringstream ss;
    ss << std::uppercase << std::hex << std::setfill('0') << std::setw(SALT_HEX_LEN) << salt;
    salt16 = ss.str();
    return salt16;
}

std::string Authenticator::computeHash(const std::string& salt) const {
    // Проверки длины соли здесь нет намеренно: функция чистая,
    // ограничение «16 цифр» контролируется в formMessage()
    std::string hash16;
    CPP::SHA256 sha256;
    CPP::StringSource(salt + password, true,
        new CPP::HashFilter(sha256,
            new CPP::HexEncoder(new CPP::StringSink(hash16), true))); // true = верхний регистр
    return hash16;
}

std::string Authenticator::formMessage() {
    if (login.empty() || password.empty())
        throw std::logic_error(
            "Authenticator::formMessage: учётные данные не загружены (вызовите loadCredentials)");
    generateSalt();                                    // новая соль на каждый сеанс
    if (salt16.size() != SALT_HEX_LEN)
        throw std::runtime_error("Authenticator::formMessage: неверная длина соли: "
                                 + std::to_string(salt16.size()));
    const std::string hash16 = computeHash(salt16);
    if (hash16.size() != HASH_HEX_LEN)
        throw std::runtime_error("Authenticator::formMessage: неверная длина хеша: "
                                 + std::to_string(hash16.size()));
    return login + salt16 + hash16;
}
