OVMF_CODE ?= $(firstword $(wildcard \
    /usr/share/OVMF/OVMF_CODE_4M.fd \
    /usr/share/OVMF/OVMF_CODE.fd))

OVMF_VARS_TEMPLATE ?= $(firstword $(wildcard \
    /usr/share/OVMF/OVMF_VARS_4M.fd \
    /usr/share/OVMF/OVMF_VARS.fd))

OVMF_VARS := build/OVMF_VARS.fd

.DEFAULT_GOAL := all
.DELETE_ON_ERROR:

PROJECT      := autarsys
BUILD_DIR    := build
ISO_ROOT     := $(BUILD_DIR)/iso_root
KERNEL_ELF   := $(BUILD_DIR)/autarsys.elf
ISO_IMAGE    := $(BUILD_DIR)/autarsys.iso

CC           ?= gcc
HOST_CC      ?= cc
CFLAGS       := -std=gnu11 -O2 -g -Wall -Wextra -Wpedantic \
                -ffreestanding -fno-stack-protector -fno-pic -fno-pie \
                -fno-builtin -fno-asynchronous-unwind-tables -fno-unwind-tables \
                -m64 -mcmodel=kernel -mno-red-zone -mno-mmx -mno-sse -mno-sse2 \
                -Iinclude
LDFLAGS      := -nostdlib -static -no-pie -Wl,-T,linker.ld \
                -Wl,-z,max-page-size=0x1000 -Wl,-z,noexecstack -Wl,--build-id=none

SOURCES := \
    kernel/main.c \
    kernel/boot/limine_requests.c \
    kernel/arch/x86_64/io.c \
    kernel/arch/x86_64/idt.c \
    kernel/arch/x86_64/pic.c \
    kernel/arch/x86_64/serial.c \
    kernel/arch/x86_64/reboot.c \
    kernel/arch/x86_64/interrupts.S \
    kernel/drivers/ps2.c \
    kernel/input/keyboard.c \
    kernel/input/scancode_set1.c \
    kernel/input/keymap.c \
    kernel/command/parser.c \
    kernel/command/registry.c \
    kernel/command/interpreter.c \
    kernel/command/builtin/builtin.c \
    kernel/command/builtin/test.c \
    kernel/command/builtin/say.c \
    kernel/command/builtin/clear.c \
    kernel/command/builtin/color.c \
    kernel/command/builtin/info.c \
    kernel/command/builtin/help.c \
    kernel/command/builtin/command.c \
    kernel/command/builtin/char.c \
    kernel/command/builtin/reboot.c \
    kernel/command/builtin/record.c \
    kernel/command/builtin/play.c \
    kernel/console/charset.c \
    kernel/console/framebuffer.c \
    kernel/console/font5x7.c \
    kernel/console/graphics.c \
    kernel/console/system_banner.c \
    kernel/console/terminal.c \
    kernel/lib/string.c
OBJECTS := $(patsubst %.c,$(BUILD_DIR)/%.o,$(filter %.c,$(SOURCES))) \
           $(patsubst %.S,$(BUILD_DIR)/%.o,$(filter %.S,$(SOURCES)))

LIMINE_VERSION := 12.9.6
LIMINE_ARCHIVE := $(BUILD_DIR)/limine-binary.tar.gz
LIMINE_DIR     := $(BUILD_DIR)/limine-binary
LIMINE_TOOL    := $(LIMINE_DIR)/limine

QEMU           ?= qemu-system-x86_64
QEMU_MEMORY    ?= 512M
QEMU_FLAGS     ?= -machine q35 -m $(QEMU_MEMORY) -serial stdio
OVMF_CODE      ?= $(firstword $(wildcard /usr/share/OVMF/OVMF_CODE.fd /usr/share/OVMF/OVMF_CODE_4M.fd /usr/share/edk2/ovmf/OVMF_CODE.fd /usr/share/edk2/ovmf/OVMF_CODE_4M.fd))

.PHONY: all kernel iso run run-uefi clean help check-tools

all: iso

kernel: $(KERNEL_ELF)

$(BUILD_DIR)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD_DIR)/%.o: %.S
	@mkdir -p $(dir $@)
	$(CC) $(filter-out -std=gnu11,$(CFLAGS)) -c $< -o $@

$(KERNEL_ELF): $(OBJECTS) linker.ld
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) $(LDFLAGS) $(OBJECTS) -o $@
	@echo "Built $@"

$(LIMINE_ARCHIVE): | $(BUILD_DIR)
	command -v curl >/dev/null || (echo "Install curl first"; exit 1)
	curl -fL --retry 3 -o $@ https://github.com/Limine-Bootloader/Limine/releases/download/v$(LIMINE_VERSION)/limine-binary.tar.gz

$(BUILD_DIR):
	mkdir -p $@

$(LIMINE_TOOL): $(LIMINE_ARCHIVE)
	rm -rf $(LIMINE_DIR)
	mkdir -p $(BUILD_DIR)
	tar -xzf $(LIMINE_ARCHIVE) -C $(BUILD_DIR)
	$(MAKE) -C $(LIMINE_DIR) CC="$(HOST_CC)"
	test -x $(LIMINE_TOOL)

iso: $(ISO_IMAGE)

$(ISO_IMAGE): $(KERNEL_ELF) $(LIMINE_TOOL) boot/limine.conf
	rm -rf $(ISO_ROOT)
	mkdir -p $(ISO_ROOT)/boot/limine $(ISO_ROOT)/EFI/BOOT
	cp $(KERNEL_ELF) $(ISO_ROOT)/boot/autarsys.elf
	cp boot/limine.conf $(ISO_ROOT)/boot/limine/limine.conf
	cp $(LIMINE_DIR)/limine-bios.sys $(LIMINE_DIR)/limine-bios-cd.bin $(LIMINE_DIR)/limine-uefi-cd.bin $(ISO_ROOT)/boot/limine/
	cp $(LIMINE_DIR)/BOOTX64.EFI $(ISO_ROOT)/EFI/BOOT/
	xorriso -as mkisofs -R -r -J -b boot/limine/limine-bios-cd.bin \
		-no-emul-boot -boot-load-size 4 -boot-info-table \
		--efi-boot boot/limine/limine-uefi-cd.bin \
		-efi-boot-part --efi-boot-image --protective-msdos-label \
		$(ISO_ROOT) -o $@
	$(LIMINE_TOOL) bios-install $@
	@echo "Built bootable ISO: $@"

run: $(ISO_IMAGE)
	$(QEMU) $(QEMU_FLAGS) -cdrom $(ISO_IMAGE) -boot d

run-uefi: build/autarsys.iso
	@test -n "$(OVMF_CODE)" || \
	    (echo "ERROR: No se encuentra OVMF_CODE. Instala ovmf." && exit 1)

	@test -n "$(OVMF_VARS_TEMPLATE)" || \
	    (echo "ERROR: No se encuentra OVMF_VARS. Instala ovmf." && exit 1)

	@test -f "$(OVMF_VARS)" || \
	    cp "$(OVMF_VARS_TEMPLATE)" "$(OVMF_VARS)"

	qemu-system-x86_64 \
	    -machine q35 \
	    -m 512M \
	    -serial stdio \
	    -drive if=pflash,format=raw,readonly=on,file="$(OVMF_CODE)" \
	    -drive if=pflash,format=raw,file="$(OVMF_VARS)" \
	    -cdrom build/autarsys.iso

check-tools:
	@for tool in $(CC) make curl tar xorriso; do command -v $$tool >/dev/null || { echo "Missing tool: $$tool"; exit 1; }; done
	@echo "Core build tools found."

clean:
	rm -rf $(BUILD_DIR)

help:
	@echo "Targets:"
	@echo "  make kernel   - compile the freestanding kernel ELF"
	@echo "  make iso      - build a bootable Limine ISO (downloads Limine binary release)"
	@echo "  make run      - run ISO in QEMU using BIOS firmware"
	@echo "  make run-uefi - run ISO in QEMU using installed OVMF UEFI firmware"
	@echo "  make clean    - remove generated build files"
