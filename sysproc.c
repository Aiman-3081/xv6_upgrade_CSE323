#include "types.h"
#include "x86.h"
#include "defs.h"
#include "date.h"
#include "param.h"
#include "memlayout.h"
#include "mmu.h"
#include "proc.h"

extern int getprocs(struct pinfo*, int);

int
sys_fork(void)
{
  return fork();
}

int
sys_exit(void)
{
  exit();
  return 0;  // not reached
}

int
sys_wait(void)
{
  return wait();
}

int
sys_kill(void)
{
  int pid;

  if(argint(0, &pid) < 0)
    return -1;
  return kill(pid);
}

int
sys_getpid(void)
{
  return myproc()->pid;
}

int
sys_sbrk(void)
{
  int addr;
  int n;

  if(argint(0, &n) < 0)
    return -1;
  addr = myproc()->sz;
  if(growproc(n) < 0)
    return -1;
  return addr;
}

int
sys_sleep(void)
{
  int n;
  uint ticks0;

  if(argint(0, &n) < 0)
    return -1;
  acquire(&tickslock);
  ticks0 = ticks;
  while(ticks - ticks0 < n){
    if(myproc()->killed){
      release(&tickslock);
      return -1;
    }
    sleep(&ticks, &tickslock);
  }
  release(&tickslock);
  return 0;
}

// return how many clock tick interrupts have occurred
// since start.
int
sys_uptime(void)
{
  uint xticks;

  acquire(&tickslock);
  xticks = ticks;
  release(&tickslock);
  return xticks;
}
int
sys_getprocs(void)
{
  struct pinfo *up;
  int max;

  if(argint(1, &max) < 0)
    return -1;

  if(argptr(0, (void*)&up, sizeof(*up) * max) < 0)
    return -1;

  return getprocs(up, max);
}
int
sys_setpriority(void)
{
    int pid1, pr1, pid2, pr2, pid3, pr3;

    if(argint(0, &pid1) < 0) return -1;
    if(argint(1, &pr1) < 0) return -1;
    if(argint(2, &pid2) < 0) return -1;
    if(argint(3, &pr2) < 0) return -1;
    if(argint(4, &pid3) < 0) return -1;
    if(argint(5, &pr3) < 0) return -1;

    setpriority(pid1, pr1);
    setpriority(pid2, pr2);
    setpriority(pid3, pr3);

    return 0;
}
int
sys_getpriority(void)
{
    int pid;

    if(argint(0, &pid) < 0)
        return -1;

    return getpriority(pid);
}
