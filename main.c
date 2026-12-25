/*
 * Hospital Management System (HMS)
 * main.c - Utility functions and program entry point
 *
 * Developed By:
 *   Mohammad Sam Yarahmadi          - TP097135
 *   Muhammad Hazwan Dini Bin Mohd Khalil - TP108183
 *   VARELL WINATA SHIA - TP100828
 *   SYDNEY EZEQUIEL SAMO GUDO - TP091723
 */

#include "hms.h"

/* =========================================================
   Main Menu
   ========================================================= */
int main(void) {
  while (1) {
    clear_screen();
    print_row("HOSPITAL MANAGEMENT SYSTEM", "white");
    print_row("1. Director", "green");
    print_row("2. Admin", "green");
    print_row("3. Patient", "green");
    print_row("4. Doctor", "green");
    print_row("5. Nurse", "green");
    print_row("6. Exit", "green");

    int c = readint("> ");
    if (c == 1)
      director_menu();
    else if (c == 2)
      admin_menu();
    else if (c == 3)
      patient_menu();
    else if (c == 4)
      doctor_menu();
    else if (c == 5)
      nurse_menu();
    else if (c == 6) {
      clear_screen();
      printf("\x1b[36m  Goodbye!\x1b[0m\n");
      break;
    } else {
      err("Invalid option.");
      enter();
    }
  }
  return 0;
}
