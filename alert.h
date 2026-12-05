#ifndef ALERT_H
#define ALERT_H
#include "classifier.h"
void alert_header(void);
void alert_report(int idx, status_t s, fault_t f);   /* prints "idx,status,fault" */
#endif
