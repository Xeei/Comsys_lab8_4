CC=gcc
CFLAGS=-Wall -Wextra -Isrc

test_registers:
	gcc $(CFLAGS) tests/test_registers.c src/registers.c -o test_registers
test_parser:
	gcc $(CFLAGS) tests/test_parser.c src/parser.c -o test_parser

