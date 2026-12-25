#include "hms.h"

/* =========================================================
   DIRECTOR
   ========================================================= */
void director_manage_admin(void) {
  while (1) {
    clear_screen();
    print_row("MANAGE STAFF (DIRECTOR)", "white");
    print_row("1. Add Doctor", "green");
    print_row("2. Add Nurse", "green");
    print_row("3. View All Doctors", "green");
    print_row("4. View All Nurses", "green");
    print_row("5. Search Doctor by Name", "green");
    print_row("6. Back", "green");

    int c = readint("> ");
    if (c == 6)
      return;

    if (c == 1) {
      Doctor d;
      memset(&d, 0, sizeof(d));
      d.id = next_id(FILE_DOCTORS);
      readline("  Doctor Name        : ", d.name, MAX_NAME);
      if (!strlen(d.name)) {
        err("Name cannot be empty.");
        enter();
        continue;
      }
      readline("  Specialization     : ", d.specialization, MAX_NAME);
      save_doctor(&d);
      ok("Doctor added!");
      enter();

    } else if (c == 2) {
      Nurse nu;
      memset(&nu, 0, sizeof(nu));
      nu.id = next_id(FILE_NURSES);
      readline("  Nurse Name : ", nu.name, MAX_NAME);
      if (!strlen(nu.name)) {
        err("Name cannot be empty.");
        enter();
        continue;
      }
      save_nurse(&nu);
      ok("Nurse added!");
      enter();

    } else if (c == 3) {
      Doctor arr[128];
      int n = load_doctors(arr, 128);
      clear_screen();
      print_row("ALL DOCTORS", "green");
      printf("  %-4s | %-25s | %s\n", "ID", "Name", "Specialization");
      sep();
      if (!n)
        err("No doctors registered.");
      for (int i = 0; i < n; i++)
        printf("  %-4d | %-25s | %s\n", arr[i].id, arr[i].name,
               arr[i].specialization);
      enter();

    } else if (c == 4) {
      Nurse arr[128];
      int n = load_nurses(arr, 128);
      clear_screen();
      print_row("ALL NURSES", "green");
      printf("  %-4s | %s\n", "ID", "Name");
      sep();
      if (!n)
        err("No nurses registered.");
      for (int i = 0; i < n; i++)
        printf("  %-4d | %s\n", arr[i].id, arr[i].name);
      enter();

    } else if (c == 5) {
      char kw[MAX_NAME];
      readline("  Search name: ", kw, MAX_NAME);
      Doctor arr[128];
      int n = load_doctors(arr, 128);
      clear_screen();
      print_row("SEARCH RESULTS", "green");
      int found = 0;
      for (int i = 0; i < n; i++)
        if (strstr(arr[i].name, kw)) {
          printf("  [%d] %s | %s\n", arr[i].id, arr[i].name,
                 arr[i].specialization);
          found++;
        }
      if (!found)
        err("No results.");
      enter();
    } else {
      err("Invalid option.");
      enter();
    }
  }
}

void director_staff_report(void) {
  clear_screen();
  print_row("STAFF REPORT", "green");
  Doctor docs[128];
  int nd = load_doctors(docs, 128);
  Nurse nurses[128];
  int nn = load_nurses(nurses, 128);
  printf("\n  --- DOCTORS (%d) ---\n", nd);
  sep();
  printf("  %-4s | %-25s | %s\n", "ID", "Name", "Specialization");
  for (int i = 0; i < nd; i++)
    printf("  %-4d | %-25s | %s\n", docs[i].id, docs[i].name,
           docs[i].specialization);
  printf("\n  --- NURSES (%d) ---\n", nn);
  sep();
  printf("  %-4s | %s\n", "ID", "Name");
  for (int i = 0; i < nn; i++)
    printf("  %-4d | %s\n", nurses[i].id, nurses[i].name);
  enter();
}

void director_sales_report(void) {
  while (1) {
    clear_screen();
    print_row("SALES REPORT", "white");
    print_row("1. View All Payments", "green");
    print_row("2. Search by Year", "green");
    print_row("3. Back", "green");
    int c = readint("> ");
    if (c == 3)
      return;
    Payment arr[512];
    int n = load_payments(arr, 512);
    double total = 0;
    if (c == 1) {
      clear_screen();
      print_row("ALL PAYMENTS", "white");
      printf("  %-4s | %-10s | %-12s | %-10s | %s\n", "ID", "Patient", "Date",
             "Amount", "Status");
      sep();
      for (int i = 0; i < n; i++) {
        printf("  %-4d | %-10d | %-12s | RM%-7.2f | %s\n", arr[i].id,
               arr[i].patient_id, arr[i].date, arr[i].amount, arr[i].status);
        if (!strcmp(arr[i].status, "Paid"))
          total += arr[i].amount;
      }
      sep();
      printf("  Total Collected: RM %.2f\n", total);
      enter();
    } else if (c == 2) {
      int year = readint("  Enter year: ");
      char ys[8];
      snprintf(ys, 8, "%d", year);
      clear_screen();
      print_row("YEARLY SALES", "white");
      printf("  %-4s | %-12s | %-10s | %s\n", "ID", "Date", "Amount", "Status");
      sep();
      for (int i = 0; i < n; i++)
        if (!strncmp(arr[i].date, ys, 4)) {
          printf("  %-4d | %-12s | RM%-7.2f | %s\n", arr[i].id, arr[i].date,
                 arr[i].amount, arr[i].status);
          if (!strcmp(arr[i].status, "Paid"))
            total += arr[i].amount;
        }
      sep();
      printf("  Total for %d: RM %.2f\n", year, total);
      enter();
    } else {
      err("Invalid option.");
      enter();
    }
  }
}

void director_menu(void) {
  while (1) {
    clear_screen();
    print_row("DIRECTOR MENU", "white");
    print_row("1. Manage Staff", "green");
    print_row("2. Staff Report", "green");
    print_row("3. Sales Report", "green");
    print_row("4. Back", "green");
    int c = readint("> ");
    if (c == 1)
      director_manage_admin();
    else if (c == 2) {
      clear_screen();
      director_staff_report();
    } else if (c == 3)
      director_sales_report();
    else if (c == 4)
      return;
    else {
      err("Invalid option.");
      enter();
    }
  }
}

/* =========================================================
   ADMIN
   ========================================================= */
void admin_register(void) {
  while (1) {
    clear_screen();
    print_row("REGISTER NEW USER", "white");
    print_row("1. Register Patient", "green");
    print_row("2. Register Doctor", "green");
    print_row("3. Register Nurse", "green");
    print_row("4. Back", "green");
    int c = readint("> ");
    if (c == 4)
      return;

    if (c == 1) {
      Patient p;
      memset(&p, 0, sizeof(p));
      p.id = next_id(FILE_PATIENTS);
      readline("  Patient Name : ", p.name, MAX_NAME);
      if (!strlen(p.name)) {
        err("Name cannot be empty.");
        enter();
        continue;
      }
      save_patient(&p);
      ok("Patient registered!");
      printf("  Patient ID: %d\n", p.id);
      enter();
    } else if (c == 2) {
      Doctor d;
      memset(&d, 0, sizeof(d));
      d.id = next_id(FILE_DOCTORS);
      readline("  Doctor Name        : ", d.name, MAX_NAME);
      if (!strlen(d.name)) {
        err("Name cannot be empty.");
        enter();
        continue;
      }
      readline("  Specialization     : ", d.specialization, MAX_NAME);
      save_doctor(&d);
      ok("Doctor registered!");
      printf("  Doctor ID: %d\n", d.id);
      enter();
    } else if (c == 3) {
      Nurse nu;
      memset(&nu, 0, sizeof(nu));
      nu.id = next_id(FILE_NURSES);
      readline("  Nurse Name : ", nu.name, MAX_NAME);
      if (!strlen(nu.name)) {
        err("Name cannot be empty.");
        enter();
        continue;
      }
      save_nurse(&nu);
      ok("Nurse registered!");
      printf("  Nurse ID: %d\n", nu.id);
      enter();
    } else {
      err("Invalid option.");
      enter();
    }
  }
}

void admin_staff_report(void) {
  while (1) {
    clear_screen();
    print_row("STAFF REPORT", "white");
    print_row("1. View All Doctors", "green");
    print_row("2. View All Nurses", "green");
    print_row("3. Search by Name", "green");
    print_row("4. Back", "green");
    int c = readint("> ");
    if (c == 4)
      return;

    if (c == 1) {
      Doctor arr[128];
      int n = load_doctors(arr, 128);
      clear_screen();
      print_row("ALL DOCTORS", "white");
      printf("  %-4s | %-25s | %s\n", "ID", "Name", "Specialization");
      sep();
      if (!n)
        err("No doctors found.");
      for (int i = 0; i < n; i++)
        printf("  %-4d | %-25s | %s\n", arr[i].id, arr[i].name,
               arr[i].specialization);
      enter();
    } else if (c == 2) {
      Nurse arr[128];
      int n = load_nurses(arr, 128);
      clear_screen();
      print_row("ALL NURSES", "white");
      printf("  %-4s | %s\n", "ID", "Name");
      sep();
      if (!n)
        err("No nurses found.");
      for (int i = 0; i < n; i++)
        printf("  %-4d | %s\n", arr[i].id, arr[i].name);
      enter();
    } else if (c == 3) {
      char kw[MAX_NAME];
      readline("  Name keyword: ", kw, MAX_NAME);
      Doctor darr[128];
      int dn = load_doctors(darr, 128);
      Nurse narr[128];
      int nn = load_nurses(narr, 128);
      clear_screen();
      print_row("SEARCH RESULTS", "white");
      int found = 0;
      for (int i = 0; i < dn; i++)
        if (strstr(darr[i].name, kw)) {
          printf("  [Doctor %d] %s | %s\n", darr[i].id, darr[i].name,
                 darr[i].specialization);
          found++;
        }
      for (int i = 0; i < nn; i++)
        if (strstr(narr[i].name, kw)) {
          printf("  [Nurse  %d] %s\n", narr[i].id, narr[i].name);
          found++;
        }
      if (!found)
        err("No results.");
      enter();
    } else {
      err("Invalid option.");
      enter();
    }
  }
}

void admin_complaint_report(void) {
  while (1) {
    clear_screen();
    print_row("COMPLAINT REPORT", "white");
    print_row("1. View All Complaints", "green");
    print_row("2. Search by Patient ID", "green");
    print_row("3. Close a Complaint", "green");
    print_row("4. Back", "green");
    int c = readint("> ");
    if (c == 4)
      return;
    Complaint arr[256];
    int n = load_complaints(arr, 256);

    if (c == 1) {
      clear_screen();
      print_row("ALL COMPLAINTS", "white");
      printf("  %-4s | %-6s | %-12s | %-20s | %s\n", "ID", "Pt ID", "Date",
             "Subject", "Status");
      sep();
      if (!n)
        err("No complaints.");
      for (int i = 0; i < n; i++)
        printf("  %-4d | %-6d | %-12s | %-20s | %s\n", arr[i].id,
               arr[i].patient_id, arr[i].date, arr[i].subject, arr[i].status);
      enter();
    } else if (c == 2) {
      int pid = readint("  Patient ID: ");
      clear_screen();
      print_row("PATIENT COMPLAINTS", "white");
      int found = 0;
      for (int i = 0; i < n; i++)
        if (arr[i].patient_id == pid) {
          printf("  [%d] %s | %s\n  Desc: %s\n", arr[i].id, arr[i].subject,
                 arr[i].status, arr[i].description);
          sep();
          found++;
        }
      if (!found)
        err("No complaints for this patient.");
      enter();
    } else if (c == 3) {
      int cid = readint("  Complaint ID to close: ");
      bool found = false;
      for (int i = 0; i < n; i++)
        if (arr[i].id == cid) {
          strcpy(arr[i].status, "Closed");
          found = true;
        }
      if (found) {
        update_complaints(arr, n);
        ok("Complaint closed.");
      } else
        err("Not found.");
      enter();
    } else {
      err("Invalid option.");
      enter();
    }
  }
}

void admin_menu(void) {
  while (1) {
    clear_screen();
    print_row("ADMIN MENU", "white");
    print_row("1. Register New User", "green");
    print_row("2. Staff Report", "green");
    print_row("3. Complaint Report", "green");
    print_row("4. Back", "green");
    int c = readint("> ");
    if (c == 1)
      admin_register();
    else if (c == 2)
      admin_staff_report();
    else if (c == 3)
      admin_complaint_report();
    else if (c == 4)
      return;
    else {
      err("Invalid option.");
      enter();
    }
  }
}

/* =========================================================
   PATIENT
   ========================================================= */
void patient_appointment(void) {
  while (1) {
    clear_screen();
    print_row("APPOINTMENT MANAGEMENT", "white");
    print_row("1. Book Appointment", "green");
    print_row("2. View My Appointments", "green");
    print_row("3. Reschedule", "green");
    print_row("4. Cancel Appointment", "green");
    print_row("5. Back", "green");
    int c = readint("> ");
    if (c == 5)
      return;

    if (c == 1) {
      Doctor docs[128];
      int nd = load_doctors(docs, 128);
      if (!nd) {
        err("No doctors available.");
        enter();
        continue;
      }
      clear_screen();
      print_row("AVAILABLE DOCTORS", "white");
      printf("  %-4s | %-25s | %s\n", "ID", "Name", "Specialization");
      sep();
      for (int i = 0; i < nd; i++)
        printf("  %-4d | %-25s | %s\n", docs[i].id, docs[i].name,
               docs[i].specialization);

      int doc_id = readint("\n  Enter Doctor ID: ");
      Doctor doc;
      bool doc_ok = false;
      for (int i = 0; i < nd; i++)
        if (docs[i].id == doc_id) {
          doc = docs[i];
          doc_ok = true;
          break;
        }
      if (!doc_ok) {
        err("Doctor not found.");
        enter();
        continue;
      }

      Schedule scheds[256];
      int ns = load_schedules(scheds, 256);
      printf("\n  Available Slots for Dr. %s:\n", doc.name);
      printf("  %-4s | %-12s | %-8s | %s\n", "ID", "Date", "Start", "End");
      sep();
      int slot_count = 0;
      for (int i = 0; i < ns; i++)
        if (scheds[i].doctor_id == doc_id && scheds[i].available) {
          printf("  %-4d | %-12s | %-8s | %s\n", scheds[i].id, scheds[i].date,
                 scheds[i].start, scheds[i].end);
          slot_count++;
        }
      if (!slot_count) {
        err("No available slots.");
        enter();
        continue;
      }

      int sid = readint("\n  Enter Slot ID: ");
      int slot_idx = -1;
      for (int i = 0; i < ns; i++)
        if (scheds[i].id == sid && scheds[i].doctor_id == doc_id &&
            scheds[i].available)
          slot_idx = i;
      if (slot_idx < 0) {
        err("Invalid slot.");
        enter();
        continue;
      }

      int pid = readint("  Your Patient ID: ");
      Patient pt;
      if (!find_patient(pid, &pt)) {
        err("Patient not found.");
        enter();
        continue;
      }
      char reason[MAX_NOTE];
      readline("  Reason: ", reason, MAX_NOTE);

      Appointment a;
      memset(&a, 0, sizeof(a));
      a.id = next_id(FILE_APPOINTMENTS);
      a.patient_id = pid;
      a.doctor_id = doc_id;
      a.schedule_id = sid;
      strcpy(a.date, scheds[slot_idx].date);
      strcpy(a.status, "Booked");
      strcpy(a.reason, reason);
      save_appointment(&a);
      scheds[slot_idx].available = 0;
      update_schedules(scheds, ns);

      Payment pay;
      memset(&pay, 0, sizeof(pay));
      pay.id = next_id(FILE_PAYMENTS);
      pay.patient_id = pid;
      pay.appointment_id = a.id;
      pay.amount = 50.00;
      get_today(pay.date);
      strcpy(pay.status, "Pending");
      save_payment(&pay);
      ok("Appointment booked! Pending payment of RM 50.00 created.");
      enter();

    } else if (c == 2) {
      int pid = readint("  Your Patient ID: ");
      Appointment arr[256];
      int n = load_appointments(arr, 256);
      clear_screen();
      print_row("MY APPOINTMENTS", "white");
      printf("  %-4s | %-10s | %-12s | %-12s | %s\n", "ID", "Doctor ID", "Date",
             "Status", "Reason");
      sep();
      int found = 0;
      for (int i = 0; i < n; i++)
        if (arr[i].patient_id == pid) {
          printf("  %-4d | %-10d | %-12s | %-12s | %s\n", arr[i].id,
                 arr[i].doctor_id, arr[i].date, arr[i].status, arr[i].reason);
          found++;
        }
      if (!found)
        err("No appointments found.");
      enter();

    } else if (c == 3) {
      int pid = readint("  Your Patient ID: ");
      int aid = readint("  Appointment ID to reschedule: ");
      Appointment arr[256];
      int n = load_appointments(arr, 256);
      int idx = -1;
      for (int i = 0; i < n; i++)
        if (arr[i].id == aid && arr[i].patient_id == pid &&
            !strcmp(arr[i].status, "Booked"))
          idx = i;
      if (idx < 0) {
        err("Not found or not reschedulable.");
        enter();
        continue;
      }

      Schedule scheds[256];
      int ns = load_schedules(scheds, 256);
      for (int i = 0; i < ns; i++)
        if (scheds[i].id == arr[idx].schedule_id)
          scheds[i].available = 1;
      update_schedules(scheds, ns);

      printf("  Available slots for Doctor %d:\n", arr[idx].doctor_id);
      printf("  %-4s | %-12s | %-8s | %s\n", "ID", "Date", "Start", "End");
      sep();
      for (int i = 0; i < ns; i++)
        if (scheds[i].doctor_id == arr[idx].doctor_id && scheds[i].available)
          printf("  %-4d | %-12s | %-8s | %s\n", scheds[i].id, scheds[i].date,
                 scheds[i].start, scheds[i].end);

      int new_sid = readint("  New Slot ID: ");
      int new_slot_idx = -1;
      for (int i = 0; i < ns; i++)
        if (scheds[i].id == new_sid &&
            scheds[i].doctor_id == arr[idx].doctor_id && scheds[i].available)
          new_slot_idx = i;
      if (new_slot_idx < 0) {
        err("Invalid slot.");
        for (int i = 0; i < ns; i++)
          if (scheds[i].id == arr[idx].schedule_id)
            scheds[i].available = 0;
        update_schedules(scheds, ns);
        enter();
        continue;
      }
      arr[idx].schedule_id = new_sid;
      strcpy(arr[idx].date, scheds[new_slot_idx].date);
      scheds[new_slot_idx].available = 0;
      update_appointments(arr, n);
      update_schedules(scheds, ns);
      ok("Appointment rescheduled.");
      enter();

    } else if (c == 4) {
      int pid = readint("  Your Patient ID: ");
      int aid = readint("  Appointment ID to cancel: ");
      Appointment arr[256];
      int n = load_appointments(arr, 256);
      int idx = -1;
      for (int i = 0; i < n; i++)
        if (arr[i].id == aid && arr[i].patient_id == pid &&
            !strcmp(arr[i].status, "Booked"))
          idx = i;
      if (idx < 0) {
        err("Appointment not found.");
        enter();
        continue;
      }
      if (!confirm("  Confirm cancel?")) {
        enter();
        continue;
      }
      strcpy(arr[idx].status, "Cancelled");
      Schedule scheds[256];
      int ns = load_schedules(scheds, 256);
      for (int i = 0; i < ns; i++)
        if (scheds[i].id == arr[idx].schedule_id)
          scheds[i].available = 1;
      update_appointments(arr, n);
      update_schedules(scheds, ns);
      ok("Appointment cancelled.");
      enter();
    } else {
      err("Invalid option.");
      enter();
    }
  }
}

void patient_payment(void) {
  while (1) {
    clear_screen();
    print_row("PAYMENT MANAGEMENT", "white");
    print_row("1. Pay Pending Bill", "green");
    print_row("2. View My Payments", "green");
    print_row("3. Search by Appointment ID", "green");
    print_row("4. Back", "green");
    int c = readint("> ");
    if (c == 4)
      return;
    Payment arr[256];
    int n = load_payments(arr, 256);

    if (c == 1) {
      int pid = readint("  Your Patient ID: ");
      clear_screen();
      print_row("PENDING BILLS", "white");
      printf("  %-4s | %-6s | %-12s | %s\n", "ID", "Appt", "Date", "Amount");
      sep();
      int found = 0;
      for (int i = 0; i < n; i++)
        if (arr[i].patient_id == pid && !strcmp(arr[i].status, "Pending")) {
          printf("  %-4d | %-6d | %-12s | RM %.2f\n", arr[i].id,
                 arr[i].appointment_id, arr[i].date, arr[i].amount);
          found++;
        }
      if (!found) {
        err("No pending bills.");
        enter();
        continue;
      }
      int pay_id = readint("  Bill ID to pay: ");
      for (int i = 0; i < n; i++)
        if (arr[i].id == pay_id && arr[i].patient_id == pid &&
            !strcmp(arr[i].status, "Pending")) {
          printf("  Amount: RM %.2f\n", arr[i].amount);
          if (confirm("  Confirm payment?")) {
            strcpy(arr[i].status, "Paid");
            get_today(arr[i].date);
            update_payments(arr, n);
            ok("Payment successful!");
          }
          break;
        }
      enter();
    } else if (c == 2) {
      int pid = readint("  Your Patient ID: ");
      clear_screen();
      print_row("MY PAYMENTS", "white");
      printf("  %-4s | %-12s | %-8s | %-10s | %s\n", "ID", "Date", "Appt ID",
             "Amount", "Status");
      sep();
      int found = 0;
      for (int i = 0; i < n; i++)
        if (arr[i].patient_id == pid) {
          printf("  %-4d | %-12s | %-8d | RM%-7.2f | %s\n", arr[i].id,
                 arr[i].date, arr[i].appointment_id, arr[i].amount,
                 arr[i].status);
          found++;
        }
      if (!found)
        err("No payments found.");
      enter();
    } else if (c == 3) {
      int appt_id = readint("  Appointment ID: ");
      clear_screen();
      print_row("PAYMENT BY APPOINTMENT", "white");
      int found = 0;
      for (int i = 0; i < n; i++)
        if (arr[i].appointment_id == appt_id) {
          printf("  ID:%d | RM%.2f | %s | %s\n", arr[i].id, arr[i].amount,
                 arr[i].date, arr[i].status);
          found++;
        }
      if (!found)
        err("No payment found.");
      enter();
    } else {
      err("Invalid option.");
      enter();
    }
  }
}

void patient_complaint(void) {
  while (1) {
    clear_screen();
    print_row("COMPLAINT MANAGEMENT", "white");
    print_row("1. Issue New Complaint", "green");
    print_row("2. View My Complaints", "green");
    print_row("3. Search by ID", "green");
    print_row("4. Back", "green");
    int c = readint("> ");
    if (c == 4)
      return;

    if (c == 1) {
      int pid = readint("  Your Patient ID: ");
      Patient tmp;
      if (!find_patient(pid, &tmp)) {
        err("Patient not found.");
        enter();
        continue;
      }
      Complaint co;
      memset(&co, 0, sizeof(co));
      co.id = next_id(FILE_COMPLAINTS);
      co.patient_id = pid;
      get_today(co.date);
      readline("  Subject     : ", co.subject, MAX_NAME);
      if (!strlen(co.subject)) {
        err("Subject cannot be empty.");
        enter();
        continue;
      }
      readline("  Description : ", co.description, MAX_NOTE);
      strcpy(co.status, "Open");
      save_complaint(&co);
      ok("Complaint submitted!");
      printf("  ID: %d\n", co.id);
      enter();
    } else {
      int pid = readint("  Your Patient ID: ");
      Complaint arr[256];
      int n = load_complaints(arr, 256);
      if (c == 2) {
        clear_screen();
        print_row("MY COMPLAINTS", "white");
        printf("  %-4s | %-12s | %-20s | %s\n", "ID", "Date", "Subject",
               "Status");
        sep();
        int found = 0;
        for (int i = 0; i < n; i++)
          if (arr[i].patient_id == pid) {
            printf("  %-4d | %-12s | %-20s | %s\n", arr[i].id, arr[i].date,
                   arr[i].subject, arr[i].status);
            found++;
          }
        if (!found)
          err("No complaints found.");
        enter();
      } else if (c == 3) {
        int cid = readint("  Complaint ID: ");
        clear_screen();
        print_row("COMPLAINT DETAIL", "white");
        int found = 0;
        for (int i = 0; i < n; i++)
          if (arr[i].id == cid && arr[i].patient_id == pid) {
            printf("  ID:%d | %s | %s\n  Subject: %s\n  Desc: %s\n", arr[i].id,
                   arr[i].date, arr[i].status, arr[i].subject,
                   arr[i].description);
            found++;
          }
        if (!found)
          err("Not found.");
        enter();
      } else {
        err("Invalid option.");
        enter();
      }
    }
  }
}

void patient_menu(void) {
  while (1) {
    clear_screen();
    print_row("PATIENT MENU", "white");
    print_row("1. Manage Appointments", "green");
    print_row("2. Manage Payments", "green");
    print_row("3. Manage Complaints", "green");
    print_row("4. Back", "green");
    int c = readint("> ");
    if (c == 1)
      patient_appointment();
    else if (c == 2)
      patient_payment();
    else if (c == 3)
      patient_complaint();
    else if (c == 4)
      return;
    else {
      err("Invalid option.");
      enter();
    }
  }
}

/* =========================================================
   DOCTOR
   ========================================================= */
void doctor_menu(void) {
  while (1) {
    clear_screen();
    print_row("DOCTOR MENU", "white");
    print_row("1. Manage My Schedule", "green");
    print_row("2. Add Diagnostic", "green");
    print_row("3. Diagnostic Report", "green");
    print_row("4. Back", "green");
    int c = readint("> ");
    if (c == 4)
      return;

    if (c == 1) {
      while (1) {
        clear_screen();
        print_row("MY SCHEDULE", "white");
        print_row("1. Add Slot", "green");
        print_row("2. View My Slots", "green");
        print_row("3. Search by Date", "green");
        print_row("4. Back", "green");
        int sc = readint("> ");
        if (sc == 4)
          break;
        int doc_id = readint("  Your Doctor ID: ");
        Doctor doc;
        if (!find_doctor(doc_id, &doc)) {
          err("Doctor not found.");
          enter();
          continue;
        }
        Schedule arr[256];
        int n = load_schedules(arr, 256);

        if (sc == 1) {
          Schedule s;
          memset(&s, 0, sizeof(s));
          s.id = next_id(FILE_SCHEDULES);
          s.doctor_id = doc_id;
          readline("  Date  (YYYY-MM-DD): ", s.date, MAX_DATE);
          readline("  Start (HH:MM)     : ", s.start, 8);
          readline("  End   (HH:MM)     : ", s.end, 8);
          s.available = 1;
          save_schedule(&s);
          ok("Slot added!");
          enter();
        } else if (sc == 2) {
          clear_screen();
          print_row("MY SLOTS", "white");
          printf("  %-4s | %-12s | %-8s | %-8s | %s\n", "ID", "Date", "Start",
                 "End", "Status");
          sep();
          int found = 0;
          for (int i = 0; i < n; i++)
            if (arr[i].doctor_id == doc_id) {
              printf("  %-4d | %-12s | %-8s | %-8s | %s\n", arr[i].id,
                     arr[i].date, arr[i].start, arr[i].end,
                     arr[i].available ? "Available" : "Booked");
              found++;
            }
          if (!found)
            err("No slots.");
          enter();
        } else if (sc == 3) {
          char date[MAX_DATE];
          readline("  Date (YYYY-MM-DD): ", date, MAX_DATE);
          clear_screen();
          print_row("SLOTS ON DATE", "white");
          int found = 0;
          for (int i = 0; i < n; i++)
            if (arr[i].doctor_id == doc_id && !strcmp(arr[i].date, date)) {
              printf("  [%d] %s-%s | %s\n", arr[i].id, arr[i].start, arr[i].end,
                     arr[i].available ? "Available" : "Booked");
              found++;
            }
          if (!found)
            err("No slots on that date.");
          enter();
        } else {
          err("Invalid option.");
          enter();
        }
      }

    } else if (c == 2) {
      int doc_id = readint("  Your Doctor ID: ");
      Doctor doc;
      if (!find_doctor(doc_id, &doc)) {
        err("Doctor not found.");
        enter();
        continue;
      }
      Appointment appts[256];
      int na = load_appointments(appts, 256);
      clear_screen();
      print_row("YOUR BOOKED APPOINTMENTS", "white");
      printf("  %-4s | %-10s | %-12s\n", "ID", "Patient ID", "Date");
      sep();
      int found = 0;
      for (int i = 0; i < na; i++)
        if (appts[i].doctor_id == doc_id &&
            !strcmp(appts[i].status, "Booked")) {
          printf("  %-4d | %-10d | %s\n", appts[i].id, appts[i].patient_id,
                 appts[i].date);
          found++;
        }
      if (!found) {
        err("No booked appointments.");
        enter();
        continue;
      }
      int aid = readint("  Appointment ID: ");
      int idx = -1;
      for (int i = 0; i < na; i++)
        if (appts[i].id == aid && appts[i].doctor_id == doc_id)
          idx = i;
      if (idx < 0) {
        err("Not found.");
        enter();
        continue;
      }

      Diagnostic d;
      memset(&d, 0, sizeof(d));
      d.id = next_id(FILE_DIAGNOSTICS);
      d.doctor_id = doc_id;
      d.patient_id = appts[idx].patient_id;
      d.appointment_id = aid;
      get_today(d.date);
      readline("  Diagnosis  : ", d.diagnosis, MAX_NOTE);
      readline("  Treatment  : ", d.treatment, MAX_NOTE);
      save_diagnostic(&d);
      strcpy(appts[idx].status, "Completed");
      update_appointments(appts, na);
      ok("Diagnostic saved. Appointment marked Completed.");
      enter();

    } else if (c == 3) {
      int doc_id = readint("  Your Doctor ID: ");
      Doctor doc;
      if (!find_doctor(doc_id, &doc)) {
        err("Doctor not found.");
        enter();
        continue;
      }
      while (1) {
        clear_screen();
        print_row("DIAGNOSTIC REPORT", "white");
        print_row("1. View All", "green");
        print_row("2. Search by Patient ID", "green");
        print_row("3. Search by Date Range", "green");
        print_row("4. Back", "green");
        int dc = readint("> ");
        if (dc == 4)
          break;
        Diagnostic arr[256];
        int n = load_diagnostics(arr, 256);

        if (dc == 1) {
          clear_screen();
          print_row("ALL DIAGNOSTICS", "white");
          int found = 0;
          for (int i = 0; i < n; i++)
            if (arr[i].doctor_id == doc_id) {
              printf("  [%d] Patient:%d | %s\n  Diag: %s\n  Treat: %s\n",
                     arr[i].id, arr[i].patient_id, arr[i].date,
                     arr[i].diagnosis, arr[i].treatment);
              sep();
              found++;
            }
          if (!found)
            err("No records.");
          enter();
        } else if (dc == 2) {
          int pid = readint("  Patient ID: ");
          clear_screen();
          print_row("BY PATIENT", "white");
          int found = 0;
          for (int i = 0; i < n; i++)
            if (arr[i].doctor_id == doc_id && arr[i].patient_id == pid) {
              printf("  [%d] %s\n  Diag: %s\n  Treat: %s\n", arr[i].id,
                     arr[i].date, arr[i].diagnosis, arr[i].treatment);
              sep();
              found++;
            }
          if (!found)
            err("No records.");
          enter();
        } else if (dc == 3) {
          char from[MAX_DATE], to[MAX_DATE];
          readline("  From (YYYY-MM-DD): ", from, MAX_DATE);
          readline("  To   (YYYY-MM-DD): ", to, MAX_DATE);
          clear_screen();
          print_row("DATE RANGE", "white");
          int found = 0;
          for (int i = 0; i < n; i++)
            if (arr[i].doctor_id == doc_id && strcmp(arr[i].date, from) >= 0 &&
                strcmp(arr[i].date, to) <= 0) {
              printf("  [%d] Patient:%d | %s | %s\n", arr[i].id,
                     arr[i].patient_id, arr[i].date, arr[i].diagnosis);
              found++;
            }
          if (!found)
            err("No records in range.");
          enter();
        } else {
          err("Invalid option.");
          enter();
        }
      }
    } else {
      err("Invalid option.");
      enter();
    }
  }
}

/* =========================================================
   NURSE
   ========================================================= */
void nurse_menu(void) {
  while (1) {
    clear_screen();
    print_row("NURSE MENU", "white");
    print_row("1. View Doctor Schedules", "green");
    print_row("2. Manage Inventory", "green");
    print_row("3. Manage Daily Notes", "green");
    print_row("4. Back", "green");
    int c = readint("> ");
    if (c == 4)
      return;

    if (c == 1) {
      while (1) {
        clear_screen();
        print_row("DOCTOR SCHEDULES", "white");
        print_row("1. View All Available Slots", "green");
        print_row("2. View by Doctor ID", "green");
        print_row("3. View by Date", "green");
        print_row("4. Back", "green");
        int sc = readint("> ");
        if (sc == 4)
          break;
        Schedule arr[256];
        int n = load_schedules(arr, 256);
        Doctor docs[128];
        int nd = load_doctors(docs, 128);

        if (sc == 1) {
          clear_screen();
          print_row("AVAILABLE SLOTS", "white");
          printf("  %-4s | %-20s | %-12s | %-8s | %s\n", "ID", "Doctor", "Date",
                 "Start", "End");
          sep();
          int found = 0;
          for (int i = 0; i < n; i++)
            if (arr[i].available) {
              char dname[MAX_NAME] = "Unknown";
              for (int j = 0; j < nd; j++)
                if (docs[j].id == arr[i].doctor_id) {
                  strncpy(dname, docs[j].name, MAX_NAME - 1);
                  break;
                }
              printf("  %-4d | %-20s | %-12s | %-8s | %s\n", arr[i].id, dname,
                     arr[i].date, arr[i].start, arr[i].end);
              found++;
            }
          if (!found)
            err("No available slots.");
          enter();
        } else if (sc == 2) {
          for (int j = 0; j < nd; j++)
            printf("  [%d] %s\n", docs[j].id, docs[j].name);
          int did = readint("  Doctor ID: ");
          clear_screen();
          print_row("DOCTOR SLOTS", "white");
          printf("  %-4s | %-12s | %-8s | %-8s | %s\n", "ID", "Date", "Start",
                 "End", "Status");
          sep();
          int found = 0;
          for (int i = 0; i < n; i++)
            if (arr[i].doctor_id == did) {
              printf("  %-4d | %-12s | %-8s | %-8s | %s\n", arr[i].id,
                     arr[i].date, arr[i].start, arr[i].end,
                     arr[i].available ? "Available" : "Booked");
              found++;
            }
          if (!found)
            err("No slots.");
          enter();
        } else if (sc == 3) {
          char date[MAX_DATE];
          readline("  Date (YYYY-MM-DD): ", date, MAX_DATE);
          clear_screen();
          print_row("SLOTS ON DATE", "white");
          int found = 0;
          for (int i = 0; i < n; i++)
            if (!strcmp(arr[i].date, date)) {
              char dname[MAX_NAME] = "Unknown";
              for (int j = 0; j < nd; j++)
                if (docs[j].id == arr[i].doctor_id) {
                  strncpy(dname, docs[j].name, MAX_NAME - 1);
                  break;
                }
              printf("  [%d] Dr.%s | %s-%s | %s\n", arr[i].id, dname,
                     arr[i].start, arr[i].end,
                     arr[i].available ? "Available" : "Booked");
              found++;
            }
          if (!found)
            err("No slots.");
          enter();
        } else {
          err("Invalid option.");
          enter();
        }
      }

    } else if (c == 2) {
      while (1) {
        clear_screen();
        print_row("INVENTORY", "white");
        print_row("1. Add Item", "green");
        print_row("2. View All", "green");
        print_row("3. Search by Name", "green");
        print_row("4. Update Quantity", "green");
        print_row("5. Back", "green");
        int ic = readint("> ");
        if (ic == 5)
          break;
        Inventory arr[256];
        int n = load_inventory(arr, 256);

        if (ic == 1) {
          Inventory iv;
          memset(&iv, 0, sizeof(iv));
          iv.id = next_id(FILE_INVENTORY);
          readline("  Name          : ", iv.name, MAX_NAME);
          if (!strlen(iv.name)) {
            err("Name cannot be empty.");
            enter();
            continue;
          }
          readline("  Category      : ", iv.category, MAX_NAME);
          iv.quantity = readint("  Quantity      : ");
          iv.price = readdouble("  Unit Price RM : ");
          save_inventory(&iv);
          ok("Item added!");
          enter();
        } else if (ic == 2) {
          clear_screen();
          print_row("ALL INVENTORY", "green");
          printf("  %-4s | %-20s | %-15s | %-6s | %s\n", "ID", "Name",
                 "Category", "Qty", "Price");
          sep();
          if (!n)
            err("Inventory empty.");
          for (int i = 0; i < n; i++)
            printf("  %-4d | %-20s | %-15s | %-6d | RM %.2f\n", arr[i].id,
                   arr[i].name, arr[i].category, arr[i].quantity, arr[i].price);
          enter();
        } else if (ic == 3) {
          char kw[MAX_NAME];
          readline("  Name keyword: ", kw, MAX_NAME);
          clear_screen();
          print_row("SEARCH RESULTS", "green");
          int found = 0;
          for (int i = 0; i < n; i++)
            if (strstr(arr[i].name, kw)) {
              printf("  [%d] %s | %s | Qty:%d | RM %.2f\n", arr[i].id,
                     arr[i].name, arr[i].category, arr[i].quantity,
                     arr[i].price);
              found++;
            }
          if (!found)
            err("No results.");
          enter();
        } else if (ic == 4) {
          int iid = readint("  Item ID: ");
          int idx = -1;
          for (int i = 0; i < n; i++)
            if (arr[i].id == iid)
              idx = i;
          if (idx < 0) {
            err("Item not found.");
            enter();
            continue;
          }
          printf("  Current qty: %d\n", arr[idx].quantity);
          int qty = readint("  New quantity: ");
          if (qty < 0) {
            err("Cannot be negative.");
            enter();
            continue;
          }
          arr[idx].quantity = qty;
          update_inventory(arr, n);
          ok("Quantity updated.");
          enter();
        } else {
          err("Invalid option.");
          enter();
        }
      }

    } else if (c == 3) {
      while (1) {
        clear_screen();
        print_row("DAILY NOTES", "white");
        print_row("1. Add Note", "green");
        print_row("2. View All Notes", "green");
        print_row("3. Search by Patient ID", "green");
        print_row("4. Search by Date", "green");
        print_row("5. Back", "green");
        int nc = readint("> ");
        if (nc == 5)
          break;
        DailyNote arr[256];
        int n = load_notes(arr, 256);

        if (nc == 1) {
          int pid = readint("  Patient ID: ");
          Patient pt;
          if (!find_patient(pid, &pt)) {
            err("Patient not found.");
            enter();
            continue;
          }
          DailyNote dn;
          memset(&dn, 0, sizeof(dn));
          dn.id = next_id(FILE_NOTES);
          dn.patient_id = pid;
          get_today(dn.date);
          dn.temp = readdouble("  Temperature (C): ");
          readline("  Blood Pressure : ", dn.bp, 16);
          readline("  Notes          : ", dn.notes, MAX_NOTE);
          save_note(&dn);
          ok("Note recorded!");
          enter();
        } else if (nc == 2) {
          clear_screen();
          print_row("ALL DAILY NOTES", "white");
          if (!n) {
            err("No notes.");
            enter();
            continue;
          }
          for (int i = 0; i < n; i++) {
            printf("  [%d] Patient:%d | %s | Temp:%.1fC | BP:%s\n  %s\n",
                   arr[i].id, arr[i].patient_id, arr[i].date, arr[i].temp,
                   arr[i].bp, arr[i].notes);
            sep();
          }
          enter();
        } else if (nc == 3) {
          int pid = readint("  Patient ID: ");
          clear_screen();
          print_row("NOTES BY PATIENT", "white");
          int found = 0;
          for (int i = 0; i < n; i++)
            if (arr[i].patient_id == pid) {
              printf("  [%d] %s | Temp:%.1fC | BP:%s\n  %s\n", arr[i].id,
                     arr[i].date, arr[i].temp, arr[i].bp, arr[i].notes);
              sep();
              found++;
            }
          if (!found)
            err("No notes.");
          enter();
        } else if (nc == 4) {
          char date[MAX_DATE];
          readline("  Date (YYYY-MM-DD): ", date, MAX_DATE);
          clear_screen();
          print_row("NOTES ON DATE", "white");
          int found = 0;
          for (int i = 0; i < n; i++)
            if (!strcmp(arr[i].date, date)) {
              printf("  [%d] Patient:%d | Temp:%.1fC | BP:%s\n", arr[i].id,
                     arr[i].patient_id, arr[i].temp, arr[i].bp);
              found++;
            }
          if (!found)
            err("No notes.");
          enter();
        } else {
          err("Invalid option.");
          enter();
        }
      }
    } else {
      err("Invalid option.");
      enter();
    }
  }
}
