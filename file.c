#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main()
{
    pid_t pid;

    printf("Parent process started\n");
    printf("Parent Process ID: %d\n", getpid());

    // Create a child process
    pid = fork();

    if (pid < 0)
    {
        printf("Fork failed\n");
        exit(1);
    }

    else if (pid == 0)
    {
        // Child process
        printf("\nChild process created\n");
        printf("Child Process ID: %d\n", getpid());

        // Execute a new program
        printf("Executing ls command using exec()\n");
        execlp("ls", "ls", NULL);

        // Executes only if exec fails
        perror("exec failed");
        exit(1);
    }

    else
    {
        // Parent process waits for child
        wait(NULL);

        printf("\nChild process terminated\n");
        printf("Parent process completed\n");
    }

    return 0;
}