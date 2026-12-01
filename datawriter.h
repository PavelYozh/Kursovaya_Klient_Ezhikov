#pragma once
#include <string>
#include <vector>

/** Запись результатов в двоичный файл
 * Формат: uint32_t количество результатов, далее float результаты
 */
class DataWriter {
    std::string fileName; ///< имя записываемого файла
public:
    explicit DataWriter(const std::string& fileName);
    /** Записать результаты
     *  data вектор результатов
     *  throw std::ios_base::failure при ошибке открытия или записи
     */
    void write(const std::vector<float>& data);
};
