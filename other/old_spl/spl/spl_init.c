#include "starfive_ddr.h"

#ifndef _STDINT_H
typedef unsigned int uint32_t;
#endif

// 最小限の型定義
typedef unsigned int u32;
typedef unsigned long uintptr_t;
// #define JH7110_DDR_CTRL_BASE 0x13800000
// #define JH7110_DDR_PHY_BASE  0x13800800
#define JH7110_DDR_CTRL_BASE 0x15700000
#define JH7110_DDR_PHY_BASE  0x13000000
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

// レジスタ操作（依存関係なし）
// 宣言ではなく、static inline 関数として直接定義を埋め込む
// これにより、コンパイラは「別の場所を探しに行く」必要がなくなります
static inline uint32_t spl_in32(uintptr_t addr) {
    return *(volatile uint32_t *)(addr);
    for(volatile int i=0; i<1000; i++); // 簡易ウェイト
}

static inline void spl_out32(uintptr_t addr, uint32_t val) {
    *(volatile uint32_t *)(addr) = val;
    for(volatile int i=0; i<1000; i++); // 簡易ウェイト
}

// 設定テーブルの構造体（そのまま使えます）
struct ddr_reg_cfg {
    u32 offset;
    u32 mask;
    u32 val;
    u32 option;
};

/* --- ここに ddr_csr_cfg や ddr_phy_cfg のテーブルを貼り付けます --- */
static const struct ddr_reg_cfg ddr_csr_cfg[] = {
	{0x0,		0x0,	0x00000001,	REGSETALL},
	{0xf00,		0x0,	0x40001030,	(OFFSET_SEL | F_SET | REG4G | REG8G)},
	// {0xf00,		0x0,	0x40001030,	(OFFSET_SEL | F_SET )},
	{0xf04,		0x0,	0x00000001,	(OFFSET_SEL | F_SET | REG4G | REG8G)},
	// {0xf04,		0x0,	0x00800001,	(OFFSET_SEL | F_SET )},
	{0xf10,		0x0,	0x00400000,	(OFFSET_SEL | REGSETALL)},
	{0xf14,		0x0,	0x043fffff,	(OFFSET_SEL | REGSETALL)},
	{0xf18,		0x0,	0x00000000,	(OFFSET_SEL | REGSETALL)},
	{0xf30,		0x0,	0x1f000041,	(OFFSET_SEL | REGSETALL)},
	{0xf34,		0x0,	0x1f000041,	(OFFSET_SEL | F_SET | REG4G | REG8G)},
	{0x110,		0x0,	0xc0000001,	(OFFSET_SEL | REGSETALL)},
	{0x114,		0x0,	0xffffffff,	(OFFSET_SEL | REGSETALL)},
	{0x10c,		0x0,	0x00000505,	REGSETALL},
	{0x11c,		0x0,	0x00000000,	REGSETALL},
	{0x500,		0x0,	0x00000201,	REGSETALL},
	{0x514,		0x0,	0x00000100,	REGSETALL},
	{0x6a8,		0x0,	0x00040000,	REGSETALL},
	{0xea8,		0x0,	0x00040000,	REGSETALL},
	{0x504,		0x0,	0x40000000,	REGSETALL}
};

static const struct ddr_reg_cfg ddr_csr_cfg1[] = {
	{0x310,		0x0,	0x00020000,	REGSETALL},
	{0x310,		0x0,	0x00020001,	REGSETALL},
	{0x600,		0x0,	0x002e0176,	REGSETALL},
	{0x604,		0x0,	0x002e0176,	REGSETALL},
	{0x608,		0x0,	0x001700bb,	REGSETALL},
	{0x60c,		0x0,	0x000b005d,	REGSETALL},
	{0x610,		0x0,	0x0005002e,	REGSETALL},
	{0x614,		0x0,	0x00020017,	REGSETALL},
	{0x618,		0x0,	0x00020017,	REGSETALL},
	{0x61c,		0x0,	0x00020017,	REGSETALL},
	{0x678,		0x0,	0x00000019,	REGSETALL},
	{0x100,		0x0,	0x000000f8,	REGSETALL},
	{0x620,		0x0,	0x03030404,	REGSETALL},
	{0x624,		0x0,	0x04030505,	REGSETALL},
	{0x628,		0x0,	0x07030884,	REGSETALL},
	{0x62c,		0x0,	0x13150401,	REGSETALL},
	{0x630,		0x0,	0x17150604,	REGSETALL},
	{0x634,		0x0,	0x00110000,	REGSETALL},
	{0x638,		0x0,	0x200a0a08,	REGSETALL},
	{0x63c,		0x0,	0x1730f803,	REGSETALL},
	{0x640,		0x0,	0x000a0c00,	REGSETALL},
	{0x644,		0x0,	0xa005000a,	REGSETALL},
	{0x648,		0x0,	0x00000000,	REGSETALL},
	{0x64c,		0x0,	0x00081306,	REGSETALL},
	{0x650,		0x0,	0x04070304,	REGSETALL},
	{0x654,		0x0,	0x00000404,	REGSETALL},
	{0x658,		0x0,	0x00000060,	REGSETALL},
	{0x65c,		0x0,	0x00030008,	REGSETALL},
	{0x660,		0x0,	0x00000000,	REGSETALL},
	{0x680,		0x0,	0x00000603,	REGSETALL},
	{0x684,		0x0,	0x01000202,	REGSETALL},
	{0x688,		0x0,	0x0413040d,	REGSETALL},
	{0x68c,		0x0,	0x20002420,	REGSETALL},
	{0x690,		0x0,	0x00140000,	REGSETALL},
	{0x69c,		0x0,	0x01240074,	REGSETALL},
	{0x6a0,		0x0,	0x00000000,	REGSETALL},
	{0x6a4,		0x0,	0x20240c00,	REGSETALL},
	{0x6a8,		0x0,	0x00040000,	REGSETALL},
	{0x4,		0x0,	0x30010006,	(F_SET | REG4G | REG8G)},
	// {0x4,		0x0,	0x10010006,	(F_SET )},
	{0xc,		0x0,	0x00000002,	REGSETALL},
	{0x4,		0x0,	0x30020000,	(F_SET | REG4G | REG8G)},
	// {0x4,		0x0,	0x10020000,	(F_SET )},
	{0xc,		0x0,	0x00000002,	REGSETALL},
	{0x4,		0x0,	0x30030031,	(F_SET | REG4G | REG8G)},
	// {0x4,		0x0,	0x10030031,	(F_SET )},
	{0xc,		0x0,	0x00000002,	REGSETALL},
	{0x4,		0x0,	0x300b0033,	(F_SET | REG4G | REG8G)},
	// {0x4,		0x0,	0x100b0033,	(F_SET )},
	{0xc,		0x0,	0x00000002,	REGSETALL},
	{0x4,		0x0,	0x30160016,	(F_SET | REG4G | REG8G)},
	// {0x4,		0x0,	0x10160016,	(F_SET )},
	{0xc,		0x0,	0x00000002,	REGSETALL},
	{0x10,		0x0,	0x00000010,	REGSETALL},
	{0x14,		0x0,	0x00000001,	REGSETALL},
};

static const struct ddr_reg_cfg ddr_csr_cfg2[] = {
	{0xb8,		0xf0ffffff,		0x3000000,	REGCLRSETALL},
	{0x84,		0xFEFFFFFF,		0x0,		REGCLRSETALL},
	{0xb0,		0xFFFEFFFF,		0x0,		REGCLRSETALL},
	{0xb0,		0xFEFFFFFF,		0x0,		REGCLRSETALL},
	{0xb4,		0xffffffff,		0x1,		REGCLRSETALL},
	{0x248,		0xffffffff,		0x3000000,	REGCLRSETALL},
	{0x24c,		0xffffffff,		0x300,		REGCLRSETALL},
	{0x24c,		0xffffffff,		0x3000000,	REGCLRSETALL},
	{0xb0,		0xffffffff,		0x100,		REGCLRSETALL},
	{0xb8,		0xFFF0FFFF,		0x30000,	REGCLRSETALL},
	{0x84,		0xFFFEFFFF,		0x0,		REGCLRSETALL},
	{0xac,		0xFFFEFFFF,		0x0,		REGCLRSETALL},
	{0xac,		0xFEFFFFFF,		0x0,		REGCLRSETALL},
	{0xb0,		0xffffffff,		0x1,		REGCLRSETALL},
	{0x248,		0xffffffff,		0x30000,	REGCLRSETALL},
	{0x24c,		0xffffffff,		0x3,		REGCLRSETALL},
	{0x24c,		0xffffffff,		0x30000,	REGCLRSETALL},
	{0x250,		0xffffffff,		0x3000000,	REGCLRSETALL},
	{0x254,		0xffffffff,		0x3000000,	REGCLRSETALL},
	{0x258,		0xffffffff,		0x3000000,	REGCLRSETALL},
	{0xac,		0xffffffff,		0x100,		REGCLRSETALL},
	{0x10c,		0xFFFFF0FF,		0x300,		REGCLRSETALL},
	{0x110,		0xFFFFFEFF,		0x0,		REGCLRSETALL},
	{0x11c,		0xFFFEFFFF,		0x0,		REGCLRSETALL},
	{0x11c,		0xFEFFFFFF,		0x0,		REGCLRSETALL},
	{0x120,		0xffffffff,		0x100,		REGCLRSETALL},
	{0x2d0,		0xffffffff,		0x300,		REGCLRSETALL},
	{0x2dc,		0xffffffff,		0x300,		REGCLRSETALL},
	{0x2e8,		0xffffffff,		0x300,		REGCLRSETALL},
};

static const struct ddr_reg_cfg ddr_csr_cfg3[] = {
	{0x100,		0x0,	0x000000e0,	REGSETALL},
	{0x620,		0x0,	0x04041417,	REGSETALL},
	{0x624,		0x0,	0x09110609,	REGSETALL},
	{0x628,		0x0,	0x442d0994,	REGSETALL},
	{0x62c,		0x0,	0x271e102b,	REGSETALL},
	{0x630,		0x0,	0x291b140a,	REGSETALL},
	{0x634,		0x0,	0x001c0000,	REGSETALL},
	{0x638,		0x0,	0x200f0f08,	REGSETALL},
	{0x63c,		0x0,	0x29420a06,	REGSETALL},
	{0x640,		0x0,	0x019e1fc1,	REGSETALL},
	{0x644,		0x0,	0x10cb0196,	REGSETALL},
	{0x648,		0x0,	0x00000000,	REGSETALL},
	{0x64c,		0x0,	0x00082714,	REGSETALL},
	{0x650,		0x0,	0x16442f0d,	REGSETALL},
	{0x654,		0x0,	0x00001916,	REGSETALL},
	{0x658,		0x0,	0x00000060,	REGSETALL},
	{0x65c,		0x0,	0x00600020,	REGSETALL},
	{0x660,		0x0,	0x00000000,	REGSETALL},
	{0x680,		0x0,	0x0c00040f,	REGSETALL},
	{0x684,		0x0,	0x03000604,	REGSETALL},
	{0x688,		0x0,	0x0515040d,	REGSETALL},
	{0x68c,		0x0,	0x20002c20,	REGSETALL},
	{0x690,		0x0,	0x00140000,	REGSETALL},
	{0x69c,		0x0,	0x01240074,	REGSETALL},
	{0x6a0,		0x0,	0x00000000,	REGSETALL},
	{0x6a4,		0x0,	0x202c0c00,	REGSETALL},
	{0x6a8,		0x0,	0x00040000,	REGSETALL},
	{0x4,		0x0,	0x30010036,	(F_SET | REG4G | REG8G)},
	// {0x4,		0x0,	0x10010036,	(F_SET )},
	{0xc,		0x0,	0x00000002,	REGSETALL},
	{0x4,		0x0,	0x3002001b,	(F_SET | REG4G | REG8G)},
	// {0x4,		0x0,	0x10010036,	(F_SET )},
	{0xc,		0x0,	0x00000002,	REGSETALL},
	{0x4,		0x0,	0x30030031,	(F_SET | REG4G | REG8G)},
	// {0x4,		0x0,	0x10030031,	(F_SET )},
	{0xc,		0x0,	0x00000002,	REGSETALL},
	{0x4,		0x0,	0x300b0066,	(F_SET | REG4G)},
	// {0x4,		0x0,	0x300b0036,	(F_SET | REG8G)},
	// {0x4,		0x0,	0x100b0066,	(F_SET )},
	{0xc,		0x0,	0x00000002,	REGSETALL},
	{0x4,		0x0,	0x30160016,	(F_SET | REG4G | REG8G)},
	// {0x4,		0x0,	0x10160016,	(F_SET )},
	{0xc,		0x0,	0x00000002,	REGSETALL},
	{0x410,		0x0,	0x00101010,	REGSETALL},
	{0x420,		0x0,	0x0c181006,	REGSETALL},
	{0x424,		0x0,	0x20200820,	REGSETALL},
	{0x428,		0x0,	0x80000020,	REGSETALL},
	{0x0,		0x0,	0x00000001,	REGSETALL},
	{0x108,		0x0,	0x00003000,	REGSETALL},
	{0x704,		0x0,	0x00000007,	REGSETALL | OFFSET_SEL},
	{0x330,		0x0,	0x09313fff,	(F_SET | REG4G | REG8G)},
	// {0x330,		0x0,	0x09311fff,	(F_SET )},
	{0x508,		0x0,	0x00000033,	(F_SET | REG4G | REG8G)},
	// {0x508,		0x0,	0x00000013,	(F_SET )},
	{0x324,		0x0,	0x00002000,	REGSETALL},
	{0x104,		0x0,	0x90000000,	REGSETALL},
	{0x510,		0x0,	0x00000100,	REGSETALL},
	{0x514,		0x0,	0x00000000,	REGSETALL},
	{0x700,		0x0,	0x00000003,	REGSETALL | OFFSET_SEL},
	{0x514,		0x0,	0x00000600,	REGSETALL},
	{0x20,		0x0,	0x00000001,	REGSETALL},
};

static const struct ddr_reg_cfg ddr_start_cfg[] = {
	{89,	0xffffff00,	0x00000051,	(OFFSET_SEL | REGCLRSETALL)},
	{78,	0xfffffcff,	0x0,		(OFFSET_SEL | REGCLRSETALL)},
	{345,	0xffffff00,	0x00000051,	(OFFSET_SEL | REGCLRSETALL)},
	{334,	0xfffffcff,	0x0,		(OFFSET_SEL | REGCLRSETALL)},
	{601,	0xffffff00,	0x00000051,	(OFFSET_SEL | REGCLRSETALL)},
	{590,	0xfffffcff,	0x0,		(OFFSET_SEL | REGCLRSETALL)},
	{857,	0xffffff00,	0x00000051,	(OFFSET_SEL | REGCLRSETALL)},
	{846,	0xfffffcff,	0x0,		(OFFSET_SEL | REGCLRSETALL)},
	{1793,	0xfffffeff,	0x0,		(OFFSET_SEL | REGCLRSETALL)},
	{1793,	0xfffcffff,	0x0,		(OFFSET_SEL | REGCLRSETALL)},
	{125,	0xfff0ffff,	0x00010000,	(OFFSET_SEL | REGCLRSETALL)},
	{102,	0xfffffffc,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{105,	0xffffffe0,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{92,	0xfffffffe,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{94,	0xffffe0ff,	0x00000200,	(OFFSET_SEL | REGCLRSETALL)},
	{96,	0xfffff0ff,	0x00000400,	(OFFSET_SEL | REGCLRSETALL)},
	{89,	0xffffff00,	0x00000051,	(OFFSET_SEL | REGCLRSETALL)},
	{381,	0xfff0ffff,	0x00010000,	(OFFSET_SEL | REGCLRSETALL)},
	{358,	0xfffffffc,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{361,	0xffffffe0,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{348,	0xfffffffe,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{350,	0xffffe0ff,	0x00000200,	(OFFSET_SEL | REGCLRSETALL)},
	{352,	0xfffff0ff,	0x00000400,	(OFFSET_SEL | REGCLRSETALL)},
	{345,	0xffffff00,	0x00000051,	(OFFSET_SEL | REGCLRSETALL)},
	{637,	0xfff0ffff,	0x00010000,	(OFFSET_SEL | REGCLRSETALL)},
	{614,	0xfffffffc,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{617,	0xffffffe0,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{604,	0xfffffffe,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{606,	0xffffe0ff,	0x00000200,	(OFFSET_SEL | REGCLRSETALL)},
	{608,	0xfffff0ff,	0x00000400,	(OFFSET_SEL | REGCLRSETALL)},
	{601,	0xffffff00,	0x00000051,	(OFFSET_SEL | REGCLRSETALL)},
	{893,	0xfff0ffff,	0x00010000,	(OFFSET_SEL | REGCLRSETALL)},
	{870,	0xfffffffc,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{873,	0xffffffe0,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{860,	0xfffffffe,	0x00000001,	(OFFSET_SEL | REGCLRSETALL)},
	{862,	0xffffe0ff,	0x00000200,	(OFFSET_SEL | REGCLRSETALL)},
	{864,	0xfffff0ff,	0x00000400,	(OFFSET_SEL | REGCLRSETALL)},
	{857,	0xffffff00,	0x00000051,	(OFFSET_SEL | REGCLRSETALL)},
	{1895,	0xffffe000,	0x00001342,	(OFFSET_SEL | REGCLRSETALL)},
	{1835,	0xfffff0ff,	0x00000200,	(OFFSET_SEL | REGCLRSETALL)},
	{1793,	0xfffffeff,	0x00000100,	(OFFSET_SEL | REGCLRSETALL)},
	{62,	0xfffffeff,	0x0,		REGCLRSETALL},
	{66,	0xfffffeff,	0x0,		REGCLRSETALL},
	{166,	0xffffff80,	0x00000001,	REGCLRSETALL},
	{62,	0xfff0ffff,	0x00010000,	REGCLRSETALL},
	{62,	0xf0ffffff,	0x01000000,	REGCLRSETALL},
	{166,	0xffff80ff,	0x00000100,	REGCLRSETALL},
	{179,	0xff80ffff,	0x00010000,	REGCLRSETALL},
	{67,	0xffe0ffff,	0x00010000,	REGCLRSETALL},
	{67,	0xe0ffffff,	0x01000000,	REGCLRSETALL},
	{179,	0x80ffffff,	0x01000000,	REGCLRSETALL},
	{166,	0xff80ffff,	0x00010000,	REGCLRSETALL},
	{62,	0xfff0ffff,	0x00010000,	REGCLRSETALL},
	{62,	0xf0ffffff,	0x01000000,	REGCLRSETALL},
	{166,	0x80ffffff,	0x01000000,	REGCLRSETALL},
	{182,	0xff80ffff,	0x00010000,	REGCLRSETALL},
	{67,	0xffe0ffff,	0x00010000,	REGCLRSETALL},
	{67,	0xe0ffffff,	0x01000000,	REGCLRSETALL},
	{182,	0x80ffffff,	0x01000000,	REGCLRSETALL},
	{167,	0xffffff80,	0x00000017,	REGCLRSETALL},
	{62,	0xfff0ffff,	0x00010000,	REGCLRSETALL},
	{62,	0xf0ffffff,	0x01000000,	REGCLRSETALL},
	{167,	0xffff80ff,	0x00001700,	REGCLRSETALL},
	{185,	0xff80ffff,	0x00200000,	REGCLRSETALL},
	{67,	0xffe0ffff,	0x00010000,	REGCLRSETALL},
	{67,	0xe0ffffff,	0x01000000,	REGCLRSETALL},
	{185,	0x80ffffff,	0x20000000,	REGCLRSETALL},
	{10,	0xffffffe0,	0x00000002,	REGCLRSETALL},
	{0,	0xfffffffe,	0x00000001,	REGCLRSETALL},
	{11,	0xfffffff0,	0x00000005,	(F_CLRSET)},
	{247,	0xffffffff,	0x00000008,	REGCLRSETALL},
	{249,	0xffffffff,	0x00000800,	REGCLRSETALL},
	{252,	0xffffffff,	0x00000008,	REGCLRSETALL},
	{254,	0xffffffff,	0x00000800,	REGCLRSETALL},
	{281,	0xffffffff,	0x33000000,	REGCLRSETALL},
	{305,	0xffffffff,	0x33000000,	REGCLRSETALL},
	{329,	0xffffffff,	0x33000000,	REGCLRSETALL},
	{353,	0xffffffff,	0x33000000,	REGCLRSETALL},
	// {289,	0xffffffff,	0x36000000,	(F_CLRSET | REG8G)},
	// {313,	0xffffffff,	0x36000000,	(F_CLRSET | REG8G)},
	// {337,	0xffffffff,	0x36000000,	(F_CLRSET | REG8G)},
	// {361,	0xffffffff,	0x36000000,	(F_CLRSET | REG8G)},
	// {289,	0xffffffff,	0x66000000,	(F_CLRSET | REG4G)},
	// {313,	0xffffffff,	0x66000000,	(F_CLRSET | REG4G)},
	// {337,	0xffffffff,	0x66000000,	(F_CLRSET | REG4G)},
	// {361,	0xffffffff,	0x66000000,	(F_CLRSET | REG4G)},
	{282,	0xffffffff,	0x00160000,	REGCLRSETALL},
	{306,	0xffffffff,	0x00160000,	REGCLRSETALL},
	{330,	0xffffffff,	0x00160000,	REGCLRSETALL},
	{354,	0xffffffff,	0x00160000,	REGCLRSETALL},
	{290,	0xffffffff,	0x00160000,	REGCLRSETALL},
	{314,	0xffffffff,	0x00160000,	REGCLRSETALL},
	{338,	0xffffffff,	0x00160000,	REGCLRSETALL},
	{362,	0xffffffff,	0x00160000,	REGCLRSETALL},
	{282,	0xffffff00,	0x17,		REGCLRSETALL},
	{306,	0xffffff00,	0x17,		REGCLRSETALL},
	{330,	0xffffff00,	0x17,		REGCLRSETALL},
	{354,	0xffffff00,	0x17,		REGCLRSETALL},
	{290,	0xffffff00,	0x17,		REGCLRSETALL},
	{314,	0xffffff00,	0x17,		REGCLRSETALL},
	{338,	0xffffff00,	0x17,		REGCLRSETALL},
	{362,	0xffffff00,	0x17,		REGCLRSETALL},
	{282,	0xffff00ff,	0x2000,		REGCLRSETALL},
	{306,	0xffff00ff,	0x2000,		REGCLRSETALL},
	{330,	0xffff00ff,	0x2000,		REGCLRSETALL},
	{354,	0xffff00ff,	0x2000,		REGCLRSETALL},
	{290,	0xffff00ff,	0x2000,		REGCLRSETALL},
	{314,	0xffff00ff,	0x2000,		REGCLRSETALL},
	{338,	0xffff00ff,	0x2000,		REGCLRSETALL},
	{362,	0xffff00ff,	0x2000,		REGCLRSETALL},
	{65,	0xffffffff,	0x00000100,	(OFFSET_SEL | REGCLRSETALL)},
	{321,	0xffffffff,	0x00000100,	(OFFSET_SEL | REGCLRSETALL)},
	{577,	0xffffffff,	0x00000100,	(OFFSET_SEL | REGCLRSETALL)},
	{833,	0xffffffff,	0x00000100,	(OFFSET_SEL | REGCLRSETALL)},
	{96,	0x0,		0x300,		(OFFSET_SEL | REGADDSETALL)},
	{352,	0x0,		0x300,		(OFFSET_SEL | REGADDSETALL)},
	{608,	0x0,		0x300,		(OFFSET_SEL | REGADDSETALL)},
	{864,	0x0,		0x300,		(OFFSET_SEL | REGADDSETALL)},
	{96,	0xff00ffff,	0x00120000,	(OFFSET_SEL | REGCLRSETALL)},
	{352,	0xff00ffff,	0x00120000,	(OFFSET_SEL | REGCLRSETALL)},
	{608,	0xff00ffff,	0x00120000,	(OFFSET_SEL | REGCLRSETALL)},
	{864,	0xff00ffff,	0x00120000,	(OFFSET_SEL | REGCLRSETALL)},
	{33,	0xffffff00,	0x0040,		(OFFSET_SEL | REGCLRSETALL)},
	{289,	0xffffff00,	0x0040,		(OFFSET_SEL | REGCLRSETALL)},
	{545,	0xffffff00,	0x0040,		(OFFSET_SEL | REGCLRSETALL)},
	{801,	0xffffff00,	0x0040,		(OFFSET_SEL | REGCLRSETALL)},
	{1038,	0xfcffffff,	0x03000000,	(OFFSET_SEL | REGCLRSETALL)},
	{1294,	0xfcffffff,	0x03000000,	(OFFSET_SEL | REGCLRSETALL)},
	{1550,	0xfcffffff,	0x03000000,	(OFFSET_SEL | REGCLRSETALL)},
	{83,	0xffc0ffff,	0x70000,	(OFFSET_SEL | REGCLRSETALL)},
	{339,	0xffc0ffff,	0x70000,	(OFFSET_SEL | REGCLRSETALL)},
	{595,	0xffc0ffff,	0x70000,	(OFFSET_SEL | REGCLRSETALL)},
	{851,	0xffc0ffff,	0x70000,	(OFFSET_SEL | REGCLRSETALL)},
	{1062,	0xf800ffff,	0x70000,	(OFFSET_SEL | REGCLRSETALL)},
	{1318,	0xf800ffff,	0x70000,	(OFFSET_SEL | REGCLRSETALL)},
	{1574,	0xf800ffff,	0x70000,	(OFFSET_SEL | REGCLRSETALL)},
	{1892,	0xfffc0000,	0x15547,	(OFFSET_SEL | REGCLRSETALL)},
	{1893,	0xfffc0000,	0x7,		(OFFSET_SEL | REGCLRSETALL)},
	{1852,	0xffffe000,	0x07a,		(OFFSET_SEL | REGCLRSETALL)},
	{1853,	0xffffffff,	0x0100,		(OFFSET_SEL | REGCLRSETALL)},
	{1822,	0xffffffff,	0xFF,		(OFFSET_SEL | REGCLRSETALL)},
	{1896,	0xfffffc00,	0x03d5,		(OFFSET_SEL | REGCLRSETALL)},
	{91,	0xfc00ffff,	0x03d50000,	(OFFSET_SEL | REGCLRSETALL)},
	{347,	0xfc00ffff,	0x03d50000,	(OFFSET_SEL | REGCLRSETALL)},
	{603,	0xfc00ffff,	0x03d50000,	(OFFSET_SEL | REGCLRSETALL)},
	{859,	0xfc00ffff,	0x03d50000,	(OFFSET_SEL | REGCLRSETALL)},
	{1912,	0x0,		0xcc3bfc7,	(OFFSET_SEL | REGSETALL)},
	{1913,	0x0,		0xff8f,		(OFFSET_SEL | REGSETALL)},
	{1914,	0x0,		0x33f07ff,	(OFFSET_SEL | REGSETALL)},
	{1915,	0x0,		0xc3c37ff,	(OFFSET_SEL | REGSETALL)},
	{1916,	0x0,		0x1fffff10,	(OFFSET_SEL | REGSETALL)},
	{1917,	0x0,		0x230070,	(OFFSET_SEL | REGSETALL)},
	{1918,	0x0,		0x3ff7ffff,	(OFFSET_SEL | REG4G | F_SET)},
	// {1918,	0x0,		0x3ff7ffff,	(OFFSET_SEL | REG8G | F_SET)},
	{1919,	0x0,		0xe10,		(OFFSET_SEL | REGSETALL)},
	{1920,	0x0,		0x1fffffff,	(OFFSET_SEL | REGSETALL)},
	{1921,	0x0,		0x188411,	(OFFSET_SEL | REGSETALL)},
	{1922,	0x0,		0x1fffffff,	(OFFSET_SEL | REGSETALL)},
	{1923,	0x0,		0x180400,	(OFFSET_SEL | REGSETALL)},
	{1924,	0x0,		0x1fffffff,	(OFFSET_SEL | REGSETALL)},
	{1925,	0x0,		0x180400,	(OFFSET_SEL | REGSETALL)},
	{1926,	0x0,		0x1fffffcf,	(OFFSET_SEL | REGSETALL)},
	{1927,	0x0,		0x188400,	(OFFSET_SEL | REGSETALL)},
	{1928,	0x0,		0x1fffffff,	(OFFSET_SEL | REGSETALL)},
	{1929,	0x0,		0x4188411,	(OFFSET_SEL | REGSETALL)},
	{1837,	0x0,		0x24410,	(OFFSET_SEL | REGSETALL)},
	{1840,	0x0,		0x24410,	(OFFSET_SEL | REGSETALL)},
	{1842,	0x0,		0x2ffff,	(OFFSET_SEL | REGSETALL)},
	{76,	0xff0000f8,	0x00ff8f07,	(OFFSET_SEL | REGCLRSETALL)},
	{332,	0xff0000f8,	0x00ff8f07,	(OFFSET_SEL | REGCLRSETALL)},
	{588,	0xff0000f8,	0x00ff8f07,	(OFFSET_SEL | REGCLRSETALL)},
	{844,	0xff0000f8,	0x00ff8f07,	(OFFSET_SEL | REGCLRSETALL)},
	{77,	0xffff0000,	0xff8f,		(OFFSET_SEL | REGCLRSETALL)},
	{333,	0xffff0000,	0xff8f,		(OFFSET_SEL | REGCLRSETALL)},
	{589,	0xffff0000,	0xff8f,		(OFFSET_SEL | REGCLRSETALL)},
	{845,	0xffff0000,	0xff8f,		(OFFSET_SEL | REGCLRSETALL)},
	{1062,	0xffffff00,	0xff,		(OFFSET_SEL | REG4G | F_CLRSET)},
	{1318,	0xffffff00,	0xff,		(OFFSET_SEL | REG4G | F_CLRSET)},
	{1574,	0xffffff00,	0xff,		(OFFSET_SEL | REG4G | F_CLRSET)},
	// {1062,	0xffffff00,	0xfb,		(OFFSET_SEL | REG8G | F_CLRSET)},
	// {1318,	0xffffff00,	0xfb,		(OFFSET_SEL | REG8G | F_CLRSET)},
	// {1574,	0xffffff00,	0xfb,		(OFFSET_SEL | REG8G | F_CLRSET)},
	{1028,	0xffffffff,	0x1000000,	(OFFSET_SEL | REGCLRSETALL)},
	{1284,	0xffffffff,	0x1000000,	(OFFSET_SEL | REGCLRSETALL)},
	{1540,	0xffffffff,	0x1000000,	(OFFSET_SEL | REGCLRSETALL)},
	{1848,	0x0,		0x3cf07f8,	(OFFSET_SEL | REGSETALL)},
	{1849,	0x0,		0x3f,		(OFFSET_SEL | REGSETALL)},
	{1850,	0x0,		0x1fffff,	(OFFSET_SEL | REGSETALL)},
	{1851,	0x0,		0x060000,	(OFFSET_SEL | REGSETALL)},
	{130,	0x0000ffff,	0xffff0000,	(OFFSET_SEL | REGCLRSETALL)},
	{386,	0x0000ffff,	0xffff0000,	(OFFSET_SEL | REGCLRSETALL)},
	{642,	0x0000ffff,	0xffff0000,	(OFFSET_SEL | REGCLRSETALL)},
	{898,	0x0000ffff,	0xffff0000,	(OFFSET_SEL | REGCLRSETALL)},
	{131,	0xfffffff0,	0xf,		(OFFSET_SEL | REGCLRSETALL)},
	{387,	0xfffffff0,	0xf,		(OFFSET_SEL | REGCLRSETALL)},
	{643,	0xfffffff0,	0xf,		(OFFSET_SEL | REGCLRSETALL)},
	{899,	0xfffffff0,	0xf,		(OFFSET_SEL | REGCLRSETALL)},
	{29,	0xc0ffffff,	0x10000000,	(OFFSET_SEL | REGCLRSETALL)},
	{285,	0xc0ffffff,	0x10000000,	(OFFSET_SEL | REGCLRSETALL)},
	{541,	0xc0ffffff,	0x10000000,	(OFFSET_SEL | REGCLRSETALL)},
	{797,	0xc0ffffff,	0x10000000,	(OFFSET_SEL | REGCLRSETALL)},
	{30,	0xffffffff,	0x00080000,	(OFFSET_SEL | REGCLRSETALL)},
	{286,	0xffffffff,	0x00080000,	(OFFSET_SEL | REGCLRSETALL)},
	{542,	0xffffffff,	0x00080000,	(OFFSET_SEL | REGCLRSETALL)},
	{798,	0xffffffff,	0x00080000,	(OFFSET_SEL | REGCLRSETALL)},
	{31,	0xffffffc0,	0x00000010,	(OFFSET_SEL | REGCLRSETALL)},
	{287,	0xffffffc0,	0x00000010,	(OFFSET_SEL | REGCLRSETALL)},
	{543,	0xffffffc0,	0x00000010,	(OFFSET_SEL | REGCLRSETALL)},
	{799,	0xffffffc0,	0x00000010,	(OFFSET_SEL | REGCLRSETALL)},
	{1071,	0xfffffff0,	0x00000008,	(OFFSET_SEL | REGCLRSETALL)},
	{1327,	0xfffffff0,	0x00000008,	(OFFSET_SEL | REGCLRSETALL)},
	{1583,	0xfffffff0,	0x00000008,	(OFFSET_SEL | REGCLRSETALL)},
	{1808,	0xfffffff0,	0x00000008,	(OFFSET_SEL | REGCLRSETALL)},
	{1896,	0xfff0ffff,	0x00080000,	(OFFSET_SEL | REGCLRSETALL)},
};

volatile unsigned int *uart = (volatile unsigned int *)0x10000000;

// 再構築した初期化ロジック
void ddr_apply_logic(uintptr_t base, const struct ddr_reg_cfg *cfg, int count) {
    *uart = 'S'; 
    for (int i = 0; i < count; i++) {
        uintptr_t addr = base + cfg[i].offset;
    *uart = 'T';
        // オプションに応じたRMW処理
        if (cfg[i].option & 0x1) { // F_CLRSET等に対応
    *uart = 'U'; 
            u32 val = spl_in32(addr);
    *uart = 'V'; 
            val = (val & cfg[i].mask) | cfg[i].val;
    *uart = 'W'; 
            spl_out32(addr, val);
        } else {
    *uart = 'X'; 
            spl_out32(addr, cfg[i].val);
    *uart = 'Y'; 
        }
    }
    *uart = 'Z'; 
}


void jh7110_ddr_init(void) {

    // 1. CSR (コントローラ) 設定の適用
    for (int i = 0; i < sizeof(ddr_csr_cfg) / sizeof(struct ddr_reg_cfg); i++) {
    *uart = 'O'; 
		ddr_apply_logic(JH7110_DDR_CTRL_BASE, ddr_csr_cfg, ARRAY_SIZE(ddr_csr_cfg));
    }

    for (int i = 0; i < sizeof(ddr_csr_cfg1) / sizeof(struct ddr_reg_cfg); i++) {
    *uart = '1'; 
		ddr_apply_logic(JH7110_DDR_CTRL_BASE, ddr_csr_cfg, ARRAY_SIZE(ddr_csr_cfg));
    }

	for (int i = 0; i < sizeof(ddr_csr_cfg2) / sizeof(struct ddr_reg_cfg); i++) {
    *uart = '2'; 
		ddr_apply_logic(JH7110_DDR_CTRL_BASE, ddr_csr_cfg, ARRAY_SIZE(ddr_csr_cfg));
    }

    *uart = 'P'; 
    
    // 2. PHY 設定の適用
    for (int i = 0; i < sizeof(ddr_start_cfg) / sizeof(struct ddr_reg_cfg); i++) {
    *uart = 'Q'; 
		ddr_apply_logic(JH7110_DDR_CTRL_BASE, ddr_csr_cfg, ARRAY_SIZE(ddr_csr_cfg));
    }

	    *uart = 'R'; 
        while(1);
        
    // 3. 起動完了待機 (0x518 レジスタのビット1を確認)
    while ((*(volatile uint32_t *)(JH7110_DDR_CTRL_BASE + 0x518) & 0x2) != 0x2);
}

void board_init_f(long dummy) {

	// ロード成功の合図
    *uart = 'K'; 

    // DDR初期化を実行
    jh7110_ddr_init();
    
    // 次のステージ（0x80200000）へジャンプ
    ((void (*)(void))0x40200000)();
}