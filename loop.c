#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
    int pid = getpid();

    printf(1, "Loop process started. PID = %d\n", pid);

    while(1)
    {
    volatile int i;

    for(i = 0; i < 1000000; i++);

    sleep(1);

    }

    exit();
}
