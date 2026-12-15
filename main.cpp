/**
 * @file main.cpp
 * @brief Главная функция программы-клиента vclient
 * @author Ежиков П.Д.
 * @version 1.0
 * @date 2026
 * @warning Учебный пример. Курсовая работа по дисциплине «Технологии и методы программирования».
 *
 * @details Точка входа в программу. Создаёт экземпляр UserInterface,
 *          передаёт ему управление и обрабатывает все возможные исключения:
 *          - po::required_option / po::unknown_option / po::error — ошибки параметров (код 1);
 *          - std::ios_base::failure — ошибки файлов (код 2);
 *          - std::system_error — ошибки сети (код 3);
 *          - std::invalid_argument — некорректные значения (код 1);
 *          - std::logic_error / std::runtime_error — логические ошибки (код 4);
 *          - std::exception — прочие исключения C++ (код 5);
 *          - ... — исключения неизвестного типа (код 6).
 *
 *          Диагностические сообщения содержат имя функции, значения параметров
 *          и тип ошибки (ТЗ 4.2.6).
 */

#include "interface.h"
#include <iostream>
#include <exception>
#include "interface.h"
#include <iostream>
#include <exception>

int main(int argc, char** argv) {
    try {
        UserInterface interface;
        if (interface.parseArgs(argc, argv))
            interface.run();
        else
            std::cout << interface.getDescription();   // -h или без параметров
        return 0;
    }
    catch (const po::required_option& e) {
        std::cerr << "Ошибка в функции UserInterface::parseArgs\n"
                  << "  тип: po::required_option, параметр: " << e.get_option_name() << "\n"
                  << "  справка: ключ -h\n";
        return 1;
    }
    catch (const po::unknown_option& e) {
        std::cerr << "Ошибка в функции UserInterface::parseArgs\n"
                  << "  тип: po::unknown_option, параметр: " << e.get_option_name() << "\n"
                  << "  справка: ключ -h\n";
        return 1;
    }
    catch (const po::error& e) {
        std::cerr << "Ошибка в функции UserInterface::parseArgs\n"
                  << "  тип: po::error, сообщение: " << e.what() << "\n"
                  << "  справка: ключ -h\n";
        return 1;
    }
    catch (const std::ios_base::failure& e) {
        std::cerr << "Ошибка типа std::ios_base::failure:\n  " << e.what() << "\n";
        return 2;
    }
    catch (const std::system_error& e) {
        std::cerr << "Ошибка типа std::system_error (код " << e.code() << "):\n  "
                  << e.what() << "\n";
        return 3;
    }
    catch (const std::invalid_argument& e) {
        std::cerr << "Ошибка типа std::invalid_argument:\n  " << e.what() << "\n";
        return 1;
    }
    catch (const std::logic_error& e) {
        std::cerr << "Ошибка типа std::logic_error:\n  " << e.what() << "\n";
        return 4;
    }
    catch (const std::runtime_error& e) {
        std::cerr << "Ошибка типа std::runtime_error:\n  " << e.what() << "\n";
        return 4;
    }
    catch (const std::exception& e) {
        std::cerr << "Ошибка типа std::exception:\n  " << e.what() << "\n";
        return 5;
    }
    catch (...) {
        std::cerr << "Исключение неизвестного типа\n";
        return 6;
    }
}
