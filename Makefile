CC = aarch64-linux-gnu-gcc
CFLAGS = -Wall -s

all: hello temp led canhbao

%: %.c
	$(CC) $(CFLAGS) $< -o $@

clean:
	rm -f hello temp led canhbao
