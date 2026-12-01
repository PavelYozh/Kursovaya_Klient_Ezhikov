CXX      := g++
CXXFLAGS := -std=c++17 -Wall -Wextra -O2 -MMD -MP
LDLIBS   := -lcryptopp -lboost_program_options

SRC := main.cpp interface.cpp datareader.cpp datawriter.cpp authenticator.cpp communicator.cpp
OBJ := $(SRC:.cpp=.o)
DEP := $(SRC:.cpp=.d)
BIN := vclient

all: $(BIN)

$(BIN): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $(OBJ) $(LDLIBS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(DEP) $(BIN)

-include $(DEP)

.PHONY: all clean
