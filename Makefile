# Name of the executable
TARGET = tucp

# Compiler and flags
CC = gcc
CFLAGS = -Wall -Werror

# Default rule: build the program
$(TARGET): tucp.c
	$(CC) $(CFLAGS) -o $(TARGET) tucp.c

# Clean rule: delete compiled files
clean:
	rm -f $(TARGET)
