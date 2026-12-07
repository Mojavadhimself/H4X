
#include "types.h"
#include "defs.h"
#include "proc.h"

#define RESET   "\033[0m"
#define PURPLE  "\033[38;5;141m"
#define CYAN    "\033[38;5;81m"
#define GREEN   "\033[38;5;82m"
#define GRAY    "\033[38;5;245m"
#define WHITE   "\033[97m"

static void boot_ok(const char *name) {
  kprintf(PURPLE "  [ " GREEN "OK" PURPLE " ] " RESET "%s\n", name);
}

void kernel_main(void) {
  consoleinit();

  kprintf("\033[2J\033[H");


  
  // X4AGE Logo
  kprintf("\n");

  kprintf(PURPLE "  **   **   ****    *****   ******  *******\n");
  kprintf(PURPLE "   ** **   **  **  **   **  **      **\n");
  kprintf(PURPLE "    ***    ******  *******  ** ***  *****\n");
  kprintf(CYAN   "   ** **       **  **   **  **  **  **\n");
  kprintf(CYAN   "  **   **      **  **   **  ******  *******\n");

  kprintf(RESET "\n");


  kprintf(CYAN "           X 4 A G E   O S\n");
  kprintf(GRAY "  X FOR AMIRKABIR GENERATIONAL EDUCATION  \n");
  kprintf(GRAY "      Version 0.1.0 - RISC-V 64-bit\n");
  kprintf("\n");

  kprintf(PURPLE "  Initializing system...\n");
  kprintf(GRAY "  --------------------------------\n" RESET);

  kinit();
  boot_ok("Physical memory allocator");

  kvminit();
  boot_ok("Virtual memory");

  procinit();
  boot_ok("Process manager");

  fsinit();
  boot_ok("File system");

  bioinit();
  boot_ok("Buffer cache");

  loginit();
  boot_ok("Transaction log");

  virtio_disk_init();
  boot_ok("VirtIO disk");

  timerinit();
  boot_ok("Timer subsystem");

  trapinit();
  boot_ok("Trap handler");

  kprintf(GRAY "  --------------------------------\n" RESET);
  kprintf(GREEN "  SYSTEM INITIALIZED SUCCESSFULLY\n" RESET);
  kprintf("\n");

  kprintf(WHITE "  Init PID:  " RESET "%d\n", 1);
  kprintf(WHITE "  Shell PID: " RESET "%d\n", myproc()->pid);

  kprintf("\n");
  kprintf(CYAN "  Entering X4AGE user space...\n" RESET);
  kprintf("\n");

  enter_user(myproc()->tf);
  panic("enter_user returned");
}
