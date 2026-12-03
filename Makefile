# Makefile from the DTEK-V lab 3 template (see COPYING).
# Changed by Neo Carlberg: added OPT (make OPT=-O0) for the performance analysis,
# builds every .c and .S file in this folder,
# and clean only removes *.elf.txt so it no longer deletes readme.txt.

SOURCES ?= $(wildcard *.c *.S)
OBJECTS ?= $(addsuffix .o, $(basename $(SOURCES)))
LINKER ?= ./dtekv-script.lds

TOOLCHAIN ?= riscv64-elf-
OPT ?= -O3
CFLAGS ?= -Wall -nostdlib $(OPT) -mabi=ilp32 -march=rv32imzicsr -fno-builtin -I.

build: clean main.bin

main.elf:
	$(TOOLCHAIN)gcc -c $(CFLAGS) $(SOURCES)
	$(TOOLCHAIN)ld -o $@ -T $(LINKER) $(filter-out boot.o, $(OBJECTS)) softfloat.a

main.bin: main.elf
	$(TOOLCHAIN)objcopy --output-target binary $< $@
	$(TOOLCHAIN)objdump -D $< > $<.txt

clean:
	rm -f *.o *.elf *.bin *.elf.txt

TOOL_DIR ?= ./tools
run: main.bin
	make -C $(TOOL_DIR) "FILE_TO_RUN=$(CURDIR)/$<"