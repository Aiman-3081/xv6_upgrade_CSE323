#include "types.h"
#include "stat.h"
#include "user.h"

struct pinfo {
  int pid;
  char name[16];
  int state;
  int priority;
};

char* states[] = {
  "UNUSED  ", "USED    ", "SLEEPING", "RUNNABLE", "RUNNING ", "ZOMBIE  "
};

int
main(void)
{
  struct pinfo p[64];

  int n = getprocs(p, 64);

  printf(1, "PID\tNAME\tSTATE\t\tPRIORITY\n");

  for(int i = 0; i < n; i++){
    printf(1, "%d\t%s\t%s\t%d\n",
       p[i].pid,
       p[i].name,
       states[p[i].state],
       p[i].priority);
  }

  exit();
}
