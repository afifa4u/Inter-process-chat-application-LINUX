
CC = gcc

CFLAGS = -Wall -Wextra -pthread

LIBS = -lrt -pthread

TARGET = chat

SOURCES = main.c queue.c shared_memory.c history.c

all:
	$(CC) $(CFLAGS) $(SOURCES) -o $(TARGET) $(LIBS)

clean:
	rm -f $(TARGET)
