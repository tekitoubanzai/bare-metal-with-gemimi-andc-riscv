# ==============================================================================
#  VaultOS SPL - Secure Boot Stage 1 Makefile
# ==============================================================================

# --- アーキテクチャに応じたフラグ設定 ---
ENDIAN_FLAGS = -mlittle-endian

# --- ツールチェーンの指定 ---
CC = riscv64-linux-gnu-gcc
LD = riscv64-linux-gnu-ld
OBJCOPY = riscv64-linux-gnu-objcopy

# --- コンパイルフラグ（自作SPL専用・不要なライブラリを完全遮断） ---
# --- コンパイルフラグ（1GB/2GB用の不要レジスタ行を根こそぎ自動消去して3KBの壁を突破） ---
CFLAGS = $(ENDIAN_FLAGS) -nostdlib -static \
         -march=rv64gc_zifencei -mabi=lp64d -mcmodel=medany \
         -fno-stack-protector -fno-builtin -Os \
         -fdata-sections -ffunction-sections \
         -Dstatic= \
         -DREG1G=0 -DREG2G=0

# --- リンカーの指定（専用リンカスクリプトの適用） ---
LDFLAGS = -T linker_spl.ld --build-id=none --gc-sections

# --- ビルド対象のオブジェクトファイル（重複を削り、必要なものを全網羅） ---
OBJS = spl_start.o spl_main.o ddrphy_start.o sdhci_stage2.o

# --- ビルド済みバイナリの生成フロー ---

.PHONY: all clean sign

# 1. 最終的な着地点
# ⭕ 正しいビルドフローに修正
all: starfive_spl.bin

starfive_spl.bin: starfive_spl.elf
	$(OBJCOPY) -O binary starfive_spl.elf starfive_spl.bin

starfive_spl.elf: $(OBJS)
	$(LD) $(LDFLAGS) -o starfive_spl.elf $(OBJS)

# 5. Cファイルのコンパイル共通ルール
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# 6. アセンブリファイル (.S) のコンパイル共通ルール
%.o: %.S
	$(CC) $(CFLAGS) -c $< -o $@

# --- お掃除コマンド ---
clean:
	rm -f *.o *.elf *.bin