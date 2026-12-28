CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2 -lncursesw
TARGET = sweeper
SRCS = main.cpp
OBJS = $(SRCS:.cpp=.o)

# Game Settings
WIDTH ?= 9
NERDFONT ?= 0
HEIGHT ?= 9
BOMBS ?= 10
CXX += -DWIDTH=${WIDTH} -DHEIGHT=${HEIGHT} -DBOMBS=${BOMBS} -DNERDFONT=${NERDFONT}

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
