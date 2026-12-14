CROSS ?= aarch64-linux-gnu-
CC := $(CROSS)gcc
QEMU_SYS ?= qemu-system-aarch64
CFLAGS := -O2 -mcpu=cortex-a57 -mgeneral-regs-only -mno-outline-atomics -ffixed-x18 -mstrict-align \
          -ffreestanding -fno-stack-protector -fno-builtin -fno-pic -Wall -Wextra
SRCS := test_boot.S el1_glue.S el1_glue.c ../lse_emul.c test_main.c

test.elf: $(SRCS) el1_glue.h ../lse_emul.h
	$(CC) $(CFLAGS) -nostdlib -static -no-pie -Wl,-Ttext=0x40080000 -Wl,--build-id=none $(SRCS) -o $@

test: test.elf
	@timeout 30 $(QEMU_SYS) -M virt -cpu cortex-a57 -nographic -monitor none -serial stdio -kernel test.elf > out.txt
	@cat out.txt; grep -q "^RESULT: PASS" out.txt

clean:
	rm -f test.elf out.txt
.PHONY: test clean
