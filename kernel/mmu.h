#ifndef MMU_H
#define MMU_H

#include "common.h"

// Sv39 ページテーブル関連定数
// #define PAGE_SIZE       4096UL
#define PAGE_SHIFT      12UL

// PTE (Page Table Entry) フラグ定義
#define PTE_V           (1UL << 0)  // Valid (有効)
#define PTE_R           (1UL << 1)  // Read (読み取り許可)
#define PTE_W           (1UL << 2)  // Write (書き込み許可)
#define PTE_X           (1UL << 3)  // Execute (実行許可)
#define PTE_U           (1UL << 4)  // User (ユーザーモード権限)
#define PTE_G           (1UL << 5)  // Global
#define PTE_A           (1UL << 6)  // Accessed
#define PTE_D           (1UL << 7)  // Dirty

// 便利なフラグの組み合わせ
#define PAGE_READ_EXEC  (PTE_V | PTE_R | PTE_X)
#define PAGE_READ_WRITE (PTE_V | PTE_R | PTE_W)
#define PAGE_RWX        (PTE_V | PTE_R | PTE_W | PTE_X)

// satp レジスタ設定用 (Sv39 モード = 8)
#define SATP_MODE_SV39  (8UL << 60)

/**
 * @brief MMU/Sv39 仮想メモリシステムを初期化し、有効化する
 */
void mmu_init(void);

/**
 * @brief 仮想アドレスから物理アドレスへのマッピングをページテーブルに追加する
 * @param root_pgtbl ルートページテーブル (L2) の先頭ポインタ
 * @param va 仮想アドレス
 * @param pa 物理アドレス
 * @param flags PTEパーミッションフラグ (PTE_V | PTE_R | ...)
 */
void mmu_map_page(uint64_t *root_pgtbl, uint64_t va, uint64_t pa, uint64_t flags);

uint64_t mmu_read64_via_mprv(uintptr_t virt_addr);
void mmu_write64_via_mprv(uintptr_t virt_addr, uint64_t data);


uintptr_t mmu_get_mtest_va(void) ;

#endif /* MMU_H */