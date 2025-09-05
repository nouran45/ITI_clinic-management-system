#ifndef RESERVATIONS_H
#define RESERVATIONS_H

#include "clinic.h"
#include <stdbool.h>  

void reservations_init(void);
void reservations_print_available(void);
void reservations_print_all(void);
int  reservations_reserve(int slot, int patientId);     // 0 ok, -1 bad
int  reservations_cancel_by_patient(int patientId);     // 0 ok, -1 none
// Add these declarations
bool reservations_has_patient(int patientId);
void reservations_print_patient_appointments(int patientId);

#endif
