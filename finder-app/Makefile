
CC = $(CROSS_COMPILE)gcc
CFLAGS = -Wall -Wextra

TARGET = writer
SRC = writer.c
OBJ = writer.o

$(TARGET): $(OBJ)
	$(CC) $^ -o $@

$(OBJ): $(SRC)
	$(CC) $(CFLAGS) -c $<

.PHONY: clean

clean:
	rm -f $(TARGET) $(OBJ)
