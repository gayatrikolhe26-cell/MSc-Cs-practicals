
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/wait.h>

int main()
{
    pid_t child;
    char ch;
    int status;

    child = fork();

    if(child < 0)
    {
        printf("Fork failed\n");
        return 1;
    }

    if(child == 0)
    {
        printf("Child: Running\n");

        while(1)
        {
            printf("Child: Working...\n");
            sleep(1);
        }
    }
    else
    {
        while(1)
        {
            printf("\nEnter s to suspend, r to resume, q to quit: ");
            scanf(" %c", &ch);

            if(ch == 's')
            {
                kill(child, SIGSTOP);
                printf("Parent: Child suspended\n");
            }
            else if(ch == 'r')
            {
                kill(child, SIGCONT);
                printf("Parent: Child resumed\n");
            }
            else if(ch == 'q')
            {
                kill(child, SIGTERM);
                wait(&status);
                printf("Parent: Child terminated\n");
                break;
            }
            else
            {
                printf("Invalid input! Try again.\n");
            }
        }
    }

    return 0;
}
