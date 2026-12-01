
#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <dirent.h>
#include <sys/stat.h>

void type(struct stat *st)
{
    if(S_ISREG(st->st_mode))
        printf("Regular File");
    else if(S_ISDIR(st->st_mode))
        printf("Directory");
    else
        printf("Other");
}

int main()
{
    DIR *dir;
    struct dirent *entry;
    struct stat st;
    int count = 0;
    int fd;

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

        printf("%-20s %8ld bytes  ",
               entry->d_name, (long)st.st_size);

        type(&st);
        printf("\n");

        if(S_ISREG(st.st_mode))
            count++;
    }

    printf("\nTotal files: %d\n", count);

    closedir(dir);

    fd = open("holefile.txt",
              O_CREAT | O_WRONLY | O_TRUNC, 0644);

    if(fd < 0)
    {
        perror("Error creating file");
        return 1;
    }

    write(fd, "Hello", 5);

    lseek(fd, 100, SEEK_CUR);

    write(fd, "World", 5);

    close(fd);

    printf("\nFile created successfully with a hole.\n");

    return 0;
}
