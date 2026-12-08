
#include "user.h"
#include "theme.h"

int cmd_neofetch(void) {
  struct uproc rows[NPROC];
  int count = ps(rows, NPROC);
  int ticks = uptime();

  uputs("\n");

  uputs(X4AGE_PURPLE "  *   *  *   *   ***   *****  *****  \n");
  uputs(X4AGE_PURPLE "  *   *  *   *  *   *  *      *      \n");
  uputs(X4AGE_PURPLE "   * *   *   *  *   *  *      *      \n");
  uputs(X4AGE_PURPLE "    *    *****  *****  *      ****   \n");
  uputs(X4AGE_CYAN   "   * *       *  *   *  * ***  *      \n");
  uputs(X4AGE_CYAN   "  *   *      *  *   *  *   *  *      \n");
  uputs(X4AGE_CYAN   "  *   *      *  *   *  *****  *****  \n");

  uputs("\n");
  uputs(X4AGE_PURPLE "  X4AGE " X4AGE_GRAY "| " X4AGE_CYAN "SYSTEM INFORMATION\n");
  uputs(X4AGE_GRAY "  ----------------------------------------\n");

  uprintf(X4AGE_CYAN "  OS       " X4AGE_RESET "%s\n", X4AGE_NAME);
  uprintf(X4AGE_CYAN "  VERSION  " X4AGE_RESET "%s\n", X4AGE_VERSION);
  uprintf(X4AGE_CYAN "  ARCH     " X4AGE_RESET "%s\n", X4AGE_ARCH);
  uprintf(X4AGE_CYAN "  KERNEL   " X4AGE_RESET "X4AGE Kernel\n");
  uprintf(X4AGE_CYAN "  SHELL    " X4AGE_RESET "X4AGE Shell\n");
  uprintf(X4AGE_CYAN "  USER     " X4AGE_RESET "user\n");
  uprintf(X4AGE_CYAN "  PID      " X4AGE_RESET "%d\n", getpid());
  uprintf(X4AGE_CYAN "  PPID     " X4AGE_RESET "%d\n", getppid());

  if (count >= 0)
    uprintf(X4AGE_CYAN "  PROCESSES" X4AGE_RESET " %d\n", count);
  else
    uputs(X4AGE_CYAN "  PROCESSES" X4AGE_RESET " unavailable\n");

  uprintf(X4AGE_CYAN "  UPTIME   " X4AGE_RESET "%d ticks\n", ticks);

  uputs(X4AGE_GRAY "  ----------------------------------------\n");
  uputs(X4AGE_GREEN "  SYSTEM ONLINE\n" X4AGE_RESET);
  uputs("\n");

  return 0;
}
