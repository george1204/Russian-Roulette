# Compiler and flags
CC = g++
CFLAGS = -std=c++11 -Wall

# Source files
SRC = main.cpp Game.cpp Player.cpp Revolver.cpp

# Object files (compiled from source files)
OBJ = $(SRC:.cpp=.o)

# Executable file name
EXEC = game

# Rule to create the executable
$(EXEC): $(OBJ)
	$(CC) $(CFLAGS) -o $(EXEC) $(OBJ)

# Rule to compile source files into object files
%.o: %.cpp
	$(CC) $(CFLAGS) -c $<

# Clean up the compiled files
clean:
	rm -f $(OBJ) $(EXEC)
