/* Host / QEMU user-mode back end: input from a file (argv[1]) or stdin; exits on EOF, on a line "q", or on SIGINT/SIGTERM. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include "platform.h"
static FILE *in; static volatile sig_atomic_t stop;
static void on_sig(int s) { (void)s; stop = 1; }
int plat_open(void) { return in ? 0 : -1; }
int plat_getline(char *buf, int n)
{
    if (stop || !fgets(buf, n, in)) return -1;
    int len = (int)strlen(buf);
    while (len && (buf[len-1] == '\n' || buf[len-1] == '\r')) buf[--len] = 0;
    if (len == 1 && (buf[0] == 'q' || buf[0] == 'Q')) return -1;
    return len;
}
void plat_puts(const char *s) { fputs(s, stdout); }
void plat_exit(int code) { fflush(stdout); exit(code); }
int main(int argc, char **argv)
{
    signal(SIGINT, on_sig); signal(SIGTERM, on_sig);
    in = (argc > 1) ? fopen(argv[1], "r") : stdin;
    return fw_main();
}
