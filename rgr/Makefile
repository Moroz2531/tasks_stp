TARGET = hashmap

CPP = g++
CPPFLAGS = -g  -Wall -Werror -Wextra -std=c++20 -I ../2sem-task02-smartptr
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
