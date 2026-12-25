#include "get_next_line_bonus.h"

size_t text_len(const char *text) {
	size_t len;

	len = 0;
	while (text && text[len])
		len++;
	return (len);
}

static size_t chunk_len(const char *text) {
	size_t len;

	len = 0;
	while (text[len] && text[len] != '\n')
		len++;
	if (text[len] == '\n')
		len++;
	return (len);
}

static void copy_bytes(char *dst, const char *src, size_t count) {
	size_t i;

	i = 0;
	while (i < count) {
		dst[i] = src[i];
		i++;
	}
}

char *take_chunk(char *line, char *stash) {
	char *grown;
	size_t old;
	size_t add;

	old = text_len(line);
	add = chunk_len(stash);
	grown = malloc(old + add + 1);
	if (grown) {
		copy_bytes(grown, line, old);
		copy_bytes(grown + old, stash, add);
		grown[old + add] = '\0';
		copy_bytes(stash, stash + add, text_len(stash + add) + 1);
	}
	free(line);
	return (grown);
}
