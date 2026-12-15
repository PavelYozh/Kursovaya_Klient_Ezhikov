/**
 * @file datareader.h
 * @brief Модуль чтения числовых векторов из двоичного файла
 * @author Ежиков П.Д.
 * @version 1.0
 * @date 2026
 * @warning Учебный пример
 *
 * @details Формат файла (ТЗ 4.2.2):
 *          - uint32_t N — число векторов (4 байта);
 *          - далее N векторов, каждый: uint32_t S (размер) + S значений float.
 *          Все числа в хостовом порядке байт.
 */

#pragma once
#include <string>
#include <vector>

/// Тип данных: набор числовых векторов
using BinaryData = std::vector<std::vector<float>>;

/**
 * @class DataReader
 * @brief Класс для чтения числовых векторов из двоичного файла
 * @details Открывает файл в бинарном режиме, проверяет целостность структуры
 *          (соответствие N и S реальному размеру файла) и возвращает
 *          вектор векторов float. При любой ошибке возбуждает
 *          std::ios_base::failure с диагностическим сообщением.
 */
class DataReader {
private:
    std::string fileName; ///< имя читаемого файла

public:
    /**
     * @brief Конструктор
     * @param[in] fileName путь к файлу исходных данных
     */
    explicit DataReader(const std::string& fileName);

    /**
     * @brief Читать все векторы из файла
     * @return набор векторов (BinaryData)
     * @throw std::ios_base::failure при ошибке открытия, чтения или структуры файла
     */
    BinaryData read();
};
