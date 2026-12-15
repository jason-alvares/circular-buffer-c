CC     = gcc
CFLAGS = -Wall -Wextra -Iinclude -g
BUILD  = build

all: test

$(BUILD)/test_circbuf: src/circbuf.c tests/test_circbuf.c ; mkdir -p $(BUILD) && $(CC) $(CFLAGS) src/circbuf.c tests/test_circbuf.c -o $@

test: $(BUILD)/test_circbuf ; ./$(BUILD)/test_circbuf

clean: ; rm -rf $(BUILD)

.PHONY: all test clean
