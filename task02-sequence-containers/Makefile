TARGET_YAHTZEE = yahtzee
TARGET_SOUNDEX = soundex

CPP = g++
CPPFLAGS = -Wall -Werror -Wextra -g -std=c++20

all: $(TARGET_YAHTZEE) $(TARGET_SOUNDEX)

$(TARGET_YAHTZEE) : yahtzee.cpp
	$(CPP) $(CPPFLAGS) $< -o $@

$(TARGET_SOUNDEX) : soundex.cpp
	$(CPP) $(CPPFLAGS) $< -o $@

clean :
	rm -rf $(TARGET_YAHTZEE) $(TARGET_SOUNDEX)

.PHONY: all clean