#include <UnitTest++/UnitTest++.h>
#include "interface.h"
#include <string>

SUITE(HelpTest) {

TEST(Test_1_1) {
    UserInterface ui;
    const char* argv[] = {"vclient", "-h", nullptr};
    CHECK(!ui.parseArgs(2, argv));
    CHECK(!ui.getDescription().empty());
}

TEST(Test_1_2) {
    UserInterface ui;
    const char* argv[] = {"vclient", "--help", nullptr};
    CHECK(!ui.parseArgs(2, argv));
    CHECK(!ui.getDescription().empty());
}

TEST(Test_1_3) {
    UserInterface ui;
    const char* argv[] = {"vclient", "-h", "-a", "localhost", nullptr};
    CHECK(!ui.parseArgs(4, argv));
    CHECK(!ui.getDescription().empty());
}

TEST(Test_1_4) {
    UserInterface ui;
    const char* argv[] = {"vclient", "-a", "localhost", "-h", nullptr};
    CHECK(!ui.parseArgs(4, argv));
    CHECK(!ui.getDescription().empty());
}

}

SUITE(WorkParamsTest) {

TEST(Test_2_1) {
    UserInterface ui;
    const char* argv[] = {"vclient", "-a", "localhost", "-i", "in.bin", "-o", "out.bin", nullptr};
    CHECK(ui.parseArgs(7, argv));
    CHECK_EQUAL(std::string("localhost"), ui.getParams().serverAddress);
    CHECK_EQUAL(std::string("in.bin"), ui.getParams().inputFileName);
    CHECK_EQUAL(std::string("out.bin"), ui.getParams().outputFileName);
    CHECK_EQUAL(33333, ui.getParams().serverPort);
}

TEST(Test_2_2) {
    UserInterface ui;
    const char* argv[] = {"vclient", "--address", "localhost", "--input", "in.bin", "--output", "out.bin", nullptr};
    CHECK(ui.parseArgs(7, argv));
    CHECK_EQUAL(std::string("localhost"), ui.getParams().serverAddress);
}

TEST(Test_2_3) {
    UserInterface ui;
    const char* argv[] = {"vclient", "-a", "localhost", "-i", "in.bin", "-o", "out.bin", "-p", "40000", nullptr};
    CHECK(ui.parseArgs(9, argv));
    CHECK_EQUAL(40000, ui.getParams().serverPort);
}

TEST(Test_2_4) {
    UserInterface ui;
    const char* argv[] = {"vclient", "-a", "localhost", "-i", "in.bin", "-o", "out.bin", "-c", "auth.conf", nullptr};
    CHECK(ui.parseArgs(9, argv));
    CHECK_EQUAL(std::string("auth.conf"), ui.getParams().authFileName);
}

}

SUITE(ExceptionTest) {

TEST(Test_3_1) {
    UserInterface ui;
    const char* argv[] = {"vclient", nullptr};
    CHECK(!ui.parseArgs(1, argv));
}

TEST(Test_3_2) {
    UserInterface ui;
    const char* argv[] = {"vclient", "-a", nullptr};
    CHECK_THROW(ui.parseArgs(2, argv), po::invalid_command_line_syntax);
}

TEST(Test_3_3) {
    UserInterface ui;
    const char* argv[] = {"vclient", "-i", "in.bin", nullptr};
    CHECK_THROW(ui.parseArgs(3, argv), po::required_option);
}

TEST(Test_3_4) {
    UserInterface ui;
    const char* argv[] = {"vclient", "-a", "localhost", "-i", "in.bin", "-o", "out.bin", "-z", nullptr};
    CHECK_THROW(ui.parseArgs(8, argv), po::unknown_option);
}

}
