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
