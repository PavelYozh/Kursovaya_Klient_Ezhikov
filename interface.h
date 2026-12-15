/**
 * @file interface.h
 * @brief Заголовочный файл модуля пользовательского интерфейса
 * @author Ежиков П.Д.
 * @version 1.0
 * @date 2026
 * @warning Учебный пример
 *
 * @details Модуль отвечает за разбор параметров командной строки
 *          с использованием библиотеки boost::program_options.
 *          Обрабатывает параметр справки (-h/--help) и возбуждает
 *          исключения при ошибках (po::required_option, po::unknown_option).
 */

#pragma once
#include <boost/program_options.hpp>
#include <string>
#include "params.h"

namespace po = boost::program_options;

/**
 * @class UserInterface
 * @brief Класс для разбора и валидации параметров командной строки
 * @details Реализует парсинг параметров с использованием библиотеки boost::program_options.
 *          Хранит распознанные параметры в структуре Params.
 *          Метод run() выполняет полный цикл работы программы:
 *          чтение данных → аутентификация → обмен с сервером → запись результатов.
 */
class UserInterface {
private:
    po::options_description desc;   ///< описание допустимых параметров для справки
    po::variables_map vm;           ///< ассоциативный массив результатов парсинга
    Params params;                  ///< распознанные параметры

public:
    /**
     * @brief Конструктор класса UserInterface
     * @details Инициализирует парсер с описанием всех параметров и задаёт
     *          значение authFileName по умолчанию (~/.config/vclient.conf).
     */
    UserInterface();

    /**
     * @brief Разбор параметров командной строки
     * @param[in] argc количество аргументов
     * @param[in] argv массив аргументов
     * @return true — режим вычислений; false — режим справки (-h или нет параметров)
     * @throw po::required_option если отсутствует обязательный параметр
     * @throw po::unknown_option если указан неизвестный параметр
     * @throw po::invalid_command_line_syntax при некорректном синтаксисе
     * @throw std::invalid_argument если порт равен 0
     */
    bool parseArgs(int argc, const char* const* argv);

    /**
     * @brief Выполнение вычислений: чтение → сервер → запись
     * @details Вызывается из main() после успешного parseArgs().
     *          Последовательно создаёт DataReader, Authenticator,
     *          Communicator и DataWriter, выполняя полный цикл работы.
     * @throw std::ios_base::failure при ошибках чтения/записи файлов
     * @throw std::runtime_error при ошибке аутентификации
     * @throw std::system_error при ошибках сетевого взаимодействия
     */
    void run();

    /**
     * @brief Получить строку справки
     * @return строка с описанием всех параметров программы
     */
    std::string getDescription() const;

    /**
     * @brief Получить распознанные параметры
     * @return константная ссылка на структуру Params
     */
    const Params& getParams() const { return params; }

    /**
     * @brief Получить путь к файлу учётных данных по умолчанию
     * @return путь вида ~/.config/vclient.conf
     */
    static std::string defaultAuthFile();
};
