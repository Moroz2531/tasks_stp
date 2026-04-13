TARGET = threadpool

CPP = g++
CPPFLAGS = -O2 -Wall -Werror -Wextra -std=c++20 -I ../2sem-task04-cyclebuf
LIBS = -lgtest

SRC = $(wildcard *.cpp)
OBJ = $(patsubst %.cpp, %.o, $(SRC))

all : $(TARGET)

$(TARGET) : $(OBJ)
	$(CPP) $(CPPFLAGS) $^ -o $@ $(LIBS)

%.o : %.c
	$(CPP) $(CPPFLAGS) -c $^ -o $@ $(LIBS)

run: $(TARGET)
	valgrind ./$(TARGET)

clean:
	rm -rf *.o $(TARGET)

.PHONY: all clean
