/**
 * @file datawriter.h
 * @brief Модуль записи результатов в двоичный файл
 * @author Ежиков П.Д.
 * @version 1.0
 * @date 2026
 *
 * @details Формат файла результатов (ТЗ 4.2.5):
 *          - uint32_t количество результатов (4 байта);
 *          - далее N значений float (по 4 байта каждое).
 */

#pragma once
#include <string>
#include <vector>

/**
 * @class DataWriter
 * @brief Класс для записи результатов вычислений в двоичный файл
 * @details Записывает вектор float-результатов в бинарный файл.
 *          При ошибках открытия или записи возбуждает std::ios_base::failure.
 */
class DataWriter {
private:
    std::string fileName; ///< имя записываемого файла

public:
    /**
     * @brief Конструктор
     * @param[in] fileName путь к файлу результатов
     */
    explicit DataWriter(const std::string& fileName);

    /**
     * @brief Записать результаты в файл
     * @param[in] data вектор результатов (float)
     * @throw std::ios_base::failure при ошибке открытия или записи
     */
    void write(const std::vector<float>& data);
};
