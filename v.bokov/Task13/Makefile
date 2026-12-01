CC = gcc
CFLAGS = -O2 -DDEBUG
TARGET = myshell
OBJS = shell.o promptline.o parseline.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

shell.o: shell.c shell.h
	$(CC) $(CFLAGS) -c shell.c

promptline.o: promptline.c shell.h
	$(CC) $(CFLAGS) -c promptline.c

parseline.o: parseline.c shell.h
	$(CC) $(CFLAGS) -c parseline.c

clean:
	rm -f $(TARGET) $(OBJS)

.PHONY: all clean