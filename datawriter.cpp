#include "datawriter.h"
#include <fstream>
#include <stdexcept>
#include <cstdint>

DataWriter::DataWriter(const std::string& fileName) : fileName(fileName) {}

void DataWriter::write(const std::vector<float>& data) {
    std::ofstream f(fileName, std::ios::binary | std::ios::trunc);
    if (!f)
        throw std::ios_base::failure(
            "DataWriter::write: не удалось открыть файл '" + fileName + "' для записи");

    const uint32_t count = static_cast<uint32_t>(data.size());
    f.write(reinterpret_cast<const char*>(&count), sizeof count);
    if (count > 0)
        f.write(reinterpret_cast<const char*>(data.data()),
                static_cast<std::streamsize>(count) * sizeof(float));
    f.flush();
    if (!f)
        throw std::ios_base::failure("DataWriter::write: файл '" + fileName
            + "': ошибка записи " + std::to_string(count) + " результатов");
}
