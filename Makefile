CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -MMD -MP
LDLIBS   := -lcryptopp -lboost_program_options

SRC := main.cpp interface.cpp datareader.cpp datawriter.cpp authenticator.cpp communicator.cpp
OBJ := $(SRC:.cpp=.o)
DEP := $(SRC:.cpp=.d)
BIN := vclient

MODULE_SRC := interface.cpp datareader.cpp datawriter.cpp authenticator.cpp communicator.cpp
MODULE_OBJ := $(MODULE_SRC:.cpp=.o)

TEST_SRC := tests/test_interface.cpp tests/test_files.cpp tests/test_auth.cpp tests/test_runner.cpp
TEST_OBJ := $(TEST_SRC:.cpp=.o)
TEST_BIN := run_tests

all: $(BIN)

$(BIN): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ) $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Компиляция тестов с флагом -I. чтобы найти заголовки в корне
tests/test_%.o: tests/test_%.cpp
	$(CXX) $(CXXFLAGS) -I. -c $< -o $@

tests: $(TEST_BIN)

$(TEST_BIN): $(TEST_OBJ) $(MODULE_OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(TEST_OBJ) $(MODULE_OBJ) $(LDLIBS) -lUnitTest++

clean:
	rm -f $(OBJ) $(DEP) $(BIN) $(TEST_OBJ) $(TEST_BIN)

-include $(DEP)

.PHONY: all tests clean
