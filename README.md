*This project has been created as part of the 42 curriculum by mitrakot.*

# get_next_line

## Description

`get_next_line` is a C function that reads a single line from a file descriptor each time it is called. Repeated calls allow reading a file line by line until EOF is reached.

The function returns the line read (including the `\n` character if present), or `NULL` when there is nothing left to read or if an error occurs. It works both with regular files and standard input (`stdin`).

This project introduces one of the most important concepts in C: **static variables**, which allow a function to retain state between calls.

## Algorithm

The implementation is split into four functions:

**`ft_strjoin_free(char *stash, char *buf)`**
A helper that joins two strings, frees the first one, and returns the result. This avoids memory leaks when reassigning the stash at each read iteration.

**`read_and_stash(int fd, char *stash)`**
Reads from the file descriptor `BUFFER_SIZE` bytes at a time and accumulates the content into `stash` using `ft_strjoin_free`. The loop stops as soon as a `\n` is found in the stash or EOF is reached. This ensures we read as little as possible at each call.

**`extract_line(char *stash)`**
Extracts the first line from the stash (up to and including `\n` if present) using `ft_substr`, and returns it.

**`update_stash(char *stash)`**
After extracting the line, updates the stash to contain only what comes after the `\n`. Frees the old stash and returns the remainder, or `NULL` if nothing is left.

**`get_next_line(int fd)`**
The main function. Uses a `static char *stash` to persist the buffer between calls. Calls the three helpers in order: read, extract, update.

The key design choice is to **never read more than necessary**: as soon as a `\n` is found in the stash, reading stops and the line is returned immediately. The remainder is kept in the static variable for the next call.

## Files

| File | Content |
|---|---|
| `get_next_line.h` | Prototypes and `BUFFER_SIZE` define |
| `get_next_line.c` | `get_next_line`, `read_and_stash`, `extract_line`, `update_stash`, `ft_strjoin_free` |
| `get_next_line_utils.c` | `ft_strlen`, `ft_strchr`, `ft_strjoin`, `ft_substr`, `ft_strdup` |

> The bonus part (multiple file descriptors with one static variable) has not been implemented.

## Instructions

### Compilation

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c -o gnl
```

You can change the `BUFFER_SIZE` value to any positive integer:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=1    get_next_line.c get_next_line_utils.c main.c -o gnl
cc -Wall -Wextra -Werror -D BUFFER_SIZE=9999 get_next_line.c get_next_line_utils.c main.c -o gnl
```

### Usage example

```c
#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>

int main(void)
{
    int     fd;
    char    *line;

    fd = open("test.txt", O_RDONLY);
    while ((line = get_next_line(fd)) != NULL)
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

### Create a test file

```bash
echo -e "hello\nworld\nfoo\nbar" > test.txt
./gnl
```

### Run without `-D BUFFER_SIZE`

The header defines a default value if the flag is not passed:

```c
# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif
```

```bash
cc -Wall -Wextra -Werror get_next_line.c get_next_line_utils.c main.c -o gnl
```

## Resources

- [`read` man page](https://man7.org/linux/man-pages/man2/read.2.html)
- [`malloc` and `free` man page](https://man7.org/linux/man-pages/man3/malloc.3.html)
- [Static variables in C — GeeksForGeeks](https://www.geeksforgeeks.org/static-variables-in-c/)
- [File descriptors explained](https://www.bottomupcs.com/file_descriptors.xhtml)

### AI usage

AI (Claude) was used in this project as a **learning and review tool**, not to generate the code directly. Specifically:

- To ask questions about memory management (`malloc`, `free`, static variables, pointer reassignment)
- To understand why certain patterns like `tmp = old; ptr = new; free(tmp)` are necessary
- To review the code after writing it and identify potential memory leaks
- To get explanations on compiler errors encountered during compilation

The code itself was written manually, and AI was consulted to verify understanding and fix specific issues.
