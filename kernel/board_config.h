#ifndef BOARD_CONFIG_H
#define BOARD_CONFIG_H

#include "common.h"

/* --- Memory Map Config --- */
#define FB_BASE_ADDR            0x50200000ULL  /* Framebuffer Start (2MB aligned) */
#define FB_BUFFER_SIZE          0x02000000ULL  /* 32 MiB per Framebuffer */
#define FB_0_ADDR               (FB_BASE_ADDR)
#define FB_1_ADDR               (FB_BASE_ADDR + FB_BUFFER_SIZE)

#define HEAP_BASE_ADDR          0x58000000ULL  /* Allocator Start */

/* --- Peripheral Base Addresses --- */
#define DC8200_AHB0_BASE        0x0029400000ULL
#define DC8200_AHB1_BASE        0x0029480000ULL
#define HDMITX_BASE             0x0029590000ULL
#define VOUT_SYSCON_BASE        0x00295B0000ULL
#define VOUT_CRG_BASE           0x00295C0000ULL

/* --- VOUT_CRG Clock Register Offsets --- */
#define VOUT_CRG_CLK_DC8200_PIX0   0x04
#define VOUT_CRG_CLK_AXI           0x10
#define VOUT_CRG_CLK_CORE          0x14
#define VOUT_CRG_CLK_AHB           0x18
#define VOUT_CRG_CLK_PIX0          0x1C
#define VOUT_CRG_CLK_PIX1          0x20

void display_init_vga_complete(uint32_t clock_divider) ;

#endif /* BOARD_CONFIG_H */