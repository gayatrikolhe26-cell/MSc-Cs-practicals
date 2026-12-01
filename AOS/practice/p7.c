
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>

int main()
{
    DIR *dir;
    struct dirent *entry;
    int fd, n;
    char filename[100], content[500], buffer[100];

    dir = opendir(".");

    if(dir == NULL)
    {
        printf("Cannot open directory\n");
        return 1;
    }

    printf("Files in current directory:\n");

    while((entry = readdir(dir)) != NULL)
    {
        printf("%s\n", entry->d_name);
    }

    closedir(dir);

    printf("\nEnter file name: ");
    scanf("%99s", filename);

    getchar();

    printf("Enter file content: ");
    fgets(content, sizeof(content), stdin);

    fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);

    if(fd < 0)
    {
        perror("Error creating file");
        return 1;
    }

    write(fd, content, strlen(content));

    close(fd);

    printf("\nFile created successfully\n");

    fd = open(filename, O_RDONLY);

    if(fd < 0)
    {
        perror("Error opening file");
        return 1;
    }

    printf("\nFile content:\n");

    while((n = read(fd, buffer, sizeof(buffer))) > 0)
    {
        write(STDOUT_FILENO, buffer, n);
    }

    if(n < 0)
        perror("Error reading file");

    close(fd);

    printf("\nFile closed successfully\n");

    return 0;
}
