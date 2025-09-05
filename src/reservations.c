#include <stdio.h>
#include "reservations.h"

// Time slot labels array - ADD THIS
static const char* ranges[SLOT_COUNT] = {
    "2:00pm - 2:30pm",
    "2:30pm - 3:00pm", 
    "3:00pm - 3:30pm",
    "4:00pm - 4:30pm",
    "4:30pm - 5:00pm"
};

// Map slot index -> patient ID (-1 means free)
static int slotToPatient[SLOT_COUNT]; 

// Return the human-readable label for a slot index
static const char* slot_label(int i){
    return (i>=0 && i<SLOT_COUNT) ? ranges[i] : "?";
}

// Mark all slots as free (-1)
void reservations_init(void){
    for (int i=0;i<SLOT_COUNT;++i) slotToPatient[i] = -1;
}

// Print all currently free slots with indices
void reservations_print_available(void){
    int cnt=0;
    for (int i=0;i<SLOT_COUNT;++i)
        if (slotToPatient[i]==-1){ printf("[%d] %s (Available)\n", i, ranges[i]); cnt++; }
    if (!cnt) printf("No available slots.\n");
}

// Print every slot with its status (free or patient ID)
void reservations_print_all(void){
    for (int i=0;i<SLOT_COUNT;++i){
        if (slotToPatient[i]==-1) printf("%s : (free)\n", ranges[i]);
        else                      printf("%s : Patient ID %d\n", ranges[i], slotToPatient[i]);
    }
}

// Reserve a free slot for an existing patient ID
int reservations_reserve(int slot, int patientId){
    if (slot<0 || slot>=SLOT_COUNT) return -1;
    if (slotToPatient[slot] != -1)  return -1;
    slotToPatient[slot] = patientId;
    return 0;
}

// Cancel the reservation held by a patient ID (if any)
int reservations_cancel_by_patient(int patientId){
    for (int i=0;i<SLOT_COUNT;++i)
        if (slotToPatient[i]==patientId){ slotToPatient[i]=-1; return 0; }
    return -1;
}

// ADD YOUR TWO NEW FUNCTIONS HERE:
// function to check if a patient has reservations
bool reservations_has_patient(int patientId) {
    for (int i = 0; i < SLOT_COUNT; i++) {
        if (slotToPatient[i] == patientId) {
            return true;
        }
    }
    return false;
}

// function to get patient's reservations
void reservations_print_patient_appointments(int patientId) {
    int found = 0;
    
    
    for (int i = 0; i < SLOT_COUNT; i++) {
        if (slotToPatient[i] == patientId) {
            printf("- %s\n", ranges[i]);
            found = 1;
        }
    }
    
    if (!found) {
        printf("No appointments found for patient ID %d.\n", patientId);
    }
}