CC=gcc
CFLAGS=-O2 -Wall -Wextra
OBJS=main.o input_module.o safe_check.o request_module.o

all: bankers

bankers: $(OBJS)
	$(CC) $(CFLAGS) -o bankers $(OBJS)

%.o: %.c bankers.h
	$(CC) $(CFLAGS) -c $<

clean:
	rm -f *.o bankers

