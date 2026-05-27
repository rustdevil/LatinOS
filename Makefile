CC = i686-elf-gcc
CXX = i686-elf-g++
LD = i686-elf-ld
AS = nasm

# C-specific flags
CFLAGS = -ffreestanding -nostdlib -fno-builtin -fno-stack-protector -Wall -Wextra -Werror -Isrc/include -c -MMD -MP

# C++ specific flags (Added -fno-exceptions and -fno-rtti for bare-metal)
CXXFLAGS = -ffreestanding -nostdlib -fno-builtin -fno-stack-protector -fno-exceptions -fno-rtti -Wall -Wextra -Werror -Isrc/include -c -MMD -MP

LDFLAGS = -T src/arch/i386/link.ld -m elf_i386
ASFLAGS = -f elf

ISO_DIR   = iso
BUILD_DIR = build
ISO       = os.iso
KERNEL    = $(BUILD_DIR)/kernel.elf

.PHONY: all run clean

# 1. Gather C++ source files alongside C and Assembly
SRC_C   := $(shell find src -name '*.c')
SRC_CXX := $(shell find src -name '*.cpp')
SRC_S   := $(shell find src -name '*.s')

# 2. Include C++ objects in the main OBJECTS list
OBJECTS := $(patsubst src/%,$(BUILD_DIR)/src/%,$(SRC_C:.c=.o) $(SRC_CXX:.cpp=.o) $(SRC_S:.s=.o))

DEPS := $(OBJECTS:.o=.d)

all: $(ISO)

$(KERNEL): $(OBJECTS)
	$(LD) $(LDFLAGS) $(OBJECTS) -o $(KERNEL)

$(ISO): $(KERNEL)
	cp $(KERNEL) $(ISO_DIR)/boot/kernel.elf
	genisoimage -R                         \
	            -b boot/grub/stage2_eltorito \
	            -no-emul-boot              \
	            -boot-load-size 4          \
	            -A os                      \
	            -input-charset utf8        \
	            -quiet                     \
	            -boot-info-table           \
	            -o $(ISO)                  \
	            $(ISO_DIR)

run: $(ISO)
	bochs -f bochsrc.txt -q

# Pattern rule for C files
$(BUILD_DIR)/src/%.o: src/%.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $< -o $@

# 3. New Pattern rule for C++ files
$(BUILD_DIR)/src/%.o: src/%.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) $< -o $@

$(BUILD_DIR)/src/%.o: src/%.s
	@mkdir -p $(dir $@)
	$(AS) $(ASFLAGS) $< -o $@

clean:
	rm -rf $(BUILD_DIR) $(ISO) $(ISO_DIR)/boot/kernel.elf bochslog.txt

-include $(DEPS)
