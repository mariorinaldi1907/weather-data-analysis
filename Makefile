CXX      ?= clang++
CXXFLAGS ?= -std=c++17 -Wall -Wextra -O2
SRCS     := $(wildcard *.cpp)
TARGET   := weatherAnalysis

all: $(TARGET) data.csv

$(TARGET): $(SRCS) $(wildcard *.h)
	$(CXX) $(CXXFLAGS) $(SRCS) -o $@

data.csv: data.csv.gz
	gunzip -k -f data.csv.gz

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all run clean
