#include "starfive_ddr.h"

// ベースアドレス定義
#define JH7110_DDR_CTRL_BASE 0x13800000
#define JH7110_DDR_PHY_BASE  0x13800800
#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))

typedef unsigned int uint32_t;
typedef unsigned long uintptr_t;



// レジスタ操作（直接アクセス）
// static inline void spl_out32(uintptr_t addr, uint32_t val) {
// 	*uart='P';
//     (*(volatile uint32_t *)(addr) = val);
// 	*uart='Q';
// }

// DDR設定用構造体（既存の ddr_csr_cfg 等をこの形式に合わせる）
struct ddr_reg_cfg {
    uint32_t offset;
    uint32_t mask;
    uint32_t val;
    uint32_t option;
};

// レジスタ設定適用関数（RMW対応版）
void ddr_apply_regs(uintptr_t base, const struct ddr_reg_cfg *cfg, int count) {
volatile unsigned int *uart = (volatile unsigned int *)0x10000000;

	*uart='P';

	for (int i = 0; i < count; i++) {
        uintptr_t addr = base + cfg[i].offset;

        // フラグにより処理を分岐
        if (cfg[i].option & F_CLRSET) {
            // --- RMW処理 ---
            // 1. 現在の値を読み込む
            uint32_t val = *(volatile uint32_t *)addr;
            // 2. マスクで不要ビットを消し、値をセット
            val = (val & cfg[i].mask) | cfg[i].val;
            // 3. 書き戻す
            *(volatile uint32_t *)addr = val;
        } else {
            // --- 単純代入処理 ---
            *(volatile uint32_t *)addr = cfg[i].val;
        }
    }
	*uart='Q';	
}




// 構造体に合わせて、ご提供いただいた設定データを統合
// 注: テーブルが非常に長いため、適宜省略しています。
// 実際の実装では、ddrcsr_boot.c と ddrphy_start.c の配列を全てここにコピーしてください。



void jh7110_ddr_init(void) {
	volatile unsigned int *uart = (volatile unsigned int *)0x10000000;
    // 1. CSR (コントローラ) 設定の適用
    for (int i = 0; i < sizeof(ddr_csr_list) / sizeof(struct ddr_reg_cfg); i++) {
    *uart = 'O'; 
		ddr_apply_regs(JH7110_DDR_CTRL_BASE, ddr_csr_list, ARRAY_SIZE(ddr_csr_list));
    }

    *uart = 'P'; 
    
    // 2. PHY 設定の適用
    for (int i = 0; i < sizeof(ddr_phy_list) / sizeof(struct ddr_reg_cfg); i++) {
    *uart = 'Q'; 
		ddr_apply_regs(JH7110_DDR_CTRL_BASE, ddr_csr_list, ARRAY_SIZE(ddr_csr_list));
    }

	    *uart = 'R'; 
    // 3. 起動完了待機 (0x518 レジスタのビット1を確認)
    while ((*(volatile uint32_t *)(JH7110_DDR_CTRL_BASE + 0x518) & 0x2) != 0x2);
}

void board_init_f(long dummy) {
	volatile unsigned int *uart = (volatile unsigned int *)0x10000000;

	// ロード成功の合図
    *uart = 'K'; 

    // DDR初期化を実行
    jh7110_ddr_init();
    
    // 次のステージ（0x80200000）へジャンプ
    ((void (*)(void))0x40200000)();
}