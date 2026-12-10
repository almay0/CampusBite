CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra

all:
	$(CXX) $(CXXFLAGS) -o campusbite *.cpp

clean:
	rm -f campusbite
