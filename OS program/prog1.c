
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>
#include <stdlib.h>

int main()
{
    int pid;

    pid = fork();   // Create a new process

    if (pid < 0)
    {
        printf("Fork failed\n");
    }
    else if (pid == 0)
    {
        printf("Child process created\n");
        printf("Child PID: %d\n", getpid());

        execlp("ls", "ls", NULL);  // Execute new program

        exit(0);  // Terminate child process
    }
    else
    {
        wait(NULL);  // Wait for child process
        printf("Child process terminated\n");
        printf("Parent process PID: %d\n", getpid());
    }

    return 0;
}
