#ifndef UART_H
#define UART_H

void uart_puts_safe(const char *s) ;
void uart_init();
void uart_putc(char c);
void uart_put_hex(unsigned long val);
void unlock_uart();

void mm_init(unsigned long mem_base, unsigned long mem_size);

char uart_getc_safe(void); 
int safe_strcmp(const char *s1, const char *s2, int max_len) ;

char uart_getchar(void) ;


#endif