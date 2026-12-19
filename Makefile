CC = gcc
CFLAGS = -std=c11 -O3 -Wall -Wextra -march=native
LDFLAGS = -lm
TARGET = rmi_bench.exe
SRCS = main.c dataset.c btree.c rmi.c ui.c
OBJS = $(SRCS:.c=.o)
all: $(TARGET)
$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@
clean:
	del /Q *.o $(TARGET) 2>nul || rm -f *.o $(TARGET)
run: $(TARGET)
	.\$(TARGET)
.PHONY: all clean run