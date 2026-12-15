/**
 * @file authenticator.h
 * @brief Модуль аутентификации клиента
 * @author Ежиков П.Д.
 * @version 1.0
 * @date 2026
 * @warning Реализует схему SHA-256 с солью, формируемой клиентом (ТЗ 4.2.4)
 *
 * @details Схема аутентификации (формула 1 УМП):
 *          MSG = LOGIN || SALT16 || HASH,
 *          HASH = SHA256(SALT16 || PASSWORD).
 *          Соль — 64-битное случайное число, представляемое
 *          16-значным шестнадцатеричным числом с дополнением нулями слева.
 *          Допустимые цифры: 0-9, A-F (верхний регистр).
 */

#pragma once
#include <string>

/**
 * @class Authenticator
 * @brief Класс для формирования сообщения аутентификации
 * @details Читает учётные данные из файла, генерирует случайную соль,
 *          вычисляет хеш SHA-256 и формирует итоговое сообщение MSG.
 *          Использует библиотеку Crypto++ для генерации ПСП и хеширования.
 */
class Authenticator {
private:
    std::string login;     ///< логин клиента
    std::string password;  ///< пароль клиента (секрет)
    std::string authFile;  ///< имя файла LOGIN:PASSWORD
    std::string salt16;    ///< соль: 16 hex-цифр = 64 бита

public:
    /**
     * @brief Конструктор класса Authenticator
     * @param[in] authFile путь к файлу учётных данных
     */
    explicit Authenticator(const std::string& authFile);

    /**
     * @brief Читать LOGIN:PASSWORD из файла (первая непустая строка)
     * @throw std::ios_base::failure если файл не удалось открыть
     * @throw std::runtime_error если формат файла нарушен или файл пуст
     */
    void loadCredentials();

    /**
     * @brief Сформировать случайную соль SALT (64 бита) как 16 hex-цифр
     * @return строка из 16 шестнадцатеричных цифр [0-9A-F] с дополнением нулями слева
     * @details Использует генератор ПСП CryptoPP::AutoSeededRandomPool
     */
    std::string generateSalt();

    /**
     * @brief Вычислить HASH = SHA256(salt || PASSWORD) в hex верхнего регистра
     * @param[in] salt соль в виде 16-символьной hex-строки
     * @return хеш SHA-256 в виде 64-символьной hex-строки [0-9A-F]
     */
    std::string computeHash(const std::string& salt) const;

    /**
     * @brief Собрать MSG = LOGIN || SALT16 || HASH (без терминатора)
     * @return полное сообщение аутентификации
     * @throw std::logic_error если учётные данные не загружены
     *         (не был вызван loadCredentials())
     */
    std::string formMessage();

    /** @brief Получить логин (для модульных тестов) */
    const std::string& getLogin() const { return login; }

    /** @brief Получить соль последней сессии (для модульных тестов) */
    const std::string& getSalt()  const { return salt16; }
};
