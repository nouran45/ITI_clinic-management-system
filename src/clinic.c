#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h> 
#include "clinic.h"
#include "patients.h"
#include "reservations.h"

// ADD THESE FUNCTION DECLARATIONS HERE:
static void patient_menu(void);
static void staff_menu(void);
static void flow_view_my_record(void);
static void flow_view_my_appointments(void);


// input helpers 
static void read_line(const char *prompt, char *buf, size_t n) {
    if (prompt) printf("%s", prompt);
    if (!fgets(buf, (int)n, stdin)) { buf[0]='\0'; return; }
    size_t L = strlen(buf);
    if (L && buf[L-1]=='\n') buf[L-1] = '\0';
}

static int read_int_range(const char *prompt, int min, int max) {
    char line[128];
    for (;;) {
        if (prompt) printf("%s", prompt);
        if (!fgets(line, sizeof line, stdin)) return min;
        char *end=NULL; long v = strtol(line, &end, 10);
        if (end==line) { printf("Invalid. Try again.\n"); continue; }
        while (*end==' '||*end=='\t') ++end;
        if (*end!='\0' && *end!='\n') { printf("Invalid. Try again.\n"); continue; }
        if (v<min || v>max) { printf("Out of range (%d..%d). Try again.\n", min,max); continue; }
        return (int)v;
    }
}

static bool str_equal(const char *a, const char *b){
    while (*a && (*a==*b)){ ++a; ++b; }
    return (unsigned char)*a == (unsigned char)*b;
}

// admin login
static bool admin_login(void){
    for (int t=1; t<=ADMIN_MAX_TRIES; ++t){
        char in[64];
        printf("Enter admin password (attempt %d/%d): ", t, ADMIN_MAX_TRIES);
        read_line(NULL, in, sizeof in);
        
        if (str_equal(in, ADMIN_PASSWORD)){
            printf("Login successful.\n");
            return true;
        }
        
        printf("Incorrect password.");
        if (t < ADMIN_MAX_TRIES){
            printf(" %d attempts remaining.\n", ADMIN_MAX_TRIES - t);
        } else {
            printf("\n");
        }
    }
    
    printf("Maximum login attempts reached. Access denied.\n");
    return false;
}

//flows: patients
static void flow_add_patient(void){
    Patient p;
    p.id = read_int_range("Enter new patient ID: ", 1, 1000000000);
    if (patients_exists(p.id)){ printf("ID already exists.\n"); return; }
    read_line("Enter name: ", p.name, sizeof p.name);
    p.age = read_int_range("Enter age : ", 0, 120);
    int g = read_int_range("Select gender (1=Male,2=Female): ", 1, 2);
    p.gender = (g==1)?GENDER_MALE:GENDER_FEMALE;

    if (patients_add(&p)){ printf("Patient added:\n"); patients_print_one(&p); }
    else printf("Failed to add patient.\n");
}

static void flow_edit_patient(void){
    int id = read_int_range("Enter patient ID to edit: ", 1, 1000000000);
    Patient cur;
    if (!patients_get(id, &cur)){ printf("Incorrect ID.\n"); return; }
    printf("Current: "); patients_print_one(&cur);

    //Field-by-field editing interface
    printf("\nWhat would you like to edit?\n");
    printf("1) Name\n");
    printf("2) Age\n");
    printf("3) Gender\n");
    printf("0) Cancel\n");
    
    int choice = read_int_range("Choose: ", 0, 3);
    if (choice == 0) return;
    
    Patient upd = cur;
    char tmp[NAME_LEN];
    int g;
    
    switch(choice){
        case 1: // Edit name
            read_line("Enter new name: ", tmp, sizeof tmp);
            strncpy(upd.name, tmp, NAME_LEN-1);
            upd.name[NAME_LEN-1] = '\0';
            break;
            
        case 2: // Edit age
            upd.age = read_int_range("Enter new age : ", 0, 120);
            break;
          
        case 3: // Edit gender
            g = read_int_range("Select gender (1=Male,2=Female): ", 1, 2);
            upd.gender = (g==1)?GENDER_MALE:GENDER_FEMALE;
            break;
    }
    
    if (patients_edit(id, &upd)){
        printf("Updated successfully:\n");
        patients_print_one(&upd);
    } else {
        printf("Edit failed.\n");
    }
}

static void flow_view_patient(void){
    int id = read_int_range("Enter patient ID: ", 1, 1000000000);
    Patient p;
    if (!patients_get(id, &p)) { printf("Incorrect ID.\n"); return; }
    patients_print_one(&p);
}

//flows: reservations
static void flow_reserve(void){
    // Show available slots first
    printf("Available slots:\n");
    reservations_print_available();
    
    // Get patient ID and validate existence
    int id = read_int_range("Enter patient ID: ", 1, 1000000000);
    Patient tmp;
    if (!patients_get(id, &tmp)){
        printf("Error: Patient with ID %d does not exist.\n", id);
        return;
    }
    
    // Show patient info for confirmation
    printf("Patient found: ");
    patients_print_one(&tmp);
    
    // Get slot choice
    int slot = read_int_range("Enter slot index [0..4] to reserve: ", 0, SLOT_COUNT-1);
    
    if (reservations_reserve(slot, id) == 0){
        printf("Reservation successful! Slot reserved for patient ID %d.\n", id);
    } else {
        printf("Reservation failed. Slot may already be taken.\n");
    }
}

static void flow_cancel(void){
    int id = read_int_range("Enter patient ID to cancel reservation: ", 1, 1000000000);
    
    // Check if patient exists
    Patient tmp;
    if (!patients_get(id, &tmp)){
        printf("Error: Patient with ID %d does not exist.\n", id);
        return;
    }
    
    printf("Patient: ");
    patients_print_one(&tmp);
    
    // Ask for confirmation
    printf("Are you sure you want to cancel all reservations for this patient? (1=Yes, 0=No): ");
    int confirm = read_int_range("", 0, 1);
    
    if (confirm == 1){
        if (reservations_cancel_by_patient(id) == 0){
            printf("All reservations for patient ID %d have been cancelled.\n", id);
        } else {
            printf("No reservations found for patient ID %d.\n", id);
        }
    } else {
        printf("Cancellation aborted.\n");
    }
}

//menu
static void admin_menu(void){
    for(;;){
        printf("\n=== ADMIN MENU ===\n");
        printf("1) Add new patient\n");
        printf("2) Edit patient\n");
        printf("3) Reserve a slot\n");
        printf("4) Cancel reservation\n");
        printf("5) View all reservations\n");
        printf("6) View all patients\n");
        printf("0) Logout\n");
        int c = read_int_range("Choose: ", 0, 6);
        if (c==0) return;
        switch(c){
            case 1: flow_add_patient(); break;
            case 2: flow_edit_patient(); break;
            case 3: flow_reserve(); break;
            case 4: flow_cancel(); break;
            case 5: reservations_print_all(); break;
            case 6: patients_print_all(); break;
        }
    }
}

static void user_menu(void){
    for(;;){
        printf("\n=== USER ACCESS ===\n");
        printf("Who are you?\n");
        printf("1) Patient\n");
        printf("2) Doctor/Staff\n");
        printf("0) Back to Main Menu\n");
        
        int user_type = read_int_range("Choose: ", 0, 2);
        
        if (user_type == 0) return;
        else if (user_type == 1) patient_menu();
        else if (user_type == 2) staff_menu();
    }
}

static void patient_menu(void){
    for(;;){
        printf("\n=== PATIENT MENU ===\n");
        printf("1) View my medical record\n");
        printf("2) View my appointments\n");
        printf("3) View available time slots\n");
        printf("0) Back to User Selection\n");
        
        int choice = read_int_range("Choose: ", 0, 3);
        if (choice == 0) return;
        
        switch(choice){
            case 1:
                flow_view_my_record();
                break;
            case 2:
                flow_view_my_appointments();
                break;
            case 3:
                reservations_print_available();
                break;
        }
    }
}

static void staff_menu(void){
    for(;;){
        printf("\n=== MEDICAL STAFF MENU ===\n");
        printf("1) View patient record\n");
        printf("2) View today's reservations\n");
        printf("3) View all patients\n");
        printf("0) Back to User Selection\n");
        
        int choice = read_int_range("Choose: ", 0, 3);
        if (choice == 0) return;
        
        switch(choice){
            case 1:
                flow_view_patient();
                break;
            case 2:
                reservations_print_all();
                break;
            case 3:
                patients_print_all();
                break;
        }
    }
}

static void flow_view_my_record(void){
    int id = read_int_range("Enter your patient ID: ", 1, 1000000000);
    Patient p;
    
    if (!patients_get(id, &p)) {
        printf("Error: Patient with ID %d not found.\n", id);
        return;
    }
    
    printf("\n=== YOUR MEDICAL RECORD ===\n");
    patients_print_one(&p);
}

static void flow_view_my_appointments(void){
    int id = read_int_range("Enter your patient ID: ", 1, 1000000000);
    
    // Check if patient exists first
    Patient p;
    if (!patients_get(id, &p)) {
        printf("Error: Patient with ID %d not found.\n", id);
        return;
    }
    
    printf("\n=== YOUR APPOINTMENTS ===\n");
    printf("Patient: %s (ID: %d)\n", p.name, p.id);
    
    // Use the new API function
    reservations_print_patient_appointments(id);
}

//public 
void clinic_init(void){
    patients_init();
    reservations_init();
}

void clinic_run(void){
    for(;;){
        printf("\n=== CLINIC MANAGEMENT SYSTEM ===\n");
        printf("1) Admin mode\n");
        printf("2) User mode\n");
        printf("0) Exit\n");
        int c = read_int_range("Choose: ", 0, 2);
        if (c==0){ printf("Goodbye.\n"); break; }
        else if (c==1){
            if (admin_login()) admin_menu();
            else break; 
        } else if (c==2){
            user_menu();
        }
    }
}

