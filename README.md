*This project has been created as part of the 42 curriculum by fatel-gh.*

## Description

**get_next_line** is a C function that reads a file descriptor and returns one line at a time each time it is called.

```c
char *get_next_line(int fd);
```

- It returns the line that was read, including the terminating `\n` (except for the last line if the file does not end with one).
- It returns `NULL` when there is nothing left to read or when an error occurs.
- It works on regular files, standard input and any other file descriptor.
- The size of the buffer passed to `read()` is set at compile time with `-D BUFFER_SIZE=n`. If it is not defined, the default value is 42.

The goal of the project is to learn how **static variables** keep state between function calls, and to practice dynamic memory management without leaks.

**Bonus:** `get_next_line_bonus` uses a single static variable and can read from several file descriptors at once (up to 1024) without mixing their reading state.

### Files

| Part | Files |
|---|---|
| Mandatory | `get_next_line.c`, `get_next_line_utils.c`, `get_next_line.h` |
| Bonus | `get_next_line_bonus.c`, `get_next_line_utils_bonus.c`, `get_next_line_bonus.h` |

## Instructions

Compile the mandatory part together with your own `main.c`:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line.c get_next_line_utils.c main.c
```

Compile the bonus part:

```bash
cc -Wall -Wextra -Werror -D BUFFER_SIZE=42 get_next_line_bonus.c get_next_line_utils_bonus.c main.c
```

The code also compiles without `-D BUFFER_SIZE`, in which case the default value of 42 is used.

Minimal usage example:

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
    int     fd = open("file.txt", O_RDONLY);
    char    *line;

    while ((line = get_next_line(fd)))
    {
        printf("%s", line);
        free(line);
    }
    close(fd);
    return (0);
}
```

## Algorithm

The function relies on a **static variable** (`content`) that stores everything that has been read from the file descriptor but not yet returned. The work is split into three steps, each handled by a helper function.

1. **Read loop (`read_file`)**: a buffer of `BUFFER_SIZE + 1` bytes is allocated. While no `\n` is found in `content` and `read()` still returns data, the buffer is read and appended to `content` with `ft_strjoin`. The loop stops as soon as a newline is found or the end of file is reached, so the function reads as little as possible and never loads the whole file in memory.
2. **Extract the line (`extract_line`)**: it counts the characters up to the first `\n` (included, if present) and copies them into a new string that is returned to the caller.
3. **Keep the rest (`get_rest`)**: everything after the first `\n` is copied into a new string, and the old `content` is freed. This remainder becomes the new static `content` for the next call. If there is nothing after the line, `content` is freed and set to `NULL`.

**Why this approach?**

- A static string is the simplest way to keep the leftover characters that were read past the end of a line, because `read()` returns blocks of `BUFFER_SIZE` bytes that rarely stop exactly at a `\n`.
- It works for any `BUFFER_SIZE` (1, 9999, 10000000...) because the buffer is allocated dynamically and the logic never depends on its size.
- Memory is freed on every error path (`malloc` or `read` failure) and when the end of file is reached, so there are no leaks.

**Bonus:** the static variable becomes an array of pointers, `static char *content[1024]`, indexed by the file descriptor. Each fd therefore has its own remainder, and calls can alternate between fds without losing the reading state of any of them. A guard (`fd < 0 || fd >= 1024`) prevents out-of-bounds access.

**Known limitation:** `ft_strchr` rescans `content` and `ft_strjoin` recopies it after every `read()`. For a very long line with a very small `BUFFER_SIZE` this is quadratic in the line length, which is acceptable for this project.

## Resources

**References**

- `man 2 read`, `man 3 malloc`, `man 3 free`
- Articles and tutorials about static variables in C
- Stack Overflow threads about `read()` behavior, buffering and memory management in C

**How AI was used**

- **Stack Overflow AI ASSIST** was used to look up and understand error messages and common pitfalls (for example segmentation faults and memory leaks).