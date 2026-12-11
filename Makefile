CC     = gcc
CFLAGS = -Wall -g -Iinclude
SRC    = $(wildcard src/*.c)
HDR    = $(wildcard include/*.h)

paging: $(SRC) $(HDR)
	$(CC) $(CFLAGS) $(SRC) -o paging

clean:
	rm -f paging

.PHONY: clean