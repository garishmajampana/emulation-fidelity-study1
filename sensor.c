/* Sensor module: reads one sample from the platform's input.
   Temperature is parsed in fixed point (integer / 10^k) so the resulting float is the
   correctly rounded value on every platform, with no dependence on the C library's strtof. */
#include "sensor.h"
#include "platform.h"

static const char *skip_comma(const char *p) { while (*p && *p != ',') p++; return *p ? p + 1 : p; }

static int parse_int(const char **pp)
{
    const char *p = *pp; int v = 0;
    while (*p >= '0' && *p <= '9') v = v * 10 + (*p++ - '0');
    *pp = p; return v;
}

static float parse_temp(const char **pp)
{
    const char *p = *pp; int neg = 0, ip = 0, frac = 0, digits = 0;
    if (*p == '-') { neg = 1; p++; }
    ip = parse_int(&p);
    if (*p == '.') {
        p++;
        while (*p >= '0' && *p <= '9') {
            if (digits < 4) { frac = frac * 10 + (*p - '0'); digits++; }
            p++;
        }
    }
    while (digits < 4) { frac *= 10; digits++; }
    float v = (float)(ip * 10000 + frac) / 10000.0f;
    *pp = p; return neg ? -v : v;
}

int sensor_next(sample_t *s)
{
    char line[96];
    int len;
    do { len = plat_getline(line, (int)sizeof line); if (len < 0) return 0; } while (len == 0);
    if (line[0] < '0' || line[0] > '9') return sensor_next(s);   /* header line */
    const char *p = line;
    s->reset = parse_int(&p);   p = skip_comma(p);
    s->temp  = parse_temp(&p);  p = skip_comma(p);
    s->ok    = parse_int(&p);
    return 1;
}
