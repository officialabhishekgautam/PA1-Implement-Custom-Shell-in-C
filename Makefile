CC = gcc
CFLAGS = -Wall -g

SRC = shell.c
TARGET = customShell

OBJ = $(SRC:.c=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)
	@echo "linking completed!"

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
	@echo "compilation completed!"

clean:
	@echo "cleaning things.."
	rm -f $(TARGET)
	@echo "cleanup completed!"

run: $(TARGET)
	@echo "starting custom shell.."
	./$(TARGET)
