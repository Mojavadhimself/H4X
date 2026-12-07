


#include "user.h"
#include "theme.h"

#define MAX_SHELL_LEVELS 8

static int shell_layers;
static int shell_level;
static int shell_pid;
static int shell_pids[MAX_SHELL_LEVELS];




static void prompt(void) {
  char cwd[MAX_PATH];

  uputs(X4AGE_PURPLE "+-- X4AGE OS ");
  uprintf(X4AGE_GRAY "(v%s)\n", X4AGE_VERSION);

  if (pwd(cwd, sizeof(cwd)) >= 0) {
    uprintf(X4AGE_PURPLE "|  " X4AGE_CYAN "user@x4age "
            X4AGE_GRAY "[PID: %d] "
            X4AGE_GREEN "%s\n",
            getpid(), cwd);
  } else {
    uprintf(X4AGE_PURPLE "|  " X4AGE_CYAN "user@x4age "
            X4AGE_GRAY "[PID: %d]\n",
            getpid());
  }

  uputs(X4AGE_PURPLE "+-- > " X4AGE_RESET);
}




static int read_line(char *buf, int cap) {
  int n = 0;
  while (n < cap - 1) {
    char c;
    int r = read(0, &c, 1);
    if (r <= 0) return -1;

    if (c == '\n' || c == '\r' || c == 4) {
      uputs("\n");
      break;
    }
    if (c == 127 || c == '\b') {
      if (n > 0) { n--; uputs("\b \b"); }
      continue;
    }
    buf[n++] = c;
    write(1, &c, 1);
  }
  buf[n] = 0;
  return n;
}

static int split(char *line, char **argv, int max) {
  int argc = 0;
  while (*line && argc < max) {
    while (*line == ' ' || *line == '\t') line++;
    if (!*line) break;
    argv[argc++] = line;
    while (*line && *line != ' ' && *line != '\t') line++;
    if (*line) *line++ = 0;
  }
  return argc;
}




static void help(void) {
  uputs("\n");

  uputs(X4AGE_PURPLE "  X4AGE COMMAND CENTER\n");
  uputs(X4AGE_GRAY "  -----------------------------------------------\n");

  uputs(X4AGE_CYAN "\n  FILESYSTEM\n");
  uputs(X4AGE_RESET);
  uputs("    ls [PATH]       List directory contents\n");
  uputs("    tree [PATH]     Display directory tree\n");
  uputs("    cat FILE        Display file contents\n");
  uputs("    mkdir PATH      Create a directory\n");
  uputs("    rm PATH         Remove an empty file/directory\n");
  uputs("    cd PATH         Change current directory\n");
  uputs("    pwd             Print current directory\n");

  uputs(X4AGE_CYAN "\n  SYSTEM INFORMATION\n");
  uputs(X4AGE_RESET);
  uputs("    neofetch        Display system information\n");
  uputs("    ps              Process monitor\n");
  uputs("    uptime          Show elapsed timer ticks\n");
  uputs("    version         Show OS version\n");

  uputs(X4AGE_CYAN "\n  SHELL\n");
  uputs(X4AGE_RESET);
  uputs("    clear           Clear terminal screen\n");
  uputs("    echo TEXT       Print text\n");
  uputs("    hello [NAME]    Run the C hello example\n");
  uputs("    welcome         Display welcome screen\n");
  uputs("    shell           Open a nested shell\n");
  uputs("    history         Show active shell levels\n");
  uputs("    fork-demo       Demonstrate fork and wait\n");
  uputs("    help            Display this help page\n");
  uputs("    exit            Leave the current shell\n");

  uputs(X4AGE_PURPLE "\n  EXAMPLES\n");
  uputs(X4AGE_RESET);
  uputs("    neofetch\n");
  uputs("    tree /\n");
  uputs("    ps\n");
  uputs("    cd ..\n");
  uputs("    ls /\n");

  uputs(X4AGE_GRAY "\n  -----------------------------------------------\n");
  uputs(X4AGE_PURPLE "  X4AGE OS " X4AGE_GRAY "| Explore. Learn. Build.\n");
  uputs(X4AGE_RESET "\n");
}




static void history(void) {
  uprintf("Active shell levels: %d\n", shell_layers);
  for (int i = 0; i < shell_layers; i++)
    uprintf("  level %d  shell pid %d\n", i + 1, shell_pids[i]);
}

static void fork_demo(void) {
  int child = fork();
  if (child < 0) {
    uputs("fork-demo: fork failed\n");
    return;
  }
  uprintf("fork-demo: parent pid %d created child pid %d\n", getpid(), child);
  int status = 0;
  if (kill(child) < 0 || wait(&status) < 0)
    uputs("fork-demo: child cleanup failed\n");
  else
    uputs("fork-demo: parent collected the child\n");
}

static void nested_shell(void) {
  if (shell_layers >= MAX_SHELL_LEVELS) {
    uprintf("shell: maximum nesting depth is %d\n", MAX_SHELL_LEVELS);
    return;
  }

  int child = fork();
  if (child < 0) {
    uputs("shell: fork failed\n");
    return;
  }

  int parent_level = shell_level;
  int parent_pid = getpid();
  if (enter_child(child) < 0) {
    uputs("shell: could not activate the child process\n");
    (void)kill(child);
    (void)wait((int *)0);
    return;
  }

  shell_layers++;
  shell_level++;
  shell_pid = getpid();
  shell_pids[shell_layers - 1] = child;
  uprintf("Entering shell level %d (pid %d). Type exit to return.\n",
          shell_level, shell_pid);
  sh_main();

  if (leave_child(parent_pid) < 0) {
    uputs("shell: could not restore the parent process\n");
    return;
  }
  shell_layers--;
  shell_level = parent_level;
  shell_pid = parent_pid;
  int status = 0;
  (void)kill(child);
  (void)wait(&status);
  uprintf("Returned to shell level %d.\n", shell_level);
}

void sh_main(void) {
  char line[256];
  char *argv[MAX_ARGS];
  if (shell_layers == 0) {
    shell_layers = 1;
    shell_level = 1;
    shell_pid = getpid();
    shell_pids[0] = shell_pid;
  }
  uputs("Type 'help' for commands.\n");
  for (;;) {
    prompt();
    int n = read_line(line, sizeof(line));
    if (n < 0) continue;
    int argc = split(line, argv, MAX_ARGS);
    if (argc == 0) continue;
    if (!ustrcmp(argv[0], "help")) help();
    else if (!ustrcmp(argv[0], "clear")) {
      uputs(X4AGE_CLEAR);
    } else if (!ustrcmp(argv[0], "version")) {
      uprintf("\n%s v%s\n", X4AGE_NAME, X4AGE_VERSION);
      uprintf("%s\n\n", X4AGE_TAGLINE);
    } else if (!ustrcmp(argv[0], "neofetch")) {
      cmd_neofetch();
    } else if (!ustrcmp(argv[0], "tree")) {
      cmd_tree(argc > 1 ? argv[1] : ".");
    } else if (!ustrcmp(argv[0], "welcome")) {
      cmd_welcome();
    }
    else if (!ustrcmp(argv[0], "exit")) return;
    else if (!ustrcmp(argv[0], "cd") || !ustrcmp(argv[0], "cd..")) {
      const char *target = !ustrcmp(argv[0], "cd..") ? ".." : (argc > 1 ? argv[1] : "/");
      if (chdir(target) < 0) uprintf("cd: no such directory: %s\n", target);
    } else if (!ustrcmp(argv[0], "pwd")) {
      char cwd[MAX_PATH]; if (pwd(cwd, sizeof(cwd)) >= 0) uprintf("%s\n", cwd);
    } else if (!ustrcmp(argv[0], "ls")) cmd_ls(argc > 1 ? argv[1] : ".");
    else if (!ustrcmp(argv[0], "mkdir")) {
      if (argc < 2) uputs("usage: mkdir PATH\n"); else cmd_mkdir(argv[1]);
    } else if (!ustrcmp(argv[0], "cat")) {
      if (argc < 2) uputs("usage: cat FILE\n"); else cmd_cat(argv[1]);
    } else if (!ustrcmp(argv[0], "echo")) cmd_echo(argv, argc);
    else if (!ustrcmp(argv[0], "hello")) cmd_hello(argv, argc);
    else if (!ustrcmp(argv[0], "welcome")) cmd_cat("/welcome");
    else if (!ustrcmp(argv[0], "shell")) nested_shell();
    else if (!ustrcmp(argv[0], "history")) history();
    else if (!ustrcmp(argv[0], "fork-demo")) fork_demo();
    else if (!ustrcmp(argv[0], "rm")) {
      if (argc < 2) uputs("usage: rm PATH\n"); else cmd_rm(argv[1]);
    } else if (!ustrcmp(argv[0], "ps")) cmd_ps();
    else if (!ustrcmp(argv[0], "sleep")) {
      if (argc < 2) {
        uputs("usage: sleep TICKS\n");
      } else {
        int ticks = atoi(argv[1]);
        if (ticks < 0) {
          uputs("sleep: TICKS must be non-negative\n");
        } else {
          uprintf("sleep: pid %d sleeping for %d tick%s...\n",
                  getpid(), ticks, ticks == 1 ? "" : "s");
          sleep(ticks);
          uprintf("sleep: awake (pid %d)\n", getpid());
        }
      }
    } else if (!ustrcmp(argv[0], "uptime")) {
      uprintf("%d ticks\n", uptime());
    } else uprintf("unknown command: %s\n", argv[0]);
  }
}
