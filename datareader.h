#pragma once
#include <string>
#include <vector>

//Тип данных: набор числовых векторов
using BinaryData = std::vector<std::vector<float>>;
class DataReader {
    std::string fileName; ///< имя читаемого файла
public:
    explicit DataReader(const std::string& fileName);
    /** Читать все векторы
     *  return набор векторов
     *  throw std::ios_base::failure при ошибке открытия, чтения или структуры файла
     */
    BinaryData read();
};
