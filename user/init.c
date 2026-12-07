
#include "user.h"

uint8 user_stack[8192] __attribute__((aligned(16)));
uint8 user_stack_top[1] __attribute__((aligned(16)));

void user_main(void) {
  cmd_welcome();

  uputs("Starting interactive shell...\n");
  sh_main();

  exit(0);

  for (;;)
    asm volatile("wfi");
}
