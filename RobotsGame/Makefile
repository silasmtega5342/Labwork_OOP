CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Isrc -MMD -MP
SOURCES = $(wildcard src/*.cpp src/*/*.cpp)
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = game

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(OBJECTS:.o=.d) $(TARGET) $(TARGET).exe

-include $(OBJECTS:.o=.d)

.PHONY: clean
