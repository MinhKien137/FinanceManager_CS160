# AI01

CXX ?= g++
CXXFLAGS ?= -Iinclude -std=c++17

SRC := src/main.cpp src/object.cpp src/bst.cpp src/use_tuple.cpp src/date.cpp src/stack.cpp src/hash.cpp

ifeq ($(OS),Windows_NT)
    TARGET := finance.exe
    RUN_CMD := cmd.exe /C ".\$(TARGET)"
    CLEAN_CMD := cmd.exe /C "if exist $(TARGET) del /Q $(TARGET)"
else
    TARGET := finance
    RUN_CMD := ./$(TARGET)
    CLEAN_CMD := rm -f $(TARGET)
endif

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CXX) $(CXXFLAGS) $(SRC) -o $(TARGET)

run: $(TARGET)
	$(RUN_CMD)

clean:
	$(CLEAN_CMD)