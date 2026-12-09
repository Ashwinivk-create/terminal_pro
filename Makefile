CC = gcc

CFLAGS = -Wall -Wextra -std=c11

TARGET = main.exe

SRC = $(wildcard *.c)

OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	del /Q *.o $(TARGET)

.PHONY: all clean