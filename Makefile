CC = gcc
CFLAGS = -Wall -Wextra -std=c99

# Linux versions
LINUX_TARGET = readelf_demo_linux
LINUX_SOURCE = readelf_demo_linux.c
LINUX_TEST_TARGET = test_elf_linux
LINUX_TEST_SOURCE = test_elf_linux.c

# macOS versions (original)
MAC_TARGET = readelf_demo
MAC_SOURCE = readelf_demo.c
MAC_TEST_TARGET = test_elf
MAC_TEST_SOURCE = test_elf.c
DEBUG_TARGET = debug_test
DEBUG_SOURCE = debug_test.c

GENERATED_DIR = generated

# Default to Linux version
TARGET = $(LINUX_TARGET)
TEST_TARGET = $(LINUX_TEST_TARGET)

all: $(GENERATED_DIR)/$(TARGET) $(GENERATED_DIR)/$(TEST_TARGET)

# Linux targets
$(GENERATED_DIR)/$(LINUX_TARGET): $(LINUX_SOURCE) | $(GENERATED_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(GENERATED_DIR)/$(LINUX_TEST_TARGET): $(LINUX_TEST_SOURCE) | $(GENERATED_DIR)
	$(CC) $(CFLAGS) -o $@ $^

# macOS targets (optional)
$(GENERATED_DIR)/$(MAC_TARGET): $(MAC_SOURCE) | $(GENERATED_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(GENERATED_DIR)/$(MAC_TEST_TARGET): $(MAC_TEST_SOURCE) | $(GENERATED_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(GENERATED_DIR)/$(DEBUG_TARGET): $(DEBUG_SOURCE) | $(GENERATED_DIR)
	$(CC) $(CFLAGS) -o $@ $^

$(GENERATED_DIR):
	mkdir -p $(GENERATED_DIR)

clean:
	rm -rf $(GENERATED_DIR)

install: $(GENERATED_DIR)/$(TARGET)
	cp $< /usr/local/bin/

# Build Linux version specifically
linux: $(GENERATED_DIR)/$(LINUX_TARGET) $(GENERATED_DIR)/$(LINUX_TEST_TARGET)

# Build macOS version specifically  
macos: $(GENERATED_DIR)/$(MAC_TARGET) $(GENERATED_DIR)/$(MAC_TEST_TARGET)

.PHONY: all clean install linux macos