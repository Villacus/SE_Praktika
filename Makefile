CC = gcc
CFLAGS = -DDEBUG -Wall -pthread
TARGET = main
SRCS = main.c threads.c

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)