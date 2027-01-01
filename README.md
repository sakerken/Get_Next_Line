# get_next_line

A function that returns a file one line at a time, whatever the size of the read buffer:

```c
char *get_next_line(int fd);
```

Each call returns the next line of `fd`, including its final `\n` when there is one, and `NULL` at the end of the file or on error. The caller frees the line.

42 Paris project, validated at 125/100 with the bonus part.

## How it works

- The file is read `BUFFER_SIZE` bytes at a time. What was read after the end of the current line is kept in a static variable for the next call.
- `BUFFER_SIZE` is set at compile time and defaults to 10. The function works the same with a buffer of 1 byte or of several megabytes.
- The bonus version keeps one remainder per file descriptor, so several files can be read in turn without losing their position.

## Use it

```c
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include "get_next_line.h"

int main(void)
{
    int   fd = open("file.txt", O_RDONLY);
    char *line;

    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line);
    }
    return (0);
}
```

```bash
cc -D BUFFER_SIZE=42 main.c get_next_line.c get_next_line_utils.c -o demo
./demo
```

For several file descriptors at once, compile `get_next_line_bonus.c` and `get_next_line_utils_bonus.c` instead, and include `get_next_line_bonus.h`.
