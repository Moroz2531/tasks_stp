TARGET_MYHEAD = myhead
TARGET_MYHEXDUMP = myhexdump

CPP = g++
CPPFLAGS = -Wall -Werror -Wextra -g -std=c++20

all: $(TARGET_MYHEAD) $(TARGET_MYHEXDUMP)

$(TARGET_MYHEAD) : myhead.cpp
	$(CPP) $(CPPFLAGS) $< -o $@

$(TARGET_MYHEXDUMP) : myhexdump.cpp
	$(CPP) $(CPPFLAGS) $< -o $@

clean :
	rm -rf $(TARGET_MYHEAD) $(TARGET_MYHEXDUMP)

.PHONY: all clean
