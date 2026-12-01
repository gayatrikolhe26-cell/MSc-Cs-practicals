
#include <stdio.h>
#include <stdlib.h>

int main()
{
    int *p;
    int i;

    p = (int *)malloc(5 * sizeof(int));

    if(p == NULL)
    {
        printf("Memory allocation failed\n");
        return 1;
    }

    printf("Memory allocated successfully\n");

    for(i = 0; i < 5; i++)
        p[i] = i + 1;

    printf("Elements are:\n");

    for(i = 0; i < 5; i++)
        printf("%d ", p[i]);

    p = (int *)realloc(p, 7 * sizeof(int));

    if(p == NULL)
    {
        printf("\nMemory reallocation failed\n");
        return 1;
    }

    printf("\nMemory reallocated successfully\n");

    for(i = 5; i < 7; i++)
        p[i] = i + 1;

    printf("Elements after reallocation:\n");

    for(i = 0; i < 7; i++)
        printf("%d ", p[i]);

    free(p);
    p = NULL;

    printf("\nMemory deallocated successfully\n");

    return 0;
}
