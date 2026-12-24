CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -lncurses
TARGET = sweeper
SRCS = main.cpp
OBJS = $(SRCS:.cpp=.o)

# Game Settings
WIDTH ?= 9
HEIGHT ?= 9
BOMBS ?= 10
CXX += -DWIDTH=${WIDTH} -DHEIGHT=${HEIGHT} -DBOMBS=${BOMBS}


.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)
