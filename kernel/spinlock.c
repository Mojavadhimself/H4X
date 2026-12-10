


#include "types.h"
#include "spinlock.h"
#include "riscv.h"
#include "defs.h"

static uint32 xchg(volatile uint32 *addr, uint32 newval) {
  uint32 old;
  asm volatile("amoswap.w.aq %0, %2, (%1)" : "=r"(old) : "r"(addr), "r"(newval) : "memory");
  return old;
}

static int noff = 0;
static int intena = 0;

static int intr_get(void) {
    uint64 x;
    asm volatile("csrr %0, sstatus" : "=r"(x));
    return (x & SSTATUS_SIE) != 0;
}

static void push_off(void) {
    int old = intr_get();
    intr_off();

    if (noff == 0) {
        intena = old;
    }
    noff++;
}

static void pop_off(void) {
    if (intr_get()) {
        panic("pop_off - interrupt enabled");
    }
    if (noff < 1) {
        panic("pop_off - noff underflow");
    }
    noff--;
    if (noff == 0 && intena) {
        intr_on();
    }
}

void initlock(struct spinlock *lk, const char *name) {
  lk->locked = 0;
  lk->name = name;
  lk->owner = 0;
}

void acquire(struct spinlock *lk) {
  push_off();
  while (xchg(&lk->locked, 1) != 0) {}
  lk->owner = 1;
  asm volatile("fence rw, rw" ::: "memory");
}

void release(struct spinlock *lk) {
  asm volatile("fence rw, rw" ::: "memory");
  lk->owner = 0;
  xchg(&lk->locked, 0);
  pop_off();
}

int holding(struct spinlock *lk) {
  return lk->locked && lk->owner;
}
