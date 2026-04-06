
---

# ✅ **Makefile (Final Working Version)**

```makefile
CXX = g++
CXXFLAGS = -std=c++17 -Wall

SRC = src/FileSearchEngine.cpp src/main.cpp
OBJ = $(SRC:.cpp=.o)

TARGET = FileSearchEngine

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJ)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -Iinclude -c $< -o $@

clean:
	rm -f $(OBJ) $(TARGET)
