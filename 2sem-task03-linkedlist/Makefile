TARGET = list

CPP = g++
CPPFLAGS = -Wall -Werror -Wextra -std=c++20 -O2 -I ../2sem-task02-smartptr
LIBS = -lgtest -lgmock

SRC = $(wildcard *.cpp)
OBJ = $(patsubst %.cpp, %.o, $(SRC))

all : $(TARGET) run

$(TARGET) : $(OBJ)
	$(CPP) $(CPPFLAGS) $^ -o $@ $(LIBS)

%.o : %.c
	$(CPP) $(CPPFLAGS) -c $^ -o $@ $(LIBS)

run: $(TARGET)
	valgrind --leak-check=full ./$(TARGET) 

clean:
	rm -rf *.o $(TARGET)

.PHONY: all clean
