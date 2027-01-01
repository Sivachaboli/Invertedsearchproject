CC = gcc
CFLAGS = -Wall -Wextra -Werror -std=c11 -g
TARGET = inverted_search
SOURCES = main.c create_database.c search.c display.c save_load.c
OBJECTS = $(SOURCES:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $(TARGET)

%.o: %.c inverted_search.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJECTS) $(TARGET)

.PHONY: all clean
