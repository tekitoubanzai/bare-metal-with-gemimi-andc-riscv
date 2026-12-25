#ifndef __SPL_IO_H
#define __SPL_IO_H

typedef unsigned int u32;

static inline void spl_out32(unsigned long addr, u32 val) {
    (*(volatile u32 *)(addr) = val);
}

static inline u32 spl_in32(unsigned long addr) {
    return *(volatile u32 *)(addr);
}

#endif