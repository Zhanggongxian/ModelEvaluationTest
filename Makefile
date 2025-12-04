# Makefile for Book Management System

CC = g++
CFLAGS = -std=c++11 -Wall
TARGET = BookManager
SOURCE = BookManager.cpp
all: $(TARGET)

$(TARGET): $(SOURCE)
$(TARGET): $(SOURCE)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCE)
run:
	./$(TARGET)

clean:
	rm -f $(TARGET) books.txt

.PHONY: all run clean