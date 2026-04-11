TARGET = cyclebuf

CPP = g++
CPPFLAGS = -O2 -Wall -Werror -Wextra -std=c++20

SRC = $(wildcard *.cpp)
OBJ = $(patsubst %.cpp, %.o, $(SRC))

all : $(TARGET)

$(TARGET) : $(OBJ)
	$(CPP) $(CPPFLAGS) $^ -o $@ $(LIBS)
	strip $(TARGET)

%.o : %.c
	$(CPP) $(CPPFLAGS) -c $^ -o $@ $(LIBS)

run: $(TARGET)
	valgrind ./$(TARGET)

clean:
	rm -rf *.o $(TARGET)

.PHONY: all clean
