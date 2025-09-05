#ifndef CLINIC_H
#define CLINIC_H

#include <stdbool.h>

#define NAME_LEN    64
#define SLOT_COUNT  5
#define ADMIN_PASSWORD   "1234"
#define ADMIN_MAX_TRIES  3

/* Program interface */

void clinic_init(void);
void clinic_run(void);

#endif
