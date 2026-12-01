#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>
#include "datareader.h"   // BinaryData

/** Клиентское TCP-соединение
 *  Фазы: подготовка -> установка -> аутентификация -> обмен -> завершение
 */
class Communicator {
    std::string serverAddress;  ///< адрес сервера
    uint16_t    serverPort;     ///< порт сервера
    int         socket_fd = -1; ///< дескриптор сокета

    void sendAll(const void* buf, size_t size); ///< гарантированная отправка
    void recvAll(void* buf, size_t size);       ///< гарантированный приём
    std::string readStatus();                   ///< чтение OK/ERR
    void drainLineEnd();                        ///< неблокирующий дренаж терминатора
public:
    Communicator(const std::string& addr, uint16_t port);
    ~Communicator();
    Communicator(const Communicator&)            = delete;
    Communicator& operator=(const Communicator&) = delete;

    /// Создать сокет, привязать свой адрес, установить соединение
    void connect();
    /// Завершить соединение (close)
    void disconnect();
    /** Отправить MSG и получить ответ сервера
     *  msg сообщение аутентификации
     *  throw std::runtime_error при ответе ERR или неожиданном ответе
     */
    void authenticate(const std::string& msg);
    /// Низкоуровневая отправка
    void sendData(const void* buffer, size_t size);
    /// Низкоуровневый приём
    void receiveData(void* buffer, size_t size);
    /** Передать векторы (шаги 6-8 ТЗ) и собрать результаты (шаг 9)
     *  data набор векторов
     *  return вектор результатов
     */
    std::vector<float> sendVectors(const BinaryData& data);
    /// return дескриптор сокета (для модульных тестов)
    int getSocket() const { return socket_fd; }
};
