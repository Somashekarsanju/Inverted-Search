# Compiler
CC = gcc

# Compiler flags
CFLAGS = -Wall -Wextra -g

# Target executable name
TARGET = inverted_search

# Source files
SRC = main.c display.c search.c save.c read_validate.c create_database.c update.c

# Object files
OBJ = $(SRC:.c=.o)

# Default rule
all: $(TARGET)

# Link object files to make the final executable
$(TARGET): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(TARGET)
	@echo "✅ Build complete: $(TARGET)"

# Compile .c to .o
%.o: %.c main.h
	$(CC) $(CFLAGS) -c $< -o $@

# Clean object and executable files
clean:
	rm -f $(OBJ) $(TARGET)
	@echo "🧹 Cleaned all build files"

# Rebuild everything
rebuild: clean all