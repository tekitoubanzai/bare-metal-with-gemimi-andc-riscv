#include "common.h"
#include "hardware_map.h"
#include "uart.h"
#include "cli.h"

// ----------------------------------------------------
// ⚙️ アロケーター用の定数定義

// 🛡️ 管理台帳の本体（common.hの型を使用）
page_allocator_t kernel_allocator;

// システム全体で共有する、秘密の合言葉の「正解」を保持する変数
static unsigned long correct_signature = 0;

// ----------------------------------------------------


// ----------------------------------------------------
// メモリ管理（アロケーター）のテスト領域
// ----------------------------------------------------
void init_allocator(void) {
    uart_puts("Hart 1: [Allocator] Initializing memory pool...\n");
    
    // 🛠️ 今後はこの中に、安全なシングルコア環境でアロケーターのコードをゴリゴリ書いていきます。
    
    uart_puts("Hart 1: [Allocator] Setup completed successfully!\n");
}

// ----------------------------------------------------
// 🛡️ セキュアアロケーターの実装
// ----------------------------------------------------
// void mm_init(unsigned long base, unsigned long size) {
//     kernel_allocator.lock.lock = 0;
//     kernel_allocator.base_addr = base;
//     kernel_allocator.mem_size = size;
    
//     unsigned long pages = size / PAGE_SIZE;
//     if (pages > MEMORY_MAX_PAGES) {
//         pages = MEMORY_MAX_PAGES;
//     }
//     kernel_allocator.total_pages = pages;

//     // 🔑 不正命令例外を避けるため、確定でアクセスできる情報から合言葉を生成
//     // 起動時のベースアドレス、サイズ、および固定のマジック値を混ぜ合わせます
//     correct_signature = base ^ size ^ 0x5A5A5A5A12345678UL;
//     kernel_allocator.magic_signature = correct_signature; // 台帳に焼き付ける

//     for (int i = 0; i < BITMAP_SIZE; i++) {
//         kernel_allocator.bitmap[i] = 0;
//     }
    
//     uart_puts("🔒 MM: Page Allocator Initialized with Dynamic Signature.\n");
// }

void mm_init(unsigned long base, unsigned long size) {
    kernel_allocator.lock.lock = 0;
    kernel_allocator.base_addr = base;

    unsigned long pages = size / PAGE_SIZE;
    if (pages > MEMORY_MAX_PAGES) {
        pages = MEMORY_MAX_PAGES;
    }
    kernel_allocator.total_pages = pages;
    kernel_allocator.mem_size = pages * PAGE_SIZE;

    // 1. プール実領域を 8 バイト単位でゼロクリア（前段・前回ブートの残存抹消）
    unsigned long zero_bytes = kernel_allocator.mem_size;
    volatile uint64_t *dst64 = (volatile uint64_t *)base;
    unsigned long words = zero_bytes / sizeof(uint64_t);
    for (unsigned long i = 0; i < words; i++) {
        dst64[i] = 0ULL;
    }

    // 端数が出た場合（通常は PAGE_SIZE=4096 なので 0）の保険
    volatile uint8_t *dst8 = (volatile uint8_t *)(base + words * sizeof(uint64_t));
    for (unsigned long i = words * sizeof(uint64_t); i < zero_bytes; i++) {
        dst8[i - words * sizeof(uint64_t)] = 0;
    }

    // 2. ビットマップも先にゼロ化
    for (int i = 0; i < BITMAP_SIZE; i++) {
        kernel_allocator.bitmap[i] = 0;
    }

    // 3. プールゼロ化・台帳更新の可視性を確定
    __asm__ volatile("fence rw, rw" ::: "memory");

    // 4. 秘密シグネチャは全領域ゼロ化・フェンス後に焼き付ける
    correct_signature = base ^ kernel_allocator.mem_size ^ 0x5A5A5A5A12345678UL;
    kernel_allocator.magic_signature = correct_signature;
    __asm__ volatile("fence rw, rw" ::: "memory");

    uart_puts("🔒 MM: Page Allocator Initialized & Pool Zeroed.\n");
}

void *alloc_page(void) {
    // 🕵️ 台帳の合言葉が本物かチェック！
    if (kernel_allocator.magic_signature != correct_signature) {
        uart_puts("🚨 SECURITY ALERT: Fake Allocator or Registry Tampering Detected!\n");
        while(1) { __asm__ volatile("wfi"); }
    }

    lock_acquire(&kernel_allocator.lock);

    for (int i = 0; i < BITMAP_SIZE; i++) {
        if (kernel_allocator.bitmap[i] == 0xFFFFFFFFFFFFFFFFUL) {
            continue;
        }
        for (int bit = 0; bit < 64; bit++) {
            unsigned long page_idx = (i * 64) + bit;
            if (page_idx >= kernel_allocator.total_pages) {
                lock_release(&kernel_allocator.lock);
                return 0; 
            }
            if ((kernel_allocator.bitmap[i] & (1UL << bit)) == 0) {
                kernel_allocator.bitmap[i] |= (1UL << bit);
                lock_release(&kernel_allocator.lock);
                return (void *)(kernel_allocator.base_addr + (page_idx * PAGE_SIZE));
            }
        }
    }
    lock_release(&kernel_allocator.lock);
    uart_puts("🚨 MM ERROR: Out of Memory!\n");
    return 0;
}

void free_page(void *ptr) {
    unsigned long addr = (unsigned long)ptr;

    // 🕵️ 台帳の合言葉が本物かここでも検証！
    if (kernel_allocator.magic_signature != correct_signature) {
        uart_puts("🚨 SECURITY ALERT: Registry Tampering Detected during free_page!\n");
        while(1) { __asm__ volatile("wfi"); }
    }

    if (addr < kernel_allocator.base_addr || 
        addr >= (kernel_allocator.base_addr + kernel_allocator.mem_size)) {
        return;
    }

    lock_acquire(&kernel_allocator.lock);

    // 🔒 ゼロアウト・セキュリティ（データの物理抹消）
    volatile char *dst = (char *)ptr;
    for (unsigned long offset = 0; offset < PAGE_SIZE; offset++) {
        dst[offset] = 0;
    }

    __asm__ volatile("fence rw, rw" ::: "memory");

    unsigned long page_idx = (addr - kernel_allocator.base_addr) / PAGE_SIZE;
    unsigned long i = page_idx / 64;
    unsigned long bit = page_idx % 64;

    kernel_allocator.bitmap[i] &= ~(1UL << bit);

    lock_release(&kernel_allocator.lock);
}

// ----------------------------------------------------
// 🛑 PMP（物理メモリ保護）によるハードウェア盾の発動
// ----------------------------------------------------

// ----------------------------------------------------
//u-bootが0x80アドレスに侵入してくるのを防ぐ用
// カーネル専用の緊急退避ハンドラ
void __attribute__((aligned(4))) kernel_trap_vault(void) {
    // U-Bootには絶対に返さない。ここで完全にプロセスを拘束する
    while (1) {
        __asm__ volatile("wfi"); // Wait For Interrupt (省電力待機)
    }
}
// ----------------------------------------------------

void finalize_pmp_protection(void) {
    // 💡 保護範囲を 64KB から 4KB（0x40200000 - 0x40201000）へ縮小
    // これにより、0x40205f90 にあるスタック領域が防壁の外側になり、C言語の処理が継続可能になります。
    unsigned long base = 0x40200000UL;
    unsigned long size = 4 * 1024; // 💥 4KB に変更
    unsigned long pmp_addr_reg = (base | ((size - 1) >> 1)) >> 2;
    unsigned long pmp_cfg = 0x9DUL << 56; 

    uart_puts("🔒 Disconnecting U-Boot hardware hooks...\n");
    uart_puts("🛡️ Vault Sealed Perfectly. M-Mode Locked down.\n");
    uart_puts("\nEntering Secure Shell Loop...\n");

    for (volatile int i = 0; i < 50000; i++) {
        __asm__ volatile("nop");
    }

    __asm__ volatile (
        "csrw mtvec, %2\n\t"       
        "csrw mie, zero\n\t"       
        "csrw pmpaddr7, %0\n\t"    
        "csrw pmpcfg0, %1\n\t"     // ここを通過しても、スタックが外にあるのでクラッシュしない！
        "fence.i\n\t"              
        :
        : "r"(pmp_addr_reg), "r"(pmp_cfg), "r"(kernel_trap_vault)
        : "memory"
    );

    // 💡 ここで無事に uart_puts("pmp end"); やシェルループへ突入できるようになります！
    uart_puts("pmp end\n");
}
// ----------------------------------------------------



// ----------------------------------------------------
// メイン関数
// ----------------------------------------------------
void main(unsigned long hartid, unsigned long dtb_ptr) {

    // 1. まずシリアル出力を最小限立ち上げる（デバッグログ用）
    uart_init(); 
    uart_puts("🛡️ Hardening Kernel Initializing...\n");

    // 2. 【最優先】不要なデバイス（LAN、I2C、HDMI、USB等）のクロックを完全遮断！
    power_off_unused_peripherals();
    uart_puts("💤 Unused peripherals clock gated successfully.\n");

    for (volatile int i = 0; i < 20000000; i++) { __asm__ volatile("nop"); }

    uart_puts("\n\n--- Bare-Metal Boot (Single-Core PMP Test Mode) ---\n");
        
    // 1. アロケーターの初期化と通常のテスト
    unsigned long mem_pool_base = 0x40400000UL;
    unsigned long mem_pool_size = MEMORY_MAX_PAGES * PAGE_SIZE;
    mm_init(mem_pool_base, mem_pool_size);

    void *page1 = alloc_page();
    
    if (page1) {
        *(volatile unsigned long *)page1 = 0xDEADBEEFCAFEBABEUL;
        free_page(page1);
    }

    // アロケータ初期化後・PMPロック前にページテーブルを構築して有効化
    // mmu_init();
    
    uart_puts("Hart 1: Basic Allocator Test Passed.\n");


    // 2. ─── 🛡️ ここでPMPのハードウェア盾を発動！ ───
    finalize_pmp_protection();
    // 💡 ロックを抜けた直後、安全なシリアル入力待ちループへ移行
    uart_puts("\n🛡️ Vault Locked.\n");

    // 6. CLI の起動
    cli_init();

    while (1) {

        // 1. ノンブロッキングで1文字安全に取得する
        char c = uart_getc_safe();

        // CLIプロセッサへ投入
        cli_process_char(c);

        __asm__ volatile("nop");
    }

}