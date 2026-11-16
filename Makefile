CC = gcc
DEFINES = -DDEBUG -DCLKTICK -DTTICK
CFLAGS = -Wall -pthread -Wextra
CFLAGSFULL = -fsanitize=address
TARGET = main
SRCS = main.c threads.c utils.c

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) $(DEFINES) $(SRCS) -o $(TARGET)

clean:
	rm -f $(TARGET)
full:
	$(CC) $(CFLAGS) $(CFLAGSFULL) $(DEFINES) $(SRCS) -o $(TARGET)