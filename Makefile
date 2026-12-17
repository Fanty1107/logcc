CXX      := g++
CXXFLAGS := -std=c++23 -Wall -Wextra -I./include
LDFLAGS = -L./build -Wl,-rpath,'$$ORIGIN'
LDLIBS = -lLogcc
TARGET := build/teste

all: $(TARGET)

$(TARGET): example.cpp build/libLogcc.so
	$(CXX) $(CXXFLAGS) example.cpp $(LDFLAGS) $(LDLIBS) -o $@

run:
	./build/teste

clean:
	rm -rf build
	mkdir build
