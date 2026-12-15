/**
 * @file communicator.h
 * @brief Модуль сетевого взаимодействия с сервером
 * @author Ежиков П.Д.
 * @version 1.0
 * @date 2026
 * @warning Учебный пример
 *
 * @details Реализует клиентское TCP-соединение (IPv4) с сервером.
 *          Фазы работы: подготовка → установка → аутентификация → обмен → завершение.
 *          Таймаут приёма установлен в 180 секунд (ТЗ).
 *          Поддерживает как IP-адреса, так и имена хостов (getaddrinfo).
 */

#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <cstddef>
#include "datareader.h"   // BinaryData

/**
 * @class Communicator
 * @brief Класс клиентского TCP-соединения
 * @details Инкапсулирует сокет, адрес сервера и методы обмена данными.
 *          Копирование запрещено (delete). Гарантирует закрытие сокета
 *          в деструкторе.
 */
class Communicator {
private:
    std::string serverAddress;  ///< адрес сервера
    uint16_t    serverPort;     ///< порт сервера
    int         socket_fd = -1; ///< дескриптор сокета

    /** @brief Гарантированная отправка size байт */
    void sendAll(const void* buf, size_t size);
    /** @brief Гарантированный приём size байт */
    void recvAll(void* buf, size_t size);
    /** @brief Чтение ответа сервера (OK/ERR) */
    std::string readStatus();
    /** @brief Неблокирующий дренаж терминатора строки (\r\n) */
    void drainLineEnd();

public:
    /**
     * @brief Конструктор
     * @param[in] addr адрес сервера (IPv4 или hostname)
     * @param[in] port порт сервера
     */
    Communicator(const std::string& addr, uint16_t port);

    /** @brief Деструктор — закрывает сокет, если соединение открыто */
    ~Communicator();

    Communicator(const Communicator&)            = delete;
    Communicator& operator=(const Communicator&) = delete;

    /**
     * @brief Создать сокет, привязать свой адрес, установить соединение
     * @throw std::logic_error если соединение уже установлено
     * @throw std::invalid_argument если адрес сервера не задан
     * @throw std::system_error при ошибках socket/bind/connect/setsockopt
     * @throw std::runtime_error при ошибках getaddrinfo
     */
    void connect();

    /**
     * @brief Завершить соединение (close)
     * @throw std::system_error при ошибке close
     */
    void disconnect();

    /**
     * @brief Отправить MSG и получить ответ сервера
     * @param[in] msg сообщение аутентификации (LOGIN||SALT16||HASH)
     * @throw std::invalid_argument если MSG некорректной длины
     * @throw std::runtime_error при ответе ERR или неожиданном ответе
     */
    void authenticate(const std::string& msg);

    /** @brief Низкоуровневая отправка */
    void sendData(const void* buffer, size_t size);
    /** @brief Низкоуровневый приём */
    void receiveData(void* buffer, size_t size);

    /**
     * @brief Передать векторы (шаги 6-8 ТЗ) и собрать результаты (шаг 9)
     * @param[in] data набор векторов
     * @return вектор результатов (по одному float на вектор)
     * @throw std::system_error при ошибках отправки/приёма
     */
    std::vector<float> sendVectors(const BinaryData& data);

    /** @brief Получить дескриптор сокета (для модульных тестов) */
    int getSocket() const { return socket_fd; }
};
