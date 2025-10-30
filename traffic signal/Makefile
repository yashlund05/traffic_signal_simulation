CC=gcc
CFLAGS=-std=c99 -O2 -Wall
SOURCES=main.c queue.c lane.c stack.c utils.c
OBJECTS=$(SOURCES:.c=.o)
TARGET=traffic_sim

all: $(TARGET)

$(TARGET): $(SOURCES)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

clean:
	rm -f $(TARGET) *.o
