CC = gcc
CFLAGS = -O2 -std=c99
TARGET = process_manager
SRC = process_manager.c

all: $(TARGET)

$(TARGET): $(SRC)
	gcc $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: all clean

