/**
 * @file params.h
 * @brief Структура параметров командной строки
 * @author Ежиков П.Д.
 * @version 1.0
 * @date 2026
 * @warning Учебный пример. Курсовая работа по дисциплине «Технологии и методы программирования».
 *
 * @details Содержит все параметры, необходимые для работы клиента:
 *          адрес и порт сервера, пути к входному/выходному файлам
 *          и файлу аутентификации. Значения по умолчанию задаются
 *          в конструкторе UserInterface.
 */
#pragma once
#include <string>
#include <cstdint>

struct Params {
    std::string serverAddress;      ///< сетевой адрес сервера (обязательный)
    uint16_t    serverPort = 33333; ///< порт сервера, умолчание 33333
    std::string inputFileName;      ///< имя файла исходных данных (обязательный)
    std::string outputFileName;     ///< имя файла результатов (обязательный)
    std::string authFileName;       ///< файл LOGIN:PASSWORD, умолчание ~/.config/vclient.conf
};
