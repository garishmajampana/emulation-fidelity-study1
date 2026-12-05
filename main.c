/* Common firmware main: sensor -> classifier -> alert. Runs unchanged on every platform. */
#include "platform.h"
#include "sensor.h"
#include "classifier.h"
#include "alert.h"

int fw_main(void)
{
    clf_t c; fault_t f; sample_t s; int i = 0;
    if (plat_open() != 0) { plat_puts("error: cannot open input\n"); plat_exit(1); }
    alert_header();
    clf_init(&c);
    while (sensor_next(&s)) {
        if (s.reset) clf_init(&c);
        status_t st = clf_update(&c, s.temp, s.ok, &f);
        alert_report(i++, st, f);
    }
    plat_exit(0);                 /* exit command: end of input (host build also exits on 'q' / signal) */
    return 0;
}
