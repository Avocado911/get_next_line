#include "get_next_line_bonus.h"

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
	static char *stash[1024];
	char *line;
	int state;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0)
		return (NULL);
	if (!stash[fd])
		stash[fd] = new_stash();
	if (!stash[fd])
		return (NULL);
	line = NULL;
	state = refill(fd, stash[fd]);
	while (state > 0) {
		line = take_chunk(line, stash[fd]);
		if (!line)
			return (drop_stash(&stash[fd], NULL));
		if (line[text_len(line) - 1] == '\n')
			return (line);
		state = refill(fd, stash[fd]);
	}
	if (state < 0) {
		free(line);
		line = NULL;
	}
	return (drop_stash(&stash[fd], line));
}
