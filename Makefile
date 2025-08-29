CC = gcc
CFLAGS = -Wall -std=c99
LDFLAGS = -lraylib -lm -ldl -lpthread -lGL -lX11

TARGET = main

all: $(TARGET)

$(TARGET): main.c
	$(CC) $(CFLAGS) main.c -o $(TARGET) $(LDFLAGS)

clean:
	rm -f $(TARGET)
