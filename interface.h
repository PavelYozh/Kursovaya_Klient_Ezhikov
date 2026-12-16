#pragma once
#include <boost/program_options.hpp>
#include <string>
#include "params.h"

namespace po = boost::program_options;
class UserInterface {
    po::options_description desc;   ///< описание допустимых параметров
    po::variables_map vm;     ///< ассоциативный массив результатов парсинга
    Params params; ///< распознанные параметры
public:
    UserInterface();
    /*
     argc число аргументов
     argv массив аргументов
     return true — режим вычислений; false — режим справки (-h или нет параметров)
     throw po::error при ошибках параметров (пропускается наружу для тестируемости)
     */
    bool parseArgs(int argc, const char* const* argv);
    //brief Выполнение вычислений: чтение -> сервер -> запись
    void run();
    //return строка справки о параметрах
    std::string getDescription() const;
    //return распознанные параметры
    const Params& getParams() const { return params; }
    //return путь к файлу учётных данных по умолчанию
    static std::string defaultAuthFile();
};
