# アーキテクチャに応じたフラグ設定
ENDIAN_FLAGS = -mlittle-endian

# --- 設定 ---
CC = riscv64-linux-gnu-gcc
OBJCOPY = riscv64-linux-gnu-objcopy
LD = riscv64-linux-gnu-ld

# コンパイルフラグ
CFLAGS_BASE = $(ENDIAN_FLAGS) -g -nostdlib -static -march=rv64gc_zifencei_zihintpause -mabi=lp64d \
              -mcmodel=medany -fno-stack-protector -fno-builtin

# 🧱 【修正】今回のシンプル構成に必要な最小限のオブジェクトファイルのみに厳選
OBJS = start.o kernel.o common.o hardware_control.o uart.o cli.o mmu.o

.PHONY: all qemu real fit_image clean

TARGET ?= REAL

# 💡 今回は実機（REAL）をメインに据え、リンカスクリプトはシンプルに linker.ld に統一
ifeq ($(TARGET), QEMU)
    LDSCRIPT = linker.ld
    CFLAGS   = $(CFLAGS_BASE) -DCONFIG_QEMU
else
    LDSCRIPT = linker.ld
    CFLAGS   = $(CFLAGS_BASE) -DCONFIG_REAL
endif

LDFLAGS = -T $(LDSCRIPT) -Wl,--build-id=none

all:
	@echo "=========================================================="
	@echo "🚀 Please command with target specification:"
	@echo "   make real  --> Build everything and generate u-boot.itb"
	@echo "   make clean --> Remove all generated object/image files"
	=========================================================="

qemu:
	$(MAKE) fit_image TARGET=QEMU

real:
	$(MAKE) fit_image TARGET=REAL

# 🛠️ 1. 【機能追加】kernel.bin ができたら、自動的に mkimage を走らせて u-boot.itb を作る
fit_image: kernel.bin
	@echo "--- [$(TARGET) Mode] Generating FIT Image (u-boot.itb) ---"
	mkimage -f image.its u-boot.itb
	@echo "✨ Build and FIT Image creation Complete! Ready for SD card or GDB load. ✨"

# 2. kernel.elf から純粋なバイナリ（kernel.bin）を抽出
kernel.bin: kernel.elf
	$(OBJCOPY) -O binary kernel.elf kernel.bin

# 3. C言語 / アセンブリのソースから ELF ファイルをビルド
kernel.elf: $(OBJS) $(LDSCRIPT)
	$(CC) $(CFLAGS) $(LDFLAGS) -o kernel.elf $(OBJS)

# 4. Cファイルのコンパイルルール
%.o: %.c Makefile
	$(CC) $(CFLAGS) -c $< -o $@

# 5. アセンブリファイルのコンパイルルール
%.o: %.S Makefile
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f *.o *.elf *.bin *.itb
	@echo "🧹 Clean completed."