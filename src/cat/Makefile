CC=gcc
CFLAGS=-std=c11 -Wall -Werror -Wextra

TARGET = s21_cat

.PHONY: all clean test

all:
	$(CC) $(CFLAGS) -o $(TARGET) s21_cat.c s21_cat.h ../common/common.c ../common/common.h

test:
	$(CC) $(CFLAGS) -o make_test_file make_test_txt.c
	chmod +x test.sh
	./make_test_file
	./test.sh
	rm test.txt
	rm make_test_file

clean:
	rm -f $(TARGET)
	rm -f make_test_file
	rm -f *.txt