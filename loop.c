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

    }

    exit();
}
