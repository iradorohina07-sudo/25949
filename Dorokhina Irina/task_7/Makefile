CC = gcc
CFLAGS = -O2 -std=c99
TARGET = line_lookup_mmap
SRC = line_lookup_mmap.c

all: $(TARGET)

$(TARGET): $(SRC)
	gcc $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: all clean

