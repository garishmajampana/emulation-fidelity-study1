#ifndef CLASSIFIER_H
#define CLASSIFIER_H

#define WIN        8      /* moving-average window (samples)       */
#define T_MIN    (-40.0f) /* valid sensor range, deg C             */
#define T_MAX    (125.0f)
#define MAX_STEP   5.0f   /* max change between samples, deg C     */
#define STUCK_N    20     /* identical samples => stuck sensor     */
#ifndef WARN_ON
#define WARN_ON 36.0f
#endif  /* enter WARNING at or above             */
#ifndef WARN_OFF
#define WARN_OFF 34.0f
#endif  /* leave WARNING below                   */
#ifndef ALERT_ON
#define ALERT_ON 40.0f
#endif  /* enter ALERT above                     */
#ifndef ALERT_OFF
#define ALERT_OFF 38.0f
#endif  /* leave ALERT below                     */

typedef enum { ST_NORMAL, ST_WARNING, ST_ALERT, ST_FAULT } status_t;
typedef enum { F_NONE, F_DISCONNECTED, F_RANGE, F_STUCK, F_RATE } fault_t;

typedef struct {
    float buf[WIN];
    int   n, idx, same;
    float last;
    status_t st;
} clf_t;

void     clf_init(clf_t *c);
status_t clf_update(clf_t *c, float t, int sensor_ok, fault_t *f);

#endif
