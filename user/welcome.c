
#include "user.h"
#include "theme.h"

void cmd_welcome(void) {
  uputs("\n");

  uputs(X4AGE_PURPLE "  +------------------------------------------+\n");
  uputs("  |                                          |\n");
  uputs("  |              WELCOME TO X4AGE            |\n");
  uputs("  |                                          |\n");
  uputs("  +------------------------------------------+\n" X4AGE_RESET);

  uprintf(X4AGE_WHITE "  System:  " X4AGE_RESET "%s\n", X4AGE_NAME);
  uprintf(X4AGE_WHITE "  Version: " X4AGE_RESET "%s\n", X4AGE_VERSION);
  uprintf(X4AGE_WHITE "  Arch:    " X4AGE_RESET "%s\n", X4AGE_ARCH);
  uprintf(X4AGE_WHITE "  PID:     " X4AGE_RESET "%d\n", getpid());
  uprintf(X4AGE_WHITE "  PPID:    " X4AGE_RESET "%d\n", getppid());

  uputs("\n");
  uputs(X4AGE_GRAY "  Type 'help' to explore available commands.\n\n");
  uputs(X4AGE_RESET);
}
