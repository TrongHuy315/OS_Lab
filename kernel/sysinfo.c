#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "param.h"
#include "fs.h"
#include "spinlock.h"
#include "sleeplock.h"
#include "file.h"
#include "stat.h"
#include "proc.h"
#include "sysinfo.h"

uint64
sys_sysinfo(void) {
  uint64 addr;
  struct sysinfo si;
  struct proc *p = myproc();

  argaddr(0, &addr);
  si.freemem = freemem();
  si.nproc = proc_count();

  if(copyout(p->pagetable, addr, (char*)&si, sizeof(si)) < 0)
    return -1;

  return 0;
}