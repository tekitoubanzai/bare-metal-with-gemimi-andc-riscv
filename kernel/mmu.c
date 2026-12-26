#include "mmu.h"
#include "uart.h"

// 既存のページアロケータ（alloc_page）を利用するために宣言
extern void *alloc_page(void);

// ルートページテーブル（L2）の物理アドレス保持用
static uint64_t *root_page_table = NULL;
static uintptr_t mtest_mapped_va = 0;

/**
 * @brief 仮想アドレスから各階層のインデックスを抽出するマクロ
 */
#define VA_VPN2(va) (((va) >> 30) & 0x1FF)
#define VA_VPN1(va) (((va) >> 21) & 0x1FF)
#define VA_VPN0(va) (((va) >> 12) & 0x1FF)

static void zero_page(uint64_t *page) {
    for (int i = 0; i < 512; i++) {
        page[i] = 0;
    }
}

void mmu_map_page(uint64_t *root_pgtbl, uint64_t va, uint64_t pa, uint64_t flags) {
    uint64_t *current_tbl = root_pgtbl;

    // L2 -> L1 階層の探索/作成
    uint64_t vpn2 = VA_VPN2(va);
    if (!(current_tbl[vpn2] & PTE_V)) {
        uint64_t *new_tbl = (uint64_t *)alloc_page();
        if (!new_tbl) {
            uart_puts("🚨 MMU ERROR: Failed to allocate L1 Page Table!\n");
            return;
        }
        zero_page(new_tbl);
        current_tbl[vpn2] = (((uint64_t)new_tbl >> PAGE_SHIFT) << 10) | PTE_V;
    }
     // PPN (物理ページ番号) をセットして Valid にする（中間テーブルは R/W/X を 0 にする）
    current_tbl = (uint64_t *)((current_tbl[vpn2] >> 10) << PAGE_SHIFT);

    // L1 -> L0 階層の探索/作成
    uint64_t vpn1 = VA_VPN1(va);
if (!(current_tbl[vpn1] & PTE_V)) {
        uint64_t *new_tbl = (uint64_t *)alloc_page();
        if (!new_tbl) {
            uart_puts("🚨 MMU ERROR: Failed to allocate L0 Page Table!\n");
            return;
        }
        zero_page(new_tbl);
        current_tbl[vpn1] = (((uint64_t)new_tbl >> PAGE_SHIFT) << 10) | PTE_V;
    }
    
    // L0 エントリ（最終葉エントリ）の設定
    uint64_t vpn0 = VA_VPN0(va);
    current_tbl[vpn0] = ((pa >> PAGE_SHIFT) << 10) | flags | PTE_V;
}

void mmu_init(void) {
    uart_puts("🧠 MMU: Initializing Sv39 Page Tables...\n");

    // 1. ルートページテーブル（L2）の確保
    root_page_table = (uint64_t *)alloc_page();
    if (!root_page_table) {
        uart_puts("🚨 MMU ERROR: Cannot allocate Root Page Table!\n");
        return;
    }
    zero_page(root_page_table);

    // 2. アイデンティティマッピング（物理アドレス == 仮想アドレス）の構築
    
    // (A) カーネルコード・データ・スタック領域
    for (uint64_t addr = 0x40200000UL; addr < 0x40400000UL; addr += PAGE_SIZE) {
        mmu_map_page(root_page_table, addr, addr, PAGE_RWX);
    }

    // (B) メモリプール領域 (0x40400000 〜 0x40600000)
    for (uint64_t addr = 0x40400000UL; addr < 0x40600000UL; addr += PAGE_SIZE) {
        mmu_map_page(root_page_table, addr, addr, PAGE_READ_WRITE);
    }

    // (C) UART0 レジスタ領域
    mmu_map_page(root_page_table, 0x10000000UL, 0x10000000UL, PAGE_READ_WRITE);

    // (D) mtest 専用の分離仮想ページ（プール先頭 0x40400000 と衝突させない）
    void *mtest_pa = alloc_page();
    if (mtest_pa) {
        mtest_mapped_va = 0x40700000UL;
        mmu_map_page(root_page_table, mtest_mapped_va, (uintptr_t)mtest_pa, PAGE_READ_WRITE);
    }

    uint64_t satp_val = SATP_MODE_SV39 | ((uint64_t)root_page_table >> PAGE_SHIFT);

    uart_puts("🧠 MMU: Enabling Sv39 Page Table (satp = ");
    uart_put_hex(satp_val);
    uart_puts(")...\n");

    // 4. satp レジスタへの書き込み ＆ TLBフラッシュ (sfence.vma)
    __asm__ volatile (
        "csrw satp, %0\n\t"
        "sfence.vma zero, zero\n\t"
        :
        : "r"(satp_val)
        : "memory"
    );

    uart_puts("🛡️ MMU: Sv39 Virtual Memory Enabled Successfully!\n");
}

uintptr_t mmu_get_mtest_va(void) {
    return mtest_mapped_va;
}

/**
 * @brief MPRVを有効化し、データ読み込みだけをSモード（Sv39仮想メモリ）として実行する
 */
uint64_t mmu_read64_via_mprv(uintptr_t virt_addr) {
    uint64_t result;
    uint64_t mstatus_val;

    // 1. 現在の mstatus を読み出し
    __asm__ volatile("csrr %0, mstatus" : "=r"(mstatus_val));

    // 2. MPP を Sモード (01) にし、MPRV (Bit 17) を 1 にセット
    uint64_t test_mstatus = mstatus_val;
    test_mstatus &= ~(3UL << 11); // MPP クリア
    test_mstatus |=  (1UL << 11); // MPP = S-mode
    test_mstatus |=  (1UL << 17); // MPRV = 1

    // 3. MPRV を有効化してロード（この ld 命令だけが Sv39 を通過）
    __asm__ volatile(
        "csrw mstatus, %1\n\t"
        "ld %0, 0(%2)\n\t"
        "csrw mstatus, %3\n\t"
        : "=r"(result)
        : "r"(test_mstatus), "r"(virt_addr), "r"(mstatus_val)
        : "memory"
    );

    return result;
}

/**
 * @brief MPRVを有効化し、データ書き込みだけをSモード（Sv39仮想メモリ）として実行する
 */
void mmu_write64_via_mprv(uintptr_t virt_addr, uint64_t data) {
    uint64_t mstatus_val;

    __asm__ volatile("csrr %0, mstatus" : "=r"(mstatus_val));

    uint64_t test_mstatus = mstatus_val;
    test_mstatus &= ~(3UL << 11);
    test_mstatus |=  (1UL << 11);
    test_mstatus |=  (1UL << 17);

    // MPRV を有効化してストア（この sd 命令だけが Sv39 を通過）
    __asm__ volatile(
        "csrw mstatus, %0\n\t"
        "sd %1, 0(%2)\n\t"
        "csrw mstatus, %3\n\t"
        :
        : "r"(test_mstatus), "r"(data), "r"(virt_addr), "r"(mstatus_val)
        : "memory"
    );
}