COMP = gcc
FLAGS = -Wall -Wextra -pedantic -std=c11

ifdef VERSION
    FLAGS += -DPROGRAM_VERSION='"$(VERSION)"'
endif

EXEC_NAME = a

ifeq ($(OS),Windows_NT)
    OUT = $(EXEC_NAME).exe
    RM = del /Q $(OUT) 2>NUL
else
    OUT = $(EXEC_NAME).out
    RM = rm -f $(OUT)
endif

all: $(OUT)

$(OUT): main.c
	$(COMP) $(FLAGS) main.c -o $(OUT)

clean:
	$(RM)

.PHONY: all clean