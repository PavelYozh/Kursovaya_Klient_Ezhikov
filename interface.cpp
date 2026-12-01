#include "interface.h"
#include "datareader.h"
#include "datawriter.h"
#include "communicator.h"
#include "authenticator.h"
#include <sstream>
#include <cstdlib>
#include <stdexcept>

std::string UserInterface::defaultAuthFile() {
    const char* home = std::getenv("HOME");
    return std::string(home ? home : ".") + "/.config/vclient.conf";
}

UserInterface::UserInterface() : desc("Allowed options") {
    params.authFileName = defaultAuthFile();
    desc.add_options()
        ("help,h",    "Справка о параметрах")
        ("address,a", po::value<std::string>(&params.serverAddress)->required(),
                      "Сетевой адрес сервера (обязательный)")
        ("port,p",    po::value<uint16_t>(&params.serverPort)->default_value(33333),
                      "Порт сервера (умолчание 33333)")
        ("input,i",   po::value<std::string>(&params.inputFileName)->required(),
                      "Файл исходных данных (обязательный)")
        ("output,o",  po::value<std::string>(&params.outputFileName)->required(),
                      "Файл результатов (обязательный)")
        ("auth,c",    po::value<std::string>(&params.authFileName)->default_value(defaultAuthFile()),
                      "Файл LOGIN:PASSWORD (умолчание ~/.config/vclient.conf)");
}

bool UserInterface::parseArgs(int argc, const char* const* argv) {
    vm.clear();
    po::store(po::parse_command_line(argc, argv, desc), vm);
    // справка при запуске без параметров и при параметре -h.
    // Обрабатывается ДО notify(), иначе required_option бросит исключение.
    if (argc <= 1 || vm.count("help")) return false;
    po::notify(vm);   // бросает po::error — пропускаем наружу (тестируемость)
    if (params.serverPort == 0)
        throw std::invalid_argument(
            "UserInterface::parseArgs: недопустимое значение параметра port=0");
    return true;
}

std::string UserInterface::getDescription() const {
    std::ostringstream ss;
    ss << "Программная реализация сетевого клиента (vclient)\n"
       << "Использование: vclient -a <адрес> -i <файл> -o <файл> [-p порт] [-c файл]\n"
       << desc;
    return ss.str();
}

void UserInterface::run() {
    DataReader reader(params.inputFileName);
    auto data = reader.read();

    Authenticator auth(params.authFileName);
    auth.loadCredentials();
    const std::string msg = auth.formMessage();   // MSG = LOGIN||SALT16||HASH

    Communicator comm(params.serverAddress, params.serverPort);
    comm.connect();
    comm.authenticate(msg);
    auto results = comm.sendVectors(data);
    comm.disconnect();

    DataWriter writer(params.outputFileName);
    writer.write(results);
}
