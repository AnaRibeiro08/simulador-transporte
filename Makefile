CXX = g++
CXXFLAGS = -std=c++11 -Iinclude

SRC = src/main.cpp src/Transporte.cpp src/Bicicleta.cpp src/Onibus.cpp src/Uber.cpp src/Trecho.cpp src/Rota.cpp
OBJ = $(SRC:.cpp=.o)
EXEC = simulador

all: $(EXEC)

$(EXEC): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $@ $^

clean:
	rm -f src/*.o $(EXEC)
