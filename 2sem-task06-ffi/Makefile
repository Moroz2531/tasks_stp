TARGET_SHARED_LIB = instructions.so

CFLAGS = -Wall -Werror -Wextra -O2 -std=c++20

all : $(TARGET_SHARED_LIB)

$(TARGET_SHARED_LIB) : instructions-c.cpp instructions.cpp
	g++ $(CFLAGS) $^ -fPIC -shared -o $@

clean:
	rm -rf $(TARGET_SHARED_LIB)
