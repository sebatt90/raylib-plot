
all:
	$(CC) -o plot main.c -lm -lraylib

clean:
	rm plot
