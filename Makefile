CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET = lab5
SOURCES = main.c lab5.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJECTS)

%.o: %.c lab5.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET) *.dat

run: $(TARGET)
	./$(TARGET)

debug: $(TARGET)
	gdb ./$(TARGET)

test: $(TARGET)
	echo "Creating test database..."
	./$(TARGET) || true

.PHONY: all clean run debug test
