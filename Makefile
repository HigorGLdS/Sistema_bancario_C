CC = gcc
CFLAGS = -Wall -Wextra -g3 -I include
SRC = $(wildcard src/*.c)
OUT = src/output/sistema_bancario.exe

all:
	$(CC) $(SRC) $(CFLAGS) -o $(OUT)

run: all
	./$(OUT)

clean:
	del src\*.o
	del $(OUT) 