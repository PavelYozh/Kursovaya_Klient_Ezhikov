#pragma once
#include <string>

/** Формирование сообщения аутентификации
 *  MSG = LOGIN || SALT16 || HASH; HASH = SHA256(SALT16 || PASSWORD)
 */
class Authenticator {
    std::string login;    ///< логин клиента
    std::string password; ///< пароль клиента (секрет)
    std::string authFile; ///< имя файла LOGIN:PASSWORD
    std::string salt16;   ///< соль: 16 hex-цифр = 64 бита
public:
    explicit Authenticator(const std::string& authFile);
    /** Читать LOGIN:PASSWORD из файла (первая непустая строка)
     *  throw std::ios_base::failure если файл не открыт
     *  throw std::runtime_error если формат нарушен
     */
    void loadCredentials();
    /// Сформировать случайную соль SALT (64 бита) как 16 hex-цифр с нулями слева
    std::string generateSalt();
    /** Вычислить HASH = SHA256(salt || PASSWORD) в hex верхнего регистра
     *  salt соль в виде hex-строки
     */
    std::string computeHash(const std::string& salt) const;
    /** Собрать MSG = LOGIN || SALT16 || HASH (без терминатора)
     *  throw std::logic_error если учётные данные не загружены
     */
    std::string formMessage();
    /// return логин (для модульных тестов)
    const std::string& getLogin() const { return login; }
    /// return соль последней сессии (для модульных тестов)
    const std::string& getSalt()  const { return salt16; }
};
