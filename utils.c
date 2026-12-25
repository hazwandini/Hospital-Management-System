#include "hms.h"
#include <sys/stat.h>

void clear_screen(void) {
  printf("\033[2J\033[3J\033[H");
  fflush(stdout);
}
void print_row(const char *t, const char *c) {
  int len = (int)strlen(t), pad = (APP_WIDTH - len) / 2;
  char buf[APP_WIDTH + 1];
  memset(buf, ' ', APP_WIDTH);
  buf[APP_WIDTH] = '\0';
  if (pad >= 0 && pad + len <= APP_WIDTH)
    memcpy(buf + pad, t, len);

  if (strcmp(c, "white") == 0) {
    printf("\x1b[47m\x1b[30m%-*s\n%s\n%-*s\x1b[0m\n", APP_WIDTH, "", buf,
           APP_WIDTH, "");
  } else if (strcmp(c, "green") == 0) {
    printf("\x1b[42m\x1b[30m%-*s\n%s\n%-*s\x1b[0m\n", APP_WIDTH, "", buf,
           APP_WIDTH, "");
  } else {
    printf("\x1b[42m\x1b[30m %-*s\x1b[0m\n", APP_WIDTH - 1, t);
  }
}

void sep(void) {
  printf("\x1b[36m");
  for (int i = 0; i < APP_WIDTH; i++)
    printf("-");
  printf("\x1b[0m\n");
}
void ok(const char *msg) { printf("\x1b[92m  %s\x1b[0m\n", msg); }
void err(const char *msg) { printf("\x1b[91m  %s\x1b[0m\n", msg); }
void enter(void) {
  printf("\nPress Enter to continue...");
  fflush(stdout);
  while (getchar() != '\n')
    ;
}

void get_today(char *buf) {
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);
  strftime(buf, MAX_DATE, "%Y-%m-%d", tm);
}

void readline(const char *prompt, char *buf, int max) {
  if (prompt) {
    printf("%s", prompt);
    fflush(stdout);
  }
  if (fgets(buf, max, stdin))
    buf[strcspn(buf, "\n")] = '\0';
  else
    buf[0] = '\0';
}

int readint(const char *prompt) {
  char tmp[32];
  while (1) {
    if (prompt) {
      printf("%s", prompt);
      fflush(stdout);
    }
    if (fgets(tmp, sizeof(tmp), stdin)) {
      int v;
      if (sscanf(tmp, "%d", &v) == 1)
        return v;
    }
    err("Invalid input.");
  }
}

double readdouble(const char *prompt) {
  char tmp[32];
  while (1) {
    if (prompt) {
      printf("%s", prompt);
      fflush(stdout);
    }
    if (fgets(tmp, sizeof(tmp), stdin)) {
      double v;
      if (sscanf(tmp, "%lf", &v) == 1)
        return v;
    }
    err("Invalid input.");
  }
}

int confirm(const char *msg) {
  char tmp[8];
  printf("%s (y/n): ", msg);
  fflush(stdout);
  fgets(tmp, sizeof(tmp), stdin);
  return (tmp[0] == 'y' || tmp[0] == 'Y');
}
int next_id(const char *file) {
  FILE *f = fopen(file, "r");
  if (!f)
    return 1;
  char line[512];
  int max = 0;
  bool first = true;
  while (fgets(line, sizeof(line), f)) {
    if (first) {
      first = false;
      continue;
    }
    char *tok = strtok(line, "|");
    if (!tok)
      continue; // <-- add this guard
    int id = atoi(tok);
    if (id > max)
      max = id;
  }
  fclose(f);
  return max + 1;
}
void ensure_csv(const char *file, const char *header) {
  #ifdef _WIN32
    mkdir("data");
#else
    mkdir("data", 0777);
#endif
  FILE *f = fopen(file, "r");
  if (f) {
    fclose(f);
    return;
  }
  f = fopen(file, "w");
  if (f) {
    fprintf(f, "%s\n", header);
    fclose(f);
  }
}
