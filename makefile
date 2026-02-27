# Compiler and flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++11

# Target executable
TARGET = automate

# Object files
OBJS = main.o lexer.o symbole.o automate.o state.o

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

# Compile main.cpp
main.o: main.cpp lexer.h symbole.h automate.h
	$(CXX) $(CXXFLAGS) -c main.cpp

# Compile lexer.cpp
lexer.o: lexer.cpp lexer.h symbole.h
	$(CXX) $(CXXFLAGS) -c lexer.cpp

# Compile symbole.cpp
symbole.o: symbole.cpp symbole.h
	$(CXX) $(CXXFLAGS) -c symbole.cpp

# Compile automate.cpp
automate.o: automate.cpp automate.h state.h lexer.h symbole.h
	$(CXX) $(CXXFLAGS) -c automate.cpp

# Compile state.cpp
state.o: state.cpp state.h automate.h symbole.h
	$(CXX) $(CXXFLAGS) -c state.cpp

# Clean build artifacts
clean:
	rm -f $(OBJS) $(TARGET)

# Phony targets
.PHONY: all clean
