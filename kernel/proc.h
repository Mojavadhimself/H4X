


#ifndef H4X_PROC_H
#define H4X_PROC_H

#include "types.h"
#include "param.h"
#include "spinlock.h"
#include "trap.h"

enum procstate { P_UNUSED, P_USED, P_SLEEPING, P_RUNNABLE, P_RUNNING, P_ZOMBIE };

struct context{
  uint64 ra;
  uint64 sp;
  uint64 s0;
  uint64 s1;
  uint64 s2;
  uint64 s3;
  uint64 s4;
  uint64 s5;
  uint64 s6;
  uint64 s7;
  uint64 s8;
  uint64 s9;
  uint64 s10;
  uint64 s11;
};

void swtch(struct context *old, struct context *new);

struct proc {
  struct spinlock lock;
  int pid;
  int parent_pid;
  enum procstate state;
  int killed;
  int exit_status;
  char name[MAX_NAME];
  char cwd[MAX_PATH];
  struct trapframe *tf;
  struct context context;
  uint8 *kstack;
};

struct uproc {
  int pid;
  int state;
  int parent_pid;
  int exit_status;
  char name[MAX_NAME];
};

struct worker{
  int id;
  enum procstate state;
  uint8 *kstack;
  struct context context;
  void (*entry)(void);
};

void procinit(void);
struct proc *myproc(void);
int allocproc(const char *name);
int forkproc(void);






int enter_childproc(int child_pid);
int leave_childproc(int parent_pid);
int execproc(const char *name);
void exitproc(int status);
int waitproc(int *status);
int waitpidproc(int id, int *status);
int killproc(int pid);
int proc_snapshot(struct uproc *dst, int max);
void scheduler(void);
const char *procstatename(int state);

#endif
