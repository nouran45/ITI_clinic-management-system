#ifndef PATIENTS_H
#define PATIENTS_H

#include <stdbool.h>
#include "clinic.h"

typedef enum { GENDER_MALE=1, GENDER_FEMALE=2 } Gender;
/* Patient record (kept in a linked list internally) */
typedef struct {
    int    id;
    char   name[NAME_LEN];
    int    age;
    Gender gender;
} Patient;

/* Initialize/clear the in-memory patient list. Frees any previous data. */
void patients_init(void);

/* Add a new patient. 
   Returns false if: ID already exists, invalid fields, or out-of-memory. */
bool patients_add(const Patient *p);

/* Edit an existing patient by ID using fields from *upd (ID is NOT changed).
   Returns false if the patient does not exist or upd is NULL. */
bool patients_edit(int id, const Patient *upd);

/* Fetch a copy of a patient by ID into *out
   Returns false if the patient does not exist or out is NULL*/
bool patients_get(int id, Patient *out);

//Check existence by ID
bool patients_exists(int id);

//print a single patient
void patients_print_one(const Patient *p);

// Print all patients 
void patients_print_all(void);

#endif
