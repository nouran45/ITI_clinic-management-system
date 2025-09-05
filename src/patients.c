#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "patients.h"

/* Internal singly linked list node. */
typedef struct PatientNode {
    Patient data;
    struct PatientNode *next;
} PatientNode;

/* Head pointer and count are private to this module. */
static PatientNode *g_head = NULL;
static int g_count = 0;

/* Find node by ID; returns NULL if not found. */
static PatientNode* find_node(int id){
    for (PatientNode *c = g_head; c; c = c->next)
        if (c->data.id == id) return c;
    return NULL;
}

/* Free all nodes; reset list. */
static void free_all(void){
    PatientNode *c = g_head;
    while (c){
        PatientNode *n = c->next;
        free(c);
        c = n;
    }
    g_head = NULL;
    g_count = 0;
}

void patients_init(void){
    free_all();
}

bool patients_exists(int id){
    return find_node(id) != NULL;
}

bool patients_add(const Patient *p){
    if (!p || p->id <= 0 || p->age < 0 || p->age > 120) return false;
    if (patients_exists(p->id)) return false;

    PatientNode *n = (PatientNode*)malloc(sizeof(*n));
    if (!n) return false;

    n->data = *p;          
    n->next = g_head;      
    g_head = n;
    g_count++;
    return true;
}

bool patients_edit(int id, const Patient *upd){
    PatientNode *n = find_node(id);
    if (!n || !upd) return false;

    /* Keep the same ID; update other fields from *upd safely. */
    snprintf(n->data.name, NAME_LEN, "%s", upd->name);  //prints to a buffer with size limit
    n->data.name[NAME_LEN - 1] = '\0';
    n->data.age    = upd->age;
    n->data.gender = upd->gender;
    return true;
}

bool patients_get(int id, Patient *out){
    PatientNode *n = find_node(id);
    if (!n || !out) return false;
    *out = n->data; /* return a copy */
    return true;
}

static const char* gender_str(Gender g){
    return (g == GENDER_MALE) ? "Male"
         : (g == GENDER_FEMALE) ? "Female"
         : "Unknown";
}

void patients_print_one(const Patient *p){
    if (!p) return;
    printf("ID: %d | Name: %s | Age: %d | Gender: %s\n",
           p->id, p->name, p->age, gender_str(p->gender));
}

void patients_print_all(void){
    if (!g_head){
        printf("No patients.\n");
        return;
    }
    for (PatientNode *c = g_head; c; c = c->next)
        patients_print_one(&c->data);
}

