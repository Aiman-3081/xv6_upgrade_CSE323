#include "types.h"
#include "stat.h"
#include "user.h"

int
main(int argc, char *argv[])
{
    if(argc < 7)
    {
        printf(1, "Usage: setpriority pid1 pr1 pid2 pr2 pid3 pr3\n");
        exit();
    }

    int pid1 = atoi(argv[1]);
    int pr1  = atoi(argv[2]);

    int pid2 = atoi(argv[3]);
    int pr2  = atoi(argv[4]);

    int pid3 = atoi(argv[5]);
    int pr3  = atoi(argv[6]);

    if(setpriority(pid1, pr1, pid2, pr2, pid3, pr3) < 0)
    {
        printf(1, "setpriority failed\n");
    }

    printf(1, "Priorities updated\n");

    exit();
}
