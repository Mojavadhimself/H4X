


#include "user.h"
#include "theme.h"

static const char *state_name(int s) {
  switch (s) {
    case P_UNUSED: return "UNUSED";
    case P_USED: return "USED";
    case P_SLEEPING: return "SLEEPING";
    case P_RUNNABLE: return "RUNNABLE";
    case P_RUNNING: return "RUNNING";
    case P_ZOMBIE: return "ZOMBIE";
  }
  return "?";
}



int cmd_ps(void) {
  struct uproc rows[NPROC];
  int n = ps(rows, NPROC);

  if (n < 0) {
    uputs(X4AGE_RED "  [ERROR] ps syscall failed" X4AGE_RESET "\n");
    return -1;
  }

  uputs("\n");
  uputs(X4AGE_PURPLE "  X4AGE PROCESS MONITOR\n");
  uputs(X4AGE_GRAY "  --------------------------------------------------\n");
  uputs(X4AGE_RESET);

  uputs(X4AGE_CYAN "  PID    PPID   STATE       NAME\n");
  uputs(X4AGE_GRAY "  --------------------------------------------------\n");
  uputs(X4AGE_RESET);

  for (int i = 0; i < n; i++) {
    const char *color = X4AGE_RESET;

    switch (rows[i].state) {
      case P_RUNNING:
        color = X4AGE_GREEN;
        break;
      case P_SLEEPING:
        color = X4AGE_YELLOW;
        break;
      case P_ZOMBIE:
        color = X4AGE_PURPLE;
        break;
      case P_UNUSED:
        color = X4AGE_GRAY;
        break;
      default:
        color = X4AGE_CYAN;
        break;
    }

    uprintf("  %-6d %-6d ", rows[i].pid, rows[i].parent_pid);
    uprintf("%s%-11s" X4AGE_RESET " ", color, state_name(rows[i].state));
    uprintf("%s\n", rows[i].name);
  }

  uputs(X4AGE_GRAY "  --------------------------------------------------\n");
  uprintf(X4AGE_PURPLE "  Total processes: %d\n" X4AGE_RESET "\n", n);

  return 0;
}


