# ==============================================================================
#  VaultOS 2-Stage Secure Boot - Top-Level Makefile
# ==============================================================================

# ターゲットの定義
.PHONY: all qemu real clean spl_dir kernel_dir

# デフォルトではQEMU環境のビルドと実行を行う（開発の生命線を維持）
all: qemu

# ------------------------------------------------------------------------------
#  開発用ターゲット (QEMU専用)
# ------------------------------------------------------------------------------
qemu: kernel_dir
	@echo "=========================================================="
	@echo " Launching VaultOS in QEMU (Direct DDR Load Architecture) "
	@echo "=========================================================="
	# kernelディレクトリ内のMakefileを呼び出し、QEMUを起動する
	$(MAKE) -C kernel qemu

# ------------------------------------------------------------------------------
#  実機用ターゲット (SPL + Kernel 同時生成)
# ------------------------------------------------------------------------------
real: spl_dir kernel_dir
	@echo "=========================================================="
	@echo " VaultOS 2-Stage Binaries Generated Successfully!       "
	@echo "  -> Stage 1 (SRAM): spl/spl.bin                         "
	@echo "  -> Stage 2 (DDR) : kernel/kernel.bin                   "
	@echo "=========================================================="

spl_dir:
	# splディレクトリが存在し、中にMakefileがあればビルドを実行する
	@if [ -f spl/Makefile ]; then $(MAKE) -C spl; fi

kernel_dir:
	# kernelディレクトリ内のMakefileを呼び出し、実機用バイナリをビルドする
	$(MAKE) -C kernel real

# ------------------------------------------------------------------------------
#  クリーンアップ
# ------------------------------------------------------------------------------
clean:
	@echo "Cleaning up all build artifacts..."
	$(MAKE) -C kernel clean
	@if [ -f spl/Makefile ]; then $(MAKE) -C spl clean; fi