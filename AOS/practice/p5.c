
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
    struct stat st;
    int fd;
    char filename[100], content[500], buffer[100];
    int n;

    dir = opendir(".");

    if(dir == NULL)
    {
        printf("Cannot open directory\n");
        return 1;
    }

    printf("Files in current directory:\n");

    while((entry = readdir(dir)) != NULL)
    {
        if(stat(entry->d_name, &st) == -1)
            continue;

        printf("%s  %ld bytes\n",
               entry->d_name, (long)st.st_size);
    }

    closedir(dir);

    printf("\nEnter file name: ");
    scanf(" %99[^\n]", filename);

    getchar();

    printf("Enter file content: ");
    fgets(content, sizeof(content), stdin);

    fd = open(filename, O_CREAT | O_WRONLY | O_TRUNC, 0644);

    if(fd < 0)
    {
        perror("Error creating file");
        return 1;
    }

    if(write(fd, content, strlen(content)) < 0)
    {
        perror("Error writing file");
        close(fd);
        return 1;
    }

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
