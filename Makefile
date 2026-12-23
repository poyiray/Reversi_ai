CXX			:= g++
CXXFLAGS	:= -std=c++20 -O3 -march=native -Wall -Wextra
DEBUGFLAGS	:= -std=c++20 -g -O0 -fsanitize=address,undefined -Wall -Wextra

TARGET		:= reversi
SRCS		:= src/main.cpp
HEADERS		:= src/board.hpp

.PHONY: all run debug clean

$(TARGET): $(SRCS) $(HEADERS)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $@

debug: $(SRCS) $(HEADERS)
	$(CXX) $(DEBUGFLAGS) $(SRCS) -o $(TARGET)_debug

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET)_debug