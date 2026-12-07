


.DEFAULT_GOAL := all

CROSS ?= riscv64-unknown-elf-
CC := $(CROSS)gcc
LD := $(CROSS)ld
OBJCOPY := $(CROSS)objcopy
QEMU ?= qemu-system-riscv64
IMAGE ?= x4age:local
PROJECT_DIR := $(abspath $(dir $(lastword $(MAKEFILE_LIST))))




X4AGE_IN_CONTAINER ?= 0
CONTAINER_ENGINE ?= $(shell command -v podman 2>/dev/null || \
                      command -v docker 2>/dev/null || true)
NATIVE_BUILD_TOOLS := $(shell \
  command -v $(CC) >/dev/null 2>&1 && \
  command -v $(LD) >/dev/null 2>&1 && \
  command -v $(OBJCOPY) >/dev/null 2>&1 && \
  command -v python3 >/dev/null 2>&1 && echo 1 || echo 0)
NATIVE_TOOLS := $(shell \
  test "$(NATIVE_BUILD_TOOLS)" = 1 && \
  command -v $(QEMU) >/dev/null 2>&1 && echo 1 || echo 0)
ifeq ($(X4AGE_IN_CONTAINER),1)
BUILD_BACKEND := native
QEMU_BACKEND := native
else ifeq ($(NATIVE_BUILD_TOOLS),1)
BUILD_BACKEND := native
else ifneq ($(strip $(CONTAINER_ENGINE)),)
BUILD_BACKEND := container
else
BUILD_BACKEND := unavailable
endif
ifeq ($(X4AGE_IN_CONTAINER),1)
QEMU_BACKEND := native
else ifeq ($(NATIVE_TOOLS),1)
QEMU_BACKEND := native
else ifneq ($(strip $(CONTAINER_ENGINE)),)
QEMU_BACKEND := container
else
QEMU_BACKEND := unavailable
endif

BUILD := build
OBJ := $(BUILD)/obj

CFLAGS := -march=rv64imac_zicsr_zifencei -mabi=lp64 -mcmodel=medany \
          -ffreestanding -fno-stack-protector -fno-pie -nostdinc \
          -nostartfiles -nodefaultlibs -O2 -g \
          -Wall -Wextra -Wno-unused-parameter \
          -Ikernel -Iinclude -Iuser
ASFLAGS := $(CFLAGS)
LDFLAGS := -T kernel/kernel.ld -nostdlib

C_SRCS := $(wildcard kernel/*.c) $(wildcard user/*.c)
S_SRCS := $(wildcard kernel/*.S) $(wildcard user/*.S)
C_OBJS := $(patsubst %.c,$(OBJ)/%.o,$(C_SRCS))
S_OBJS := $(patsubst %.S,$(OBJ)/%.S.o,$(S_SRCS))
OBJS := $(C_OBJS) $(S_OBJS)

.PHONY: all all-native all-container qemu qemu-native qemu-container qemu-gdb qemu-smoke \
        qemu-smoke-native qemu-smoke-container test clean

all-native: $(BUILD)/kernel.elf $(BUILD)/kernel.bin $(BUILD)/fs.img

all-container:
	@echo "[X4AGE] Native RISC-V build tools not found; using $(CONTAINER_ENGINE)"
	$(CONTAINER_ENGINE) build -t $(IMAGE) $(PROJECT_DIR)
	$(CONTAINER_ENGINE) run --rm -i \
		-e X4AGE_IN_CONTAINER=1 \
		-v "$(PROJECT_DIR):/opt/x4age:Z" \
		-w /opt/x4age \
		$(IMAGE) make all-native

$(BUILD)/kernel.elf: $(OBJS) kernel/kernel.ld
	@mkdir -p $(dir $@)
	$(LD) $(LDFLAGS) -o $@ $(OBJS)

$(BUILD)/kernel.bin: $(BUILD)/kernel.elf
	$(OBJCOPY) -O binary $< $@

$(BUILD)/fs.img: tools/mkfs.py
	@mkdir -p $(dir $@)
	python3 tools/mkfs.py $@

$(OBJ)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(OBJ)/%.S.o: %.S
	@mkdir -p $(dir $@)
	$(CC) $(ASFLAGS) -c $< -o $@

qemu-native: all
	$(QEMU) -machine virt -bios none -kernel $(BUILD)/kernel.elf \
		-nographic -monitor none -serial stdio

qemu-container:
	@echo "[X4AGE] Native RISC-V tools not found; using $(CONTAINER_ENGINE)"
	$(CONTAINER_ENGINE) build -t $(IMAGE) $(PROJECT_DIR)
	$(CONTAINER_ENGINE) run --rm -it \
		-e X4AGE_IN_CONTAINER=1 \
		-v "$(PROJECT_DIR):/opt/x4age:Z" \
		-w /opt/x4age \
		$(IMAGE) make qemu-native

qemu-gdb: all
	$(QEMU) -machine virt -bios none -kernel $(BUILD)/kernel.elf \
		-nographic -monitor none -serial stdio -S -gdb tcp::26000

qemu-smoke-native: all
	sh scripts/smoke-qemu.sh

qemu-smoke-container:
	@echo "[X4AGE] Native RISC-V tools not found; using $(CONTAINER_ENGINE)"
	$(CONTAINER_ENGINE) build -t $(IMAGE) $(PROJECT_DIR)
	$(CONTAINER_ENGINE) run --rm -it \
		-e X4AGE_IN_CONTAINER=1 \
		-v "$(PROJECT_DIR):/opt/x4age:Z" \
		-w /opt/x4age \
		$(IMAGE) make qemu-smoke-native

ifeq ($(BUILD_BACKEND),native)
all: all-native
else ifeq ($(BUILD_BACKEND),container)
all: all-container
else
all:
	@echo "[X4AGE] Could not find the RISC-V build tools or Podman/Docker."
	@echo "[X4AGE] Install a container engine, then run 'make' again."
	@exit 1
endif

ifeq ($(QEMU_BACKEND),native)
qemu: qemu-native
qemu-smoke: qemu-smoke-native
else ifeq ($(QEMU_BACKEND),container)
qemu: qemu-container
qemu-smoke: qemu-smoke-container
else
qemu qemu-smoke:
	@echo "[X4AGE] Could not find the RISC-V toolchain/QEMU or Podman/Docker."
	@echo "[X4AGE] Install Podman/Docker, then run 'make qemu' again."
	@exit 1
endif

test: all
	@echo "[X4AGE] build smoke test passed"
	@command -v $(QEMU) >/dev/null 2>&1 || \
		echo "[X4AGE] QEMU not installed; run 'make qemu' in Docker"
	@sh scripts/check-assignments.sh

clean:
	rm -rf $(BUILD)
