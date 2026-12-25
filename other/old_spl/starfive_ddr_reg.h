/* ==============================================================================
 * VaultOS SPL - Bare-Metal DDR Register Definitions
 * ============================================================================== */
#ifndef __STARFIVE_DDR_REG_H__
#define __STARFIVE_DDR_REG_H__

#include <stdint.h>

/* 中央制御室（SYS_CRG）および周辺回路の物理絶対アドレス */
#define JH7110_SYS_CRG      0x13020000
#define DDR_CTRL_BASE       0x13050000
#define DDR_PHY_BASE        0x13040000

/* クロック・リセット用オフセット */
#define DDR_BUS_OFFSET      0xAC
#define DDR_AXI_OFFSET      0xB0

/* U-Bootのレジスタ構造体の完全移植（生データ配列をそのまま受けるため） */
struct ddr_reg_cfg {
    uint32_t offset;
    uint32_t mask;
    uint32_t val;
    uint32_t flag;
};

/* フラグ制御用のビット定義 */
#define OFFSET_SEL          (1U << 31)
#define REG4G               (1U << 28) /* あなたの実機容量（4GB等）に合わせてフィルタ */
#define F_SET               (1U << 1)
#define F_CLRSET            (1U << 0)

/* 生ポインタを介した、コンパイラ最適化に壊されないメモリ読み書きマクロ */
#define REG_WRITE32(addr, val)    (*(volatile uint32_t *)(uintptr_t)(addr) = (uint32_t)(val))
#define REG_READ32(addr)          (*(volatile uint32_t *)(uintptr_t)(addr))

/* ======= U-Bootの元のヘッダーから、配列の組み立てに必要な定義だけを抽出して移植 ======= */
/* makefile側から 0 が流し込まれていない場合のみ、本来の値を定義する */
#ifndef REG1G
#define REG1G           (1U << 30)
#endif

#ifndef REG2G
#define REG2G           (1U << 29)
#endif

#define REG4G           (1U << 28)
#define REG8G           (1U << 27)
#define REG16G          (1U << 26)

#define REGALL          (REG1G | REG2G | REG4G | REG8G | REG16G)

#define F_ADDSET        (1U << 2)
#define F_SET           (1U << 1)
#define F_CLRSET        (1U << 0)

#define REGSETALL       (F_SET | REGALL)
#define REGCLRSETALL    (F_CLRSET | REGALL)
#define REGADDSETALL    (F_ADDSET | REGALL)

/* U-Bootの古い型名をベアメタル標準に翻訳 */
typedef uint32_t u32;
typedef uint64_t u64;


#endif /* __STARFIVE_DDR_REG_H__ */