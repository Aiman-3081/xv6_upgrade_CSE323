#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
    int pid = getpid();
    int i;
    int result = 0;

    printf(1, "Finite process waiting. PID = %d\n", pid);
    printf(1, "Change my priority to start execution.\n");

    // Wait until priority changes from default value 5
    while(getpriority(pid) == 5)
    {
        sleep(10);
    }

    printf(1, "Priority changed. Starting computation...\n");

    for(i = 1; i <= 1000; i++)
    {
        result = result + i;

        if(i % 200 == 0)
        {
            printf(1,
                   "PID %d -> i = %d, result = %d\n",
                   pid,
                   i,
                   result);

            sleep(5);
        }
    }

    printf(1,
           "PID %d finished. Final Result = %d\n",
           pid,
           result);

    exit();
}
