CC = gcc
CFLAGS = -DDEBUG -Wall -pthread -Wextra
TARGET = main
SRCS = main.c threads.c

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)