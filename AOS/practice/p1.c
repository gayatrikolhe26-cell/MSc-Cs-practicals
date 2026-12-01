
#include <stdio.h>
#include <string.h>

#define SIZE 5

int main()
{
    char buffer[SIZE][100];
    int i;

    printf("Enter data in buffer blocks:\n");

    for(i = 0; i < SIZE; i++)
    {
        printf("Enter data for buffer %d: ", i + 1);
        scanf(" %99[^\n]", buffer[i]);
    }

    printf("\nBuffer blocks:\n");

    for(i = 0; i < SIZE; i++)
    {
        printf("Buffer %d: %s\n", i + 1, buffer[i]);
    }

    for(i = 0; i < SIZE; i++)
    {
        buffer[i][0] = '\0';
    }

    printf("\nBuffer blocks after clearing:\n");

    for(i = 0; i < SIZE; i++)
    {
        printf("Buffer %d: %s\n", i + 1, buffer[i]);
    }

    return 0;
}
