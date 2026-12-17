CC = gcc
CFLAGS = -std=c11 -Wall -Wextra
SRCS = src/main.c src/board.c
TARGET = chess.exe

all: $(TARGET)

$(TARGET): $(SRCS) src/types.h src/board.h
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	del /Q $(TARGET) 2>nul || true