CC = gcc
CFLAGS = -O2 -std=c99
TARGET = line_lookup_alarm
SRC = line_lookup_alarm.c

all: $(TARGET)

$(TARGET): $(SRC)
	gcc $(CFLAGS) -o $(TARGET) $(SRC)

clean:
	rm -f $(TARGET)

.PHONY: all clean

