C := gcc
CFLAGS := -O3 -Wall -Wextra -Wpedantic -lespeak-ng
TARGET := binary/app
SRC := src/main.c

all: $(TARGET)

$(TARGET): $(SRC)
	mkdir -p binary
	$(C) $(SRC) -o $(TARGET) $(CFLAGS)

strip: $(TARGET)
	strip $(TARGET)

clean:
	rm -f $(TARGET)

.PHONY: all strip clean
