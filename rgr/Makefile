TARGET = hashmap

CPP = g++
CPPFLAGS = -O2 -Wall -Werror -Wextra -std=c++20 -I ../2sem-task02-smartptr
LIBS = -lgtest

SRC = $(wildcard *.cpp)
OBJ = $(patsubst %.cpp, %.o, $(SRC))

all : $(TARGET) run clean

$(TARGET) : $(OBJ)
	$(CPP) $(CPPFLAGS) $^ -o $@ $(LIBS)
	strip $(TARGET)

%.o : %.c
	$(CPP) $(CPPFLAGS) -c $^ -o $@ $(LIBS)

run: $(TARGET)
	valgrind --leak-check=full --show-leak-kinds=all ./$(TARGET)

clean:
	rm -rf *.o $(TARGET)

.PHONY: all clean
