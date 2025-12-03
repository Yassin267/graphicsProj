CXX = clang++
CXXFLAGS = -std=c++17 -Wall -Wextra -I./include
LDFLAGS = -framework GLUT -framework OpenGL -framework Cocoa

# Source files
SOURCES = src/main.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = graphics_app

# Default target
all: $(TARGET)

# Build executable
$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) -o $@ $^ $(LDFLAGS)
	@echo "✓ Build complete: $(TARGET)"

# Compile source files
%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Run the application
run: $(TARGET)
	./$(TARGET)

# Clean build artifacts
clean:
	rm -f $(OBJECTS) $(TARGET)
	@echo "✓ Clean complete"

# Rebuild
rebuild: clean all

.PHONY: all run clean rebuild
