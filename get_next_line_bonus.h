#ifndef GET_NEXT_LINE_BONUS_H
#define GET_NEXT_LINE_BONUS_H

#include <stdlib.h>
#include <unistd.h>

#ifndef BUFFER_SIZE
#define BUFFER_SIZE 1024
#endif

#if BUFFER_SIZE < 0
# undef BUFFER_SIZE
# define BUFFER_SIZE 0
#endif

typedef struct s_stash {
	char *buf;
	ssize_t pos;
	ssize_t end;
} t_stash;

typedef struct s_line {
	char *data;
	size_t len;
	size_t cap;
} t_line;

char *get_next_line(int fd);
size_t chunk_len(const char *src, size_t max);
int add_chunk(t_line *line, const char *src, size_t count);

#endif
