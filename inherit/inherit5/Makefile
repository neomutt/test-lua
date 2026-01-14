# Change these paths if needed
LUA_INCLUDE = $(shell pkg-config --cflags lua)
LUA_LIBS    = $(shell pkg-config --libs lua)

CC = gcc
CFLAGS = -Wall -O2 $(LUA_INCLUDE) -fPIC
LDFLAGS = -shared $(LUA_LIBS)

SRC = inherit5.c
OBJ = $(SRC:.c=.o)

all: inherit5 inherit5.so

inherit5: $(OBJ)
	$(CC) -o $@ $^ $(LUA_LIBS)

inherit5.so: $(OBJ)
	$(CC) $(LDFLAGS) -o $@ $^

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) inherit5 inherit5.so

.PHONY: all clean

