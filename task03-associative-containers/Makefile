TARGET_1 = freq_map
TARGET_2 = freq_umap
TARGET_3 = ngspell

CPP = g++
CPPFLAGS = -Wall -Werror -Wextra -O3 -std=c++20

all: $(TARGET_1) $(TARGET_2) $(TARGET_3)

$(TARGET_1) : freq_map.cpp
	$(CPP) $(CPPFLAGS) $< -o $@

$(TARGET_2) : freq_umap.cpp
	$(CPP) $(CPPFLAGS) $< -o $@

$(TARGET_3) : ngspell.cpp
	$(CPP) $(CPPFLAGS) $< -o $@

clean :
	rm -rf $(TARGET_1) $(TARGET_2) $(TARGET_3)

.PHONY: all clean
