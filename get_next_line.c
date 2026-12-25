#include "get_next_line.h"

static char *new_stash(void) {
	char *stash;

	stash = malloc((size_t)BUFFER_SIZE + 1);
	if (stash)
		*stash = '\0';
	return (stash);
}

static int refill(int fd, char *stash) {
	ssize_t got;

	if (*stash)
		return (1);
	got = read(fd, stash, BUFFER_SIZE);
	if (got < 0)
		return (-1);
	stash[got] = '\0';
	return (got > 0);
}

static char *drop_stash(char **stash, char *line) {
	free(*stash);
	*stash = NULL;
	return (line);
}

char *get_next_line(int fd) {
	static char *stash;
	char *line;
	int state;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!stash)
		stash = new_stash();
	if (!stash)
		return (NULL);
	line = NULL;
	state = refill(fd, stash);
	while (state > 0) {
		line = take_chunk(line, stash);
		if (!line)
			return (drop_stash(&stash, NULL));
		if (line[text_len(line) - 1] == '\n')
			return (line);
		state = refill(fd, stash);
	}
	if (state < 0) {
		free(line);
		line = NULL;
	}
	return (drop_stash(&stash, line));
}
