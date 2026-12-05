/* Alert module: prints the classification. Hand-written integer formatting, so no printf is
   needed on the bare-metal target. Output format matches the CSV used by compare.py. */
#include "alert.h"
#include "platform.h"

static char *put_uint(char *p, unsigned v)
{
    char t[12]; int n = 0;
    do { t[n++] = (char)('0' + v % 10); v /= 10; } while (v);
    while (n) *p++ = t[--n];
    return p;
}

void alert_header(void) { plat_puts("idx,status,fault\n"); }

void alert_report(int idx, status_t s, fault_t f)
{
    char b[40], *p = b;
    p = put_uint(p, (unsigned)idx); *p++ = ',';
    p = put_uint(p, (unsigned)s);   *p++ = ',';
    p = put_uint(p, (unsigned)f);   *p++ = '\n'; *p = 0;
    plat_puts(b);
}
