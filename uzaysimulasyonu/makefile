# Makefile
CC = gcc
CFLAGS = -I./include -Wall -g
SRCS = $(wildcard src/*.c)
OBJS = $(patsubst src/%.c,bin/%.o,$(SRCS))
TARGET = uzaysimulasyonu.exe
BIN_DIR = bin

.PHONY: all clean bin_dir rebuild

# Varsayılan hedef: derle ve çalıştır
all: bin_dir $(TARGET)
	@echo "Derleme tamamlandi, program calistiriliyor..."
	@./$(TARGET)

# Bin klasörünü oluştur (Windows için)
bin_dir:
	@if not exist $(BIN_DIR) mkdir $(BIN_DIR)

# Temiz derleme: her şeyi sil ve yeniden derle
rebuild: clean all

# Executable oluşturma
$(TARGET): $(OBJS)
	$(CC) -o $@ $^

# Nesne dosyalarını bin klasörüne oluşturma
bin/%.o: src/%.c
	$(CC) $(CFLAGS) -c $< -o $@

# Temizleme
clean:
	@if exist bin rd /s /q bin
	@if exist $(TARGET) del $(TARGET)