#include "datareader.h"
#include <fstream>
#include <stdexcept>
#include <cstdint>

static_assert(sizeof(float) == 4,    "ТЗ 4.2.2: float должен занимать 4 байта");
static_assert(sizeof(uint32_t) == 4, "ТЗ 4.2.2: uint32_t должен занимать 4 байта");

DataReader::DataReader(const std::string& fileName) : fileName(fileName) {}

BinaryData DataReader::read() {
    std::ifstream f(fileName, std::ios::binary);
    if (!f)
        throw std::ios_base::failure(
            "DataReader::read: не удалось открыть файл '" + fileName + "'");

    f.seekg(0, std::ios::end);
    const std::streamoff fileSize = static_cast<std::streamoff>(f.tellg());
    f.seekg(0, std::ios::beg);

    auto readU32 = [&](const char* what) -> uint32_t {
        uint32_t v = 0;
        f.read(reinterpret_cast<char*>(&v), sizeof v);
        if (!f)
            throw std::ios_base::failure("DataReader::read: файл '" + fileName
                + "': ошибка чтения поля " + what + " (размер файла "
                + std::to_string(fileSize) + " байт)");
        return v;
    };
    auto left = [&]() -> std::streamoff {
        return fileSize - static_cast<std::streamoff>(f.tellg());
    };

    const uint32_t N = readU32("N (число векторов)");
    // на каждый вектор нужно минимум 4 байта (поле S)
    if (static_cast<std::streamoff>(N) * 4 > left())
        throw std::ios_base::failure("DataReader::read: файл '" + fileName
            + "': неверная структура, N=" + std::to_string(N)
            + " не соответствует размеру файла " + std::to_string(fileSize));

    BinaryData data;
    data.reserve(N);

    for (uint32_t i = 0; i < N; ++i) {
        const uint32_t S = readU32(("S (размер вектора " + std::to_string(i) + ")").c_str());
        if (static_cast<std::streamoff>(S) * 4 > left())
            throw std::ios_base::failure("DataReader::read: файл '" + fileName
                + "': неверная структура, вектор " + std::to_string(i)
                + ": S=" + std::to_string(S)
                + ", доступно байт: " + std::to_string(left()));

        std::vector<float> v(S);
        if (S > 0) {
            f.read(reinterpret_cast<char*>(v.data()),
                   static_cast<std::streamsize>(S) * sizeof(float));
            if (!f)
                throw std::ios_base::failure("DataReader::read: файл '" + fileName
                    + "': ошибка чтения значений вектора " + std::to_string(i));
        }
        data.push_back(std::move(v));
    }
    return data;
}
