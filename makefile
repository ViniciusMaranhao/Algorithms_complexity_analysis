CXX = g++
CXXFLAGS = -Wall -std=c++17

SRC = main.cpp search/*.cpp sort/*.cpp
TARGET = main

all:
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)