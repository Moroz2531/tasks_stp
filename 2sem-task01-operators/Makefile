TARGET = operators

CPP = g++
CPPFLAGS = -Wall -Werror -Wextra -std=c++20

SRC = $(wildcard *.cpp)
OBJ = $(patsubst %.cpp, %.o, $(SRC))

all : $(TARGET)

$(TARGET) : $(OBJ)
	$(CPP) $(CPPFLAGS) $^ -o $@

%.o : %.c
	$(CPP) $(CPPFLAGS) -c $^ -o $@

clean:
	rm -rf *.o $(TARGET)

.PHONY: all clean
