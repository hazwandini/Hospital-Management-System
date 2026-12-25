#include "hms.h"

/* =========================================================
   Doctors
   ========================================================= */
int load_doctors(Doctor *arr, int max) {
  ensure_csv(FILE_DOCTORS, "id|name|specialization");
  FILE *f = fopen(FILE_DOCTORS, "r");
  if (!f)
    return 0;
  char line[256];
  int n = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f) && n < max) {
    if (first) {
      first = false;
      continue;
    }
    line[strcspn(line, "\n")] = '\0';
    if (!strlen(line))
      continue;
    Doctor d;
    memset(&d, 0, sizeof(d));
    d.id = atoi(strtok(line, "|"));
    strncpy(d.name, strtok(NULL, "|"), MAX_NAME - 1);
    char *s = strtok(NULL, "|");
    if (s)
      strncpy(d.specialization, s, MAX_NAME - 1);
    arr[n++] = d;
  }
  fclose(f);
  return n;
}
void save_doctor(const Doctor *d) {
  ensure_csv(FILE_DOCTORS, "id|name|specialization");
  FILE *f = fopen(FILE_DOCTORS, "a");
  if (!f)
    return;
  fprintf(f, "%d|%s|%s\n", d->id, d->name, d->specialization);
  fclose(f);
}
bool find_doctor(int id, Doctor *out) {
  Doctor arr[128];
  int n = load_doctors(arr, 128);
  for (int i = 0; i < n; i++)
    if (arr[i].id == id) {
      *out = arr[i];
      return true;
    }
  return false;
}

/* =========================================================
   Patients
   ========================================================= */
int load_patients(Patient *arr, int max) {
  ensure_csv(FILE_PATIENTS, "id|name");
  FILE *f = fopen(FILE_PATIENTS, "r");
  if (!f)
    return 0;
  char line[256];
  int n = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f) && n < max) {
    if (first) {
      first = false;
      continue;
    }
    line[strcspn(line, "\n")] = '\0';
    if (!strlen(line))
      continue;
    Patient p;
    memset(&p, 0, sizeof(p));
    p.id = atoi(strtok(line, "|"));
    char *nm = strtok(NULL, "|");
    if (nm)
      strncpy(p.name, nm, MAX_NAME - 1);
    arr[n++] = p;
  }
  fclose(f);
  return n;
}
void save_patient(const Patient *p) {
  ensure_csv(FILE_PATIENTS, "id|name");
  FILE *f = fopen(FILE_PATIENTS, "a");
  if (!f)
    return;
  fprintf(f, "%d|%s\n", p->id, p->name);
  fclose(f);
}
bool find_patient(int id, Patient *out) {
  Patient arr[256];
  int n = load_patients(arr, 256);
  for (int i = 0; i < n; i++)
    if (arr[i].id == id) {
      *out = arr[i];
      return true;
    }
  return false;
}

/* =========================================================
   Nurses
   ========================================================= */
int load_nurses(Nurse *arr, int max) {
  ensure_csv(FILE_NURSES, "id|name");
  FILE *f = fopen(FILE_NURSES, "r");
  if (!f)
    return 0;
  char line[256];
  int n = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f) && n < max) {
    if (first) {
      first = false;
      continue;
    }
    line[strcspn(line, "\n")] = '\0';
    if (!strlen(line))
      continue;
    Nurse nu;
    memset(&nu, 0, sizeof(nu));
    nu.id = atoi(strtok(line, "|"));
    char *nm = strtok(NULL, "|");
    if (nm)
      strncpy(nu.name, nm, MAX_NAME - 1);
    arr[n++] = nu;
  }
  fclose(f);
  return n;
}
void save_nurse(const Nurse *nu) {
  ensure_csv(FILE_NURSES, "id|name");
  FILE *f = fopen(FILE_NURSES, "a");
  if (!f)
    return;
  fprintf(f, "%d|%s\n", nu->id, nu->name);
  fclose(f);
}

/* =========================================================
   Schedules
   ========================================================= */
int load_schedules(Schedule *arr, int max) {
  ensure_csv(FILE_SCHEDULES, "id|doctor_id|date|start|end|available");
  FILE *f = fopen(FILE_SCHEDULES, "r");
  if (!f)
    return 0;
  char line[256];
  int n = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f) && n < max) {
    if (first) {
      first = false;
      continue;
    }
    line[strcspn(line, "\n")] = '\0';
    if (!strlen(line))
      continue;
    Schedule s;
    memset(&s, 0, sizeof(s));
    s.id = atoi(strtok(line, "|"));
    s.doctor_id = atoi(strtok(NULL, "|"));
    strncpy(s.date, strtok(NULL, "|"), MAX_DATE - 1);
    strncpy(s.start, strtok(NULL, "|"), 7);
    strncpy(s.end, strtok(NULL, "|"), 7);
    s.available = atoi(strtok(NULL, "|"));
    arr[n++] = s;
  }
  fclose(f);
  return n;
}
void save_schedule(const Schedule *s) {
  ensure_csv(FILE_SCHEDULES, "id|doctor_id|date|start|end|available");
  FILE *f = fopen(FILE_SCHEDULES, "a");
  if (!f)
    return;
  fprintf(f, "%d|%d|%s|%s|%s|%d\n", s->id, s->doctor_id, s->date, s->start,
          s->end, s->available);
  fclose(f);
}
void update_schedules(Schedule *arr, int n) {
  FILE *f = fopen(FILE_SCHEDULES, "w");
  if (!f)
    return;
  fprintf(f, "id|doctor_id|date|start|end|available\n");
  for (int i = 0; i < n; i++)
    fprintf(f, "%d|%d|%s|%s|%s|%d\n", arr[i].id, arr[i].doctor_id, arr[i].date,
            arr[i].start, arr[i].end, arr[i].available);
  fclose(f);
}

/* =========================================================
   Appointments
   ========================================================= */
int load_appointments(Appointment *arr, int max) {
  ensure_csv(FILE_APPOINTMENTS,
             "id|patient_id|doctor_id|schedule_id|date|status|reason");
  FILE *f = fopen(FILE_APPOINTMENTS, "r");
  if (!f)
    return 0;
  char line[512];
  int n = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f) && n < max) {
    if (first) {
      first = false;
      continue;
    }
    line[strcspn(line, "\n")] = '\0';
    if (!strlen(line))
      continue;
    Appointment a;
    memset(&a, 0, sizeof(a));
    a.id = atoi(strtok(line, "|"));
    a.patient_id = atoi(strtok(NULL, "|"));
    a.doctor_id = atoi(strtok(NULL, "|"));
    a.schedule_id = atoi(strtok(NULL, "|"));
    strncpy(a.date, strtok(NULL, "|"), MAX_DATE - 1);
    strncpy(a.status, strtok(NULL, "|"), 15);
    char *r = strtok(NULL, "|");
    if (r)
      strncpy(a.reason, r, MAX_NOTE - 1);
    arr[n++] = a;
  }
  fclose(f);
  return n;
}
void save_appointment(const Appointment *a) {
  ensure_csv(FILE_APPOINTMENTS,
             "id|patient_id|doctor_id|schedule_id|date|status|reason");
  FILE *f = fopen(FILE_APPOINTMENTS, "a");
  if (!f)
    return;
  fprintf(f, "%d|%d|%d|%d|%s|%s|%s\n", a->id, a->patient_id, a->doctor_id,
          a->schedule_id, a->date, a->status, a->reason);
  fclose(f);
}
void update_appointments(Appointment *arr, int n) {
  FILE *f = fopen(FILE_APPOINTMENTS, "w");
  if (!f)
    return;
  fprintf(f, "id|patient_id|doctor_id|schedule_id|date|status|reason\n");
  for (int i = 0; i < n; i++)
    fprintf(f, "%d|%d|%d|%d|%s|%s|%s\n", arr[i].id, arr[i].patient_id,
            arr[i].doctor_id, arr[i].schedule_id, arr[i].date, arr[i].status,
            arr[i].reason);
  fclose(f);
}

/* =========================================================
   Payments
   ========================================================= */
int load_payments(Payment *arr, int max) {
  ensure_csv(FILE_PAYMENTS, "id|patient_id|appointment_id|amount|date|status");
  FILE *f = fopen(FILE_PAYMENTS, "r");
  if (!f)
    return 0;
  char line[256];
  int n = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f) && n < max) {
    if (first) {
      first = false;
      continue;
    }
    line[strcspn(line, "\n")] = '\0';
    if (!strlen(line))
      continue;
    Payment p;
    memset(&p, 0, sizeof(p));
    p.id = atoi(strtok(line, "|"));
    p.patient_id = atoi(strtok(NULL, "|"));
    p.appointment_id = atoi(strtok(NULL, "|"));
    p.amount = atof(strtok(NULL, "|"));
    strncpy(p.date, strtok(NULL, "|"), MAX_DATE - 1);
    char *s = strtok(NULL, "|");
    if (s)
      strncpy(p.status, s, 15);
    arr[n++] = p;
  }
  fclose(f);
  return n;
}
void save_payment(const Payment *p) {
  ensure_csv(FILE_PAYMENTS, "id|patient_id|appointment_id|amount|date|status");
  FILE *f = fopen(FILE_PAYMENTS, "a");
  if (!f)
    return;
  fprintf(f, "%d|%d|%d|%.2f|%s|%s\n", p->id, p->patient_id, p->appointment_id,
          p->amount, p->date, p->status);
  fclose(f);
}
void update_payments(Payment *arr, int n) {
  FILE *f = fopen(FILE_PAYMENTS, "w");
  if (!f)
    return;
  fprintf(f, "id|patient_id|appointment_id|amount|date|status\n");
  for (int i = 0; i < n; i++)
    fprintf(f, "%d|%d|%d|%.2f|%s|%s\n", arr[i].id, arr[i].patient_id,
            arr[i].appointment_id, arr[i].amount, arr[i].date, arr[i].status);
  fclose(f);
}

/* =========================================================
   Complaints
   ========================================================= */
int load_complaints(Complaint *arr, int max) {
  ensure_csv(FILE_COMPLAINTS, "id|patient_id|date|subject|description|status");
  FILE *f = fopen(FILE_COMPLAINTS, "r");
  if (!f)
    return 0;
  char line[512];
  int n = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f) && n < max) {
    if (first) {
      first = false;
      continue;
    }
    line[strcspn(line, "\n")] = '\0';
    if (!strlen(line))
      continue;
    Complaint c;
    memset(&c, 0, sizeof(c));
    c.id = atoi(strtok(line, "|"));
    c.patient_id = atoi(strtok(NULL, "|"));
    strncpy(c.date, strtok(NULL, "|"), MAX_DATE - 1);
    strncpy(c.subject, strtok(NULL, "|"), MAX_NAME - 1);
    strncpy(c.description, strtok(NULL, "|"), MAX_NOTE - 1);
    char *s = strtok(NULL, "|");
    if (s)
      strncpy(c.status, s, 15);
    arr[n++] = c;
  }
  fclose(f);
  return n;
}
void save_complaint(const Complaint *c) {
  ensure_csv(FILE_COMPLAINTS, "id|patient_id|date|subject|description|status");
  FILE *f = fopen(FILE_COMPLAINTS, "a");
  if (!f)
    return;
  fprintf(f, "%d|%d|%s|%s|%s|%s\n", c->id, c->patient_id, c->date, c->subject,
          c->description, c->status);
  fclose(f);
}
void update_complaints(Complaint *arr, int n) {
  FILE *f = fopen(FILE_COMPLAINTS, "w");
  if (!f)
    return;
  fprintf(f, "id|patient_id|date|subject|description|status\n");
  for (int i = 0; i < n; i++)
    fprintf(f, "%d|%d|%s|%s|%s|%s\n", arr[i].id, arr[i].patient_id, arr[i].date,
            arr[i].subject, arr[i].description, arr[i].status);
  fclose(f);
}

/* =========================================================
   Diagnostics
   ========================================================= */
int load_diagnostics(Diagnostic *arr, int max) {
  ensure_csv(FILE_DIAGNOSTICS,
             "id|doctor_id|patient_id|appointment_id|date|diagnosis|treatment");
  FILE *f = fopen(FILE_DIAGNOSTICS, "r");
  if (!f)
    return 0;
  char line[1024];
  int n = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f) && n < max) {
    if (first) {
      first = false;
      continue;
    }
    line[strcspn(line, "\n")] = '\0';
    if (!strlen(line))
      continue;
    Diagnostic d;
    memset(&d, 0, sizeof(d));
    d.id = atoi(strtok(line, "|"));
    d.doctor_id = atoi(strtok(NULL, "|"));
    d.patient_id = atoi(strtok(NULL, "|"));
    d.appointment_id = atoi(strtok(NULL, "|"));
    strncpy(d.date, strtok(NULL, "|"), MAX_DATE - 1);
    strncpy(d.diagnosis, strtok(NULL, "|"), MAX_NOTE - 1);
    char *t = strtok(NULL, "|");
    if (t)
      strncpy(d.treatment, t, MAX_NOTE - 1);
    arr[n++] = d;
  }
  fclose(f);
  return n;
}
void save_diagnostic(const Diagnostic *d) {
  ensure_csv(FILE_DIAGNOSTICS,
             "id|doctor_id|patient_id|appointment_id|date|diagnosis|treatment");
  FILE *f = fopen(FILE_DIAGNOSTICS, "a");
  if (!f)
    return;
  fprintf(f, "%d|%d|%d|%d|%s|%s|%s\n", d->id, d->doctor_id, d->patient_id,
          d->appointment_id, d->date, d->diagnosis, d->treatment);
  fclose(f);
}

/* =========================================================
   Inventory
   ========================================================= */
int load_inventory(Inventory *arr, int max) {
  ensure_csv(FILE_INVENTORY, "id|name|category|quantity|price");
  FILE *f = fopen(FILE_INVENTORY, "r");
  if (!f)
    return 0;
  char line[256];
  int n = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f) && n < max) {
    if (first) {
      first = false;
      continue;
    }
    line[strcspn(line, "\n")] = '\0';
    if (!strlen(line))
      continue;
    Inventory iv;
    memset(&iv, 0, sizeof(iv));
    iv.id = atoi(strtok(line, "|"));
    strncpy(iv.name, strtok(NULL, "|"), MAX_NAME - 1);
    strncpy(iv.category, strtok(NULL, "|"), MAX_NAME - 1);
    iv.quantity = atoi(strtok(NULL, "|"));
    iv.price = atof(strtok(NULL, "|"));
    arr[n++] = iv;
  }
  fclose(f);
  return n;
}
void save_inventory(const Inventory *iv) {
  ensure_csv(FILE_INVENTORY, "id|name|category|quantity|price");
  FILE *f = fopen(FILE_INVENTORY, "a");
  if (!f)
    return;
  fprintf(f, "%d|%s|%s|%d|%.2f\n", iv->id, iv->name, iv->category, iv->quantity,
          iv->price);
  fclose(f);
}
void update_inventory(Inventory *arr, int n) {
  FILE *f = fopen(FILE_INVENTORY, "w");
  if (!f)
    return;
  fprintf(f, "id|name|category|quantity|price\n");
  for (int i = 0; i < n; i++)
    fprintf(f, "%d|%s|%s|%d|%.2f\n", arr[i].id, arr[i].name, arr[i].category,
            arr[i].quantity, arr[i].price);
  fclose(f);
}

/* =========================================================
   Daily Notes
   ========================================================= */
int load_notes(DailyNote *arr, int max) {
  ensure_csv(FILE_NOTES, "id|patient_id|date|temp|bp|notes");
  FILE *f = fopen(FILE_NOTES, "r");
  if (!f)
    return 0;
  char line[512];
  int n = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f) && n < max) {
    if (first) {
      first = false;
      continue;
    }
    line[strcspn(line, "\n")] = '\0';
    if (!strlen(line))
      continue;
    DailyNote dn;
    memset(&dn, 0, sizeof(dn));
    dn.id = atoi(strtok(line, "|"));
    dn.patient_id = atoi(strtok(NULL, "|"));
    strncpy(dn.date, strtok(NULL, "|"), MAX_DATE - 1);
    dn.temp = atof(strtok(NULL, "|"));
    strncpy(dn.bp, strtok(NULL, "|"), 15);
    char *nt = strtok(NULL, "|");
    if (nt)
      strncpy(dn.notes, nt, MAX_NOTE - 1);
    arr[n++] = dn;
  }
  fclose(f);
  return n;
}
void save_note(const DailyNote *dn) {
  ensure_csv(FILE_NOTES, "id|patient_id|date|temp|bp|notes");
  FILE *f = fopen(FILE_NOTES, "a");
  if (!f)
    return;
  fprintf(f, "%d|%d|%s|%.1f|%s|%s\n", dn->id, dn->patient_id, dn->date,
          dn->temp, dn->bp, dn->notes);
  fclose(f);
}
