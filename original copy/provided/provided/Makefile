CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -c 

# Target executable
TARGET = scanner_test

# Object files
OBJS = scanner.o driver.o

# Default target
all: $(TARGET)

# Link object files to create executable
$(TARGET): $(OBJS)
	$(CC) -o $(TARGET) $(OBJS)

# Compile scanner.c
scanner.o: scanner.c scanner.h
	$(CC) $(CFLAGS) scanner.c

# Compile driver.c
driver.o: driver.c scanner.h
	$(CC) $(CFLAGS) driver.c

# Clean build files
clean:
	rm -f $(OBJS) $(TARGET)

.PHONY: all clean test