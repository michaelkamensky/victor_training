CC := gcc
CFLAGS := -Wall -Wextra -O2

.PHONY: all clean

all: handler signaler

handler: handler.c
	$(CC) $(CFLAGS) -o handler handler.c

signaler: sender.c
	$(CC) $(CFLAGS) -o signaler sender.c

clean:
	rm -f handler signaler
