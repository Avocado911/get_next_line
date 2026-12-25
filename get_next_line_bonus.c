#include "get_next_line_bonus.h"

static int prepare(t_stash *stash) {
	if (stash->buf)
		return (1);
	stash->buf = malloc(BUFFER_SIZE);
	stash->pos = 0;
	stash->end = 0;
	return (stash->buf != NULL);
}

static int refill(int fd, t_stash *stash) {
	ssize_t got;

	if (stash->pos < stash->end)
		return (1);
	got = read(fd, stash->buf, BUFFER_SIZE);
	if (got < 0)
		return (-1);
	stash->pos = 0;
	stash->end = got;
	return (got > 0);
}

static char *finish(t_stash *stash, char *line, int state) {
	free(stash->buf);
	stash->buf = NULL;
	if (state >= 0)
		return (line);
	free(line);
	return (NULL);
}

char *get_next_line(int fd) {
	static t_stash stash[1024];
	t_line line;
	size_t count;
	int state;

	if (fd < 0 || fd >= 1024 || BUFFER_SIZE <= 0 || !prepare(&stash[fd]))
		return (NULL);
	line = (t_line){0};
	state = refill(fd, &stash[fd]);
	while (state > 0) {
		count = chunk_len(stash[fd].buf + stash[fd].pos,
				stash[fd].end - stash[fd].pos);
		if (!add_chunk(&line, stash[fd].buf + stash[fd].pos, count))
			return (finish(&stash[fd], line.data, -1));
		stash[fd].pos += count;
		if (line.data[line.len - 1] == '\n')
			return (line.data);
		state = refill(fd, &stash[fd]);
	}
	return (finish(&stash[fd], line.data, state));
}
