#ifndef COMMON_H
#define COMMON_H

/* RISC-V 64-bit 環境向けの型定義 */
typedef unsigned char      uint8_t;
typedef unsigned short     uint16_t;
typedef unsigned int       uint32_t;
typedef unsigned long      uint64_t;  /* rv64では long が 64bit です */

typedef signed char        int8_t;
typedef signed short       int16_t;
typedef signed int         int32_t;
typedef signed long        int64_t;

typedef uint64_t uintptr_t; //security.cにて利用するため追加

#define NULL ((void*)0)


//---------------------------
//printf実装用
#include <stdarg.h>
void printf(const char *fmt, ...);
int strcmp(const char *s1, const char *s2); //strcmp関数の簡易版
int strcmp_prefix(const char *s1, const char *s2); //s2 が指定した長さ分だけ s1 と一致するか確認する

// 改行コードを毎回 \r\n と打つのが面倒な場合
#define printl(fmt, ...) printf(fmt "\r\n", ##__VA_ARGS__);

// 成功時と失敗時で見た目を変える（実機だと色を付けたりもできます）
#define LOG_INFO(msg, ...) printf("[INFO] " msg "\r\n", ##__VA_ARGS__);
#define LOG_ERR(msg, ...)  printf("[!ERR] " msg "\r\n", ##__VA_ARGS__);


//printfが作動しないとき、一文字ずつ出力する設定
// 文字を1文字出す
//void sbi_putchar(char c);

// 文字列を出す
void put_string(const char *s);

// 16進数を表示する
void print_hex_64(unsigned long val);

//---------------------------

/**
 * @brief スピンロック（鍵）を表現する構造体
 * volatile を付与し、CPUがメモリの値をキャッシュ（横着）せずに
 * 必ず毎回物理メモリへ読み書きに行くように強制します。
 */
typedef struct {
    volatile int lock; // 0 = 鍵が開いている（解除）, 1 = 鍵が閉まっている（ロック中）
} spinlock_t;

void lock_acquire(spinlock_t *lock);
void lock_release(spinlock_t *lock);

//---------------------------

//---------------------------
//アロケーター用
// #define PAGE_SIZE          4096       // 1ページ = 4KB
// #define MEMORY_MAX_PAGES   32768      // 管理する最大ページ数 (128MB分)
// #define BITMAP_SIZE        (MEMORY_MAX_PAGES / 64) // 64ビット変数が512個


#define PAGE_SIZE          4096
#define MEMORY_MAX_PAGES   512    // 4KB * 512 = 2MB分を管理プールとする
#define BITMAP_SIZE        (MEMORY_MAX_PAGES / 64)

// common.h の page_allocator_t を以下のように上書き
typedef struct {
    spinlock_t lock;                   // マルチコア衝突防止用の鍵
    unsigned long base_addr;           // 管理対象メモリの開始物理アドレス
    unsigned long mem_size;            // 管理対象メモリの総サイズ
    unsigned long total_pages;         // 総ページ数
    unsigned long magic_signature;     // 🔑 【新設】起動時に生成されるその場限りの秘密シグネチャ
    unsigned long bitmap[BITMAP_SIZE]; // 鉄壁の管理マップ（0:空き, 1:使用中/隔離）
} page_allocator_t;

//---------------------------

//---------------------------
// 💡 他のファイル（kernel.c等）で定義されているUART関数を共通化する宣言
void uart_putc(char c);
void uart_puts(const char *s);
void uart_put_hex(uint64_t val);
void uart_puts_safe(const char *s); // ※もしまだ定義していなければ、下に補足があります
//---------------------------

#endif