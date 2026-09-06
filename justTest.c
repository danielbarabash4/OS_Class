#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/wait.h>

int main()
{
    int pid = fork();
    if(pid != getpid()){
        printf("in\n");
    }
}
// main