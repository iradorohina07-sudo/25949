CC=gcc
CFLAGS=-02
TARGET=setuid_test
SRC=setuid_test.c
all: $(TARGET)
$(TARGET): $(SRC)
	gcc -O2 -o setuid_test setuid_test.c
clean:
	rm -f setuid_test
.PHONY: all clean

