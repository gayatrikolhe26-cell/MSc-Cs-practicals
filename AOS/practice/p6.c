
#include <stdio.h>
#include <stdlib.h>

int *p;

void fun1()
{
    if(p != NULL)
    {
        free(p);
        p = NULL;
        printf("Memory freed successfully\n");
    }
}

void fun2()
{
    printf("Second exit function executed\n");
}

void fun3()
{
    printf("Third exit function executed\n");
}

int main()
{
    p = (int *)malloc(5 * sizeof(int));

    if(p == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Memory allocated successfully\n");

    atexit(fun1);
    atexit(fun2);
    atexit(fun3);

    printf("Main function completed\n");

    return 0;
}
