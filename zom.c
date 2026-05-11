#include "types.h"
#include "stat.h"
#include "user.h"

int
main(void)
{
  int pid = fork();

  if(pid == 0){
    // child exits immediately
    exit();
  }
  else{
    sleep(500);
    // after delay, parent exits
    wait();
  }

  exit();
}
