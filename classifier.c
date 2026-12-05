#include <math.h>
#include "classifier.h"

void clf_init(clf_t *c)
{
    c->n = c->idx = c->same = 0;
    c->last = 0.0f;
    c->st = ST_NORMAL;
}

status_t clf_update(clf_t *c, float t, int sensor_ok, fault_t *f)
{
    *f = F_NONE;
    if (!sensor_ok || isnan(t))
        *f = F_DISCONNECTED;
    else if (t < T_MIN || t > T_MAX)
        *f = F_RANGE;
    else if (c->n > 0 && ((t - c->last) > MAX_STEP || (c->last - t) > MAX_STEP))
        *f = F_RATE;
    else {
        c->same = (c->n > 0 && t == c->last) ? c->same + 1 : 0;
        if (c->same >= STUCK_N)
            *f = F_STUCK;
    }
    if (*f != F_NONE)
        return c->st = ST_FAULT;

    c->last = t;
    c->buf[c->idx] = t;
    c->idx = (c->idx + 1) % WIN;
    if (c->n < WIN) c->n++;

    float avg = 0.0f;
    for (int i = 0; i < c->n; i++) avg += c->buf[i];
    avg /= (float)c->n;

    if (c->st == ST_FAULT) c->st = ST_NORMAL;
    switch (c->st) {
    case ST_NORMAL:
        if (avg > ALERT_ON)       c->st = ST_ALERT;
        else if (avg >= WARN_ON)  c->st = ST_WARNING;
        break;
    case ST_WARNING:
        if (avg > ALERT_ON)       c->st = ST_ALERT;
        else if (avg < WARN_OFF)  c->st = ST_NORMAL;
        break;
    default: /* ST_ALERT */
        if (avg < ALERT_OFF)
            c->st = (avg < WARN_OFF) ? ST_NORMAL : ST_WARNING;
    }
    return c->st;
}
