#include "get_next_line_bonus.h"

static void copy_bytes(char *dst, const char *src, size_t count) {
	size_t i;

	i = 0;
	while (i < count) {
		dst[i] = src[i];
		i++;
	}
}

size_t chunk_len(const char *src, size_t max) {
	size_t len;

	len = 0;
	while (len < max && src[len] != '\n')
		len++;
	if (len < max)
		len++;
	return (len);
}

int add_chunk(t_line *line, const char *src, size_t count) {
	char *grown;
	size_t cap;

	if (line->len + count + 1 > line->cap) {
		cap = (line->len + count) * 2 + 1;
		grown = malloc(cap);
		if (!grown)
			return (0);
		copy_bytes(grown, line->data, line->len);
		free(line->data);
		line->data = grown;
		line->cap = cap;
	}
	copy_bytes(line->data + line->len, src, count);
	line->len += count;
	line->data[line->len] = '\0';
	return (1);
}
