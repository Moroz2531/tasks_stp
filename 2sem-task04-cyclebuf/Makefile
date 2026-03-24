TARGET = cyclebuf

CPP = g++
CPPFLAGS = -Wall -Werror -Wextra -std=c++20 -O2
LIBS = -lgtest -lgmock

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
