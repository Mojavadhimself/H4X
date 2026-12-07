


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
    uputs(H4X_RED "  [ERROR] ps syscall failed" H4X_RESET "\n");
    return -1;
  }

  uputs("\n");
  uputs(H4X_PURPLE "  X4AGE PROCESS MONITOR\n");
  uputs(H4X_GRAY "  --------------------------------------------------\n");
  uputs(H4X_RESET);

  uputs(H4X_CYAN "  PID    PPID   STATE       NAME\n");
  uputs(H4X_GRAY "  --------------------------------------------------\n");
  uputs(H4X_RESET);

  for (int i = 0; i < n; i++) {
    const char *color = H4X_RESET;

    switch (rows[i].state) {
      case P_RUNNING:
        color = H4X_GREEN;
        break;
      case P_SLEEPING:
        color = H4X_YELLOW;
        break;
      case P_ZOMBIE:
        color = H4X_PURPLE;
        break;
      case P_UNUSED:
        color = H4X_GRAY;
        break;
      default:
        color = H4X_CYAN;
        break;
    }

    uprintf("  %-6d %-6d ", rows[i].pid, rows[i].parent_pid);
    uprintf("%s%-11s" H4X_RESET " ", color, state_name(rows[i].state));
    uprintf("%s\n", rows[i].name);
  }

  uputs(H4X_GRAY "  --------------------------------------------------\n");
  uprintf(H4X_PURPLE "  Total processes: %d\n" H4X_RESET "\n", n);

  return 0;
}


