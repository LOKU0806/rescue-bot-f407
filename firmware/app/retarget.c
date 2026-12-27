/*
 * printf 重定向到 USART1。Keil ARMCC 与 GCC 都能用。
 */
#include <stdio.h>
#include "bsp.h"

#if defined(__CC_ARM) || defined(__ARMCC_VERSION)
#pragma import(__use_no_semihosting)

struct __FILE {
    int handle;
};

FILE __stdout;
FILE __stdin;

void _sys_exit(int x)
{
    (void)x;
    for (;;) {
    }
}

void _ttywrch(int ch)
{
    Uart_Putc((char)ch);
}

int fputc(int ch, FILE *f)
{
    (void)f;
    if (ch == '\n') {
        Uart_Putc('\r');
    }
    Uart_Putc((char)ch);
    return ch;
}

int fgetc(FILE *f)
{
    (void)f;
    return 0;
}
#else
#include <sys/stat.h>

int _write(int fd, char *ptr, int len)
{
    (void)fd;
    if (ptr != 0 && len > 0) {
        Uart_TxBlocking(ptr, (uint32_t)len);
    }
    return len;
}

int _read(int fd, char *ptr, int len)
{
    (void)fd;
    (void)ptr;
    (void)len;
    return 0;
}

int _close(int fd)
{
    (void)fd;
    return -1;
}

int _fstat(int fd, struct stat *st)
{
    (void)fd;
    st->st_mode = S_IFCHR;
    return 0;
}

int _isatty(int fd)
{
    (void)fd;
    return 1;
}

int _lseek(int fd, int ptr, int dir)
{
    (void)fd;
    (void)ptr;
    (void)dir;
    return 0;
}
#endif
