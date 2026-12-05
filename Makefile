# make host   -> fw_host (native x86, reference)
# make user   -> fw_user (ARM Linux, run with qemu-arm)         needs arm-linux-gnueabihf-gcc
# make bare   -> fw_bare.elf (Cortex-M3, qemu-system-arm)        needs arm-none-eabi-gcc
OPT ?= -O2
SRC = main.c sensor.c classifier.c alert.c
host: ; gcc $(OPT) -Wall $(SRC) platform_host.c -lm -o fw_host
user: ; arm-linux-gnueabihf-gcc $(OPT) -Wall $(SRC) platform_host.c -lm -o fw_user
bare: ; arm-none-eabi-gcc $(OPT) -Wall -mcpu=cortex-m3 -mthumb $(EXTRA) -ffreestanding -nostartfiles -nostdlib -T link.ld $(SRC) platform_bare.c startup.c -lgcc -o fw_bare.elf
clean: ; rm -f fw_host fw_user fw_bare.elf
