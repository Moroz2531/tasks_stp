TARGET = list

CPP = g++
CPPFLAGS = -Wall -Werror -Wextra -std=c++20 -O2
LIBS = -lgtest -lgmock

SRC = $(wildcard *.cpp)
OBJ = $(patsubst %.cpp, %.o, $(SRC))

all : $(TARGET) run

$(TARGET) : $(OBJ)
	$(CPP) $(CPPFLAGS) $^ -o $@ $(LIBS)
	strip --strip-unneeded $(TARGET)

%.o : %.c
	$(CPP) $(CPPFLAGS) -c $^ -o $@ $(LIBS)

run: $(TARGET)
	valgrind ./$(TARGET) 

clean:
	rm -rf *.o $(TARGET)

.PHONY: all clean
