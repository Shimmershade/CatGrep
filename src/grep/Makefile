CC=gcc
CFLAGS=-std=c11 -Wall -Werror -Wextra

TARGET = s21_grep

all:
	$(CC) $(CFLAGS) -o $(TARGET) ../common/common.c ../common/common.h s21_grep.c s21_grep.h 

test:
	chmod +x test.sh
	./test.sh

clean:
	rm -f $(TARGET)
	rm -f *.txt