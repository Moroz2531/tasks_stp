TARGET = string_test

CPP = g++
CPPFLAGS = -Wall -Werror -Wextra -std=c++20
LIBS = -lgtest -lgmock

SRC = $(wildcard *.cpp)
OBJ = $(patsubst %.cpp, %.o, $(SRC))

all : $(TARGET)

$(TARGET) : $(OBJ)
	$(CPP) $(CPPFLAGS) $^ -o $@ $(LIBS)

%.o : %.c
	$(CPP) $(CPPFLAGS) -c $^ -o $@ $(LIBS)

clean:
	rm -rf *.o $(TARGET)

.PHONY: all clean
