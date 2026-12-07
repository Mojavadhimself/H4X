
#include "user.h"
#include "theme.h"

static const char *state_name(int s) {
  switch (s) {
    case P_UNUSED:   return "UNUSED";
    case P_USED:     return "USED";
    case P_SLEEPING: return "SLEEPING";
    case P_RUNNABLE: return "RUNNABLE";
    case P_RUNNING:  return "RUNNING";
    case P_ZOMBIE:   return "ZOMBIE";
  }

  return "UNKNOWN";
}

static const char *state_color(int s) {
  switch (s) {
    case P_RUNNING:  return X4AGE_GREEN;
    case P_SLEEPING: return X4AGE_YELLOW;
    case P_ZOMBIE:   return X4AGE_PURPLE;
    case P_UNUSED:   return X4AGE_GRAY;
    default:         return X4AGE_CYAN;
  }
}

static void print_number_field(int value, int width) {
  int digits = 1;
  int n = value;

  if (n < 0) {
    digits++;
    n = -n;
  }

  while (n >= 10) {
    n /= 10;
    digits++;
  }

  uputint(value);

  for (int i = digits; i < width; i++)
    uputs(" ");
}

static void print_text_field(const char *value, int width) {
  int n = ustrlen(value);

  uputs(value);

  for (int i = n; i < width; i++)
    uputs(" ");
}

int cmd_ps(void) {
  struct uproc rows[NPROC];
  int n = ps(rows, NPROC);

  if (n < 0) {
    uputs(X4AGE_RED "  [ERROR] Process query failed\n" X4AGE_RESET);
    return -1;
  }

  uputs("\n");
  uputs(X4AGE_PURPLE "  X4AGE PROCESS MONITOR\n");
  uputs(X4AGE_GRAY "  -----------------------------------------------\n");
  uputs(X4AGE_CYAN "  PID    PPID   STATE       NAME\n");
  uputs(X4AGE_GRAY "  -----------------------------------------------\n");

  for (int i = 0; i < n; i++) {
    print_number_field(rows[i].pid, 7);
    print_number_field(rows[i].parent_pid, 7);

    uputs(state_color(rows[i].state));
    print_text_field(state_name(rows[i].state), 12);
    uputs(X4AGE_RESET);

    uprintf("%s\n", rows[i].name);
  }

  uputs(X4AGE_GRAY "  -----------------------------------------------\n");
  uprintf(X4AGE_PURPLE "  Total processes: %d\n" X4AGE_RESET, n);
  uputs("\n");

  return 0;
}
