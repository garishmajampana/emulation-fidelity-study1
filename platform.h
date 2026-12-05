/* Thin platform layer. Everything above it (sensor, classifier, alert, main) is identical on every platform. */
#ifndef PLATFORM_H
#define PLATFORM_H
int  plat_open(void);                 /* open the sample source; 0 = ok            */
int  plat_getline(char *buf, int n);  /* read one text line; returns length, -1=EOF */
void plat_puts(const char *s);        /* write a string to the console/stdout       */
void plat_exit(int code);             /* end the program (separate exit command)    */
int  fw_main(void);                   /* defined in main.c                          */
#endif
