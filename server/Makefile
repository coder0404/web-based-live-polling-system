CC = gcc
CFLAGS = -Wall -Wextra -g -O2 -Iinclude
LDFLAGS = -lssl -lcrypto -lsqlite3 -pthread

SRCS = src/main.c src/network.c src/websocket.c src/database.c src/poll.c
OBJS = $(SRCS:.c=.o)
TARGET = polling_server

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) -o $@ $(OBJS) $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)
