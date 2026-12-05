/* Minimal Cortex-M3 startup for QEMU lm3s6965evb (256 KB flash @0x0, 64 KB RAM @0x20000000). */
#include "platform.h"
extern unsigned _estack, _sidata, _sdata, _edata, _sbss, _ebss;
void Reset_Handler(void);
void Default_Handler(void) { for (;;) ; }
__attribute__((section(".vectors"), used))
void (*const vectors[])(void) = { (void (*)(void))&_estack, Reset_Handler,
    Default_Handler, Default_Handler, Default_Handler, Default_Handler, Default_Handler };
void Reset_Handler(void)
{
    unsigned *s = &_sidata, *d = &_sdata;
    while (d < &_edata) *d++ = *s++;
    for (d = &_sbss; d < &_ebss; ) *d++ = 0;
    fw_main();
    for (;;) ;
}
/* gcc may emit calls to these */
void *memset(void *p, int v, unsigned n) { unsigned char *q = p; while (n--) *q++ = (unsigned char)v; return p; }
void *memcpy(void *d, const void *s, unsigned n) { unsigned char *a = d; const unsigned char *b = s; while (n--) *a++ = *b++; return d; }
