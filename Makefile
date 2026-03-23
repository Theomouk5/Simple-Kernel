ARCH = i686
CC = $(ARCH)-elf-gcc
CFLAGS = -ffreestanding -nostdlib
AS = nasm

# Folders
SRC_FOLDER = Kernel
BOOT_FOLDER = $(SRC_FOLDER)/boot
OBJ_FOLDER = $(BUILD)/obj
BUILD = build
BIN = $(BUILD)/bin
ISODIR = $(BUILD)/isodir

# Files
SRCS = $(wildcard $(SRC_FOLDER)/*.c)
BOOT = $(wildcard $(BOOT_FOLDER)/*.s)
OBJS = $(patsubst $(SRC_FOLDER)/%.c, $(OBJ_FOLDER)/%.o, $(SRCS)) \
	   $(patsubst $(BOOT_FOLDER)/%.s, $(OBJ_FOLDER)/%.o, $(BOOT))
LINKER = linker.ld
EXE = $(BIN)/myos

all: $(EXE)

run: all iso
	qemu-system-i386 -cdrom build/bin/myos.iso

iso: all
	mkdir -p $(ISODIR)/boot/grub
	mv $(EXE) $(ISODIR)/boot/myos
	cp grub.cfg $(ISODIR)/boot/grub/grub.cfg
	grub-mkrescue -o $(EXE).iso $(ISODIR)

$(EXE): $(OBJS)
	$(CC) $(CFLAGS) -T $(LINKER) $(OBJS) -o $(BIN)/myos

$(OBJ_FOLDER)/%.o: $(SRC_FOLDER)/%.c $(OBJ_FOLDER)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ_FOLDER)/%.o: $(BOOT_FOLDER)/%.s $(OBJ_FOLDER)
	$(AS) -f elf32 $< -o $@

$(OBJ_FOLDER): $(BUILD)
	mkdir -p $</obj

$(BUILD):
	mkdir -p $(BIN)

clean:
	rm -rf $(BUILD)

.PHONY: all iso run clean
