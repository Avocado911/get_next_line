# get_next_line

A C function that returns one line at a time from a file descriptor.

```c
char *get_next_line(int fd);
```

Each call returns the next line, including its `\n` unless the file ends without one. It returns `NULL` when there is nothing left to read or on error. The caller must `free` every line.

Only `read`, `malloc` and `free` are used.

## Files

| File | Contents |
|---|---|
| `get_next_line.c` | reading loop |
| `get_next_line_utils.c` | line building helpers |
| `get_next_line.h` | prototypes and default `BUFFER_SIZE` |
| `*_bonus.*` | version that handles several file descriptors at once (`fd` below 1024) |

## Usage

```c
#include <fcntl.h>
#include <stdio.h>
#include "get_next_line.h"

int main(void)
{
	int fd;
	char *line;

	fd = open("file.txt", O_RDONLY);
	line = get_next_line(fd);
	while (line)
	{
		printf("%s", line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
```

```sh
cc -Wall -Wextra -Werror -D BUFFER_SIZE=32 main.c get_next_line.c get_next_line_utils.c
```

For the multiple descriptor version, include `get_next_line_bonus.h` and compile the `_bonus` files instead.

`BUFFER_SIZE` is the number of bytes requested on each `read`. It is optional and defaults to 1024.

## How it works

A static buffer keeps the bytes that have been read but not returned yet. When it is empty it is refilled with `read`; its contents are moved into the line up to the first `\n`, and the rest stays for the next call. The buffer is freed at end of file or on error.
