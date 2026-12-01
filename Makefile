CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Wpedantic

student_result: student_result.c
	$(CC) $(CFLAGS) -o student_result student_result.c

clean:
	rm -f student_result
