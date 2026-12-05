/* Bare-metal Cortex-M3 back end for QEMU full-system (lm3s6965evb) using ARM semihosting.
   Input file is read through the host (SYS_OPEN/SYS_READ); output goes through SYS_WRITE0.
   Tested with QEMU 10.2.1. */
#include "platform.h"
#ifndef INPUT_FILE
#define INPUT_FILE "vectors.csv"
#endif
#define SYS_OPEN 0x01
#define SYS_CLOSE 0x02
#define SYS_WRITE0 0x04
#define SYS_READ 0x06
#define SYS_EXIT 0x18
static int sh(int op, void *arg)
{
    register int r0 __asm__("r0") = op;
    register void *r1 __asm__("r1") = arg;
    __asm__ volatile("bkpt 0xAB" : "+r"(r0) : "r"(r1) : "memory");
    return r0;
}
static int fh = -1;
static char buf[256]; static int pos, lim;
int plat_open(void)
{
    static const char name[] = INPUT_FILE;
    int a[3] = { (int)name, 0 /* mode "r" */, (int)sizeof(name) - 1 };
    fh = sh(SYS_OPEN, a);
    return fh < 0 ? -1 : 0;
}
static int next_char(void)
{
    if (pos >= lim) {
        int a[3] = { fh, (int)buf, (int)sizeof buf };
        int left = sh(SYS_READ, a);            /* bytes NOT read */
        lim = (int)sizeof buf - left; pos = 0;
        if (left < 0 || lim <= 0) return -1;
    }
    return (unsigned char)buf[pos++];
}
int plat_getline(char *out, int n)
{
    int len = 0, c;
    for (;;) {
        c = next_char();
        if (c < 0) { if (len == 0) return -1; break; }
        if (c == '\n') break;
        if (c != '\r' && len < n - 1) out[len++] = (char)c;
    }
    out[len] = 0;
    if (len == 1 && (out[0] == 'q' || out[0] == 'Q')) return -1;
    return len;
}
void plat_puts(const char *s) { sh(SYS_WRITE0, (void *)s); }
void plat_exit(int code)
{
    (void)code;
    { static int blk[2] = { 0x20026, 0 }; sh(0x20, blk); } sh(SYS_EXIT, (void *)0x20026);
    for (;;) ;
}
