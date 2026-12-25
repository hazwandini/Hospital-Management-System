/*
 * Hospital Management System (HMS)
 * hms.h - Shared header: constants, structs, function declarations
 *
 * Developed By:
 *   Mohammad Sam Yarahmadi          - TP097135
 *   Muhammad Hazwan Dini Bin Mohd Khalil - TP108183
 *   VARELL WINATA SHIA
 *   SYDNEY EZEQUIEL SAMO GUDO
 */

#ifndef HMS_H
#define HMS_H

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* =========================================================
   Constants
   ========================================================= */
#define APP_WIDTH 50
#define MAX_NAME 64
#define MAX_NOTE 256
#define MAX_DATE 12

#define FILE_DOCTORS "data/doctors.csv"
#define FILE_PATIENTS "data/patients.csv"
#define FILE_NURSES "data/nurses.csv"
#define FILE_SCHEDULES "data/schedules.csv"
#define FILE_APPOINTMENTS "data/appointments.csv"
#define FILE_PAYMENTS "data/payments.csv"
#define FILE_COMPLAINTS "data/complaints.csv"
#define FILE_DIAGNOSTICS "data/diagnostics.csv"
#define FILE_INVENTORY "data/inventory.csv"
#define FILE_NOTES "data/daily_notes.csv"

/* =========================================================
   Structs
   ========================================================= */
typedef struct {
  int id;
  char name[MAX_NAME];
  char specialization[MAX_NAME];
} Doctor;
typedef struct {
  int id;
  char name[MAX_NAME];
} Patient;
typedef struct {
  int id;
  char name[MAX_NAME];
} Nurse;
typedef struct {
  int id;
  int doctor_id;
  char date[MAX_DATE];
  char start[8];
  char end[8];
  int available;
} Schedule;
typedef struct {
  int id;
  int patient_id;
  int doctor_id;
  int schedule_id;
  char date[MAX_DATE];
  char status[16];
  char reason[MAX_NOTE];
} Appointment;
typedef struct {
  int id;
  int patient_id;
  int appointment_id;
  double amount;
  char date[MAX_DATE];
  char status[16];
} Payment;
typedef struct {
  int id;
  int patient_id;
  char date[MAX_DATE];
  char subject[MAX_NAME];
  char description[MAX_NOTE];
  char status[16];
} Complaint;
typedef struct {
  int id;
  int doctor_id;
  int patient_id;
  int appointment_id;
  char date[MAX_DATE];
  char diagnosis[MAX_NOTE];
  char treatment[MAX_NOTE];
} Diagnostic;
typedef struct {
  int id;
  char name[MAX_NAME];
  char category[MAX_NAME];
  int quantity;
  double price;
} Inventory;
typedef struct {
  int id;
  int patient_id;
  char date[MAX_DATE];
  double temp;
  char bp[16];
  char notes[MAX_NOTE];
} DailyNote;

/* =========================================================
   Utility function declarations (utils.c)
   ========================================================= */
void clear_screen(void);
void print_row(const char *t, const char *c);
void sep(void);
void ok(const char *msg);
void err(const char *msg);
void enter(void);
void get_today(char *buf);
void readline(const char *prompt, char *buf, int max);
int readint(const char *prompt);
double readdouble(const char *prompt);
int confirm(const char *msg);
int next_id(const char *file);
void ensure_csv(const char *file, const char *header);

/* =========================================================
   File I/O declarations (file_io.c)
   ========================================================= */
int load_doctors(Doctor *arr, int max);
void save_doctor(const Doctor *d);
bool find_doctor(int id, Doctor *out);

int load_patients(Patient *arr, int max);
void save_patient(const Patient *p);
bool find_patient(int id, Patient *out);

int load_nurses(Nurse *arr, int max);
void save_nurse(const Nurse *nu);

int load_schedules(Schedule *arr, int max);
void save_schedule(const Schedule *s);
void update_schedules(Schedule *arr, int n);

int load_appointments(Appointment *arr, int max);
void save_appointment(const Appointment *a);
void update_appointments(Appointment *arr, int n);

int load_payments(Payment *arr, int max);
void save_payment(const Payment *p);
void update_payments(Payment *arr, int n);

int load_complaints(Complaint *arr, int max);
void save_complaint(const Complaint *c);
void update_complaints(Complaint *arr, int n);

int load_diagnostics(Diagnostic *arr, int max);
void save_diagnostic(const Diagnostic *d);

int load_inventory(Inventory *arr, int max);
void save_inventory(const Inventory *iv);
void update_inventory(Inventory *arr, int n);

int load_notes(DailyNote *arr, int max);
void save_note(const DailyNote *dn);

/* =========================================================
   Role menu declarations (roles.c)
   ========================================================= */
void director_menu(void);
void admin_menu(void);
void patient_menu(void);
void doctor_menu(void);
void nurse_menu(void);

#endif /* HMS_H */
