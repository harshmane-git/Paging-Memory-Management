CC     = gcc
CFLAGS = -Wall -g -Iinclude
SRC    = $(wildcard src/*.c)

paging: $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o paging

clean:
	rm -f paging

.PHONY: clean
