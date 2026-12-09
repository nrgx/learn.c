#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
	char *data;
	size_t len;
	size_t cap;
} CString;

CString cstring_new(const char *init) {
	size_t len = init ? strlen(init) : 0;
	size_t cap = len + 1; 
	char *data = (char *)malloc(cap);

	if (!data) {
		fprintf(stderr, "memory allocation failed\n");
		exit(EXIT_FAILURE);
	}

	if (init) {
		memcpy(data, init, len);
	}

	data[len] = '\0';

	return (CString){ .data = data, .len = len, .cap = cap }; 
}

void cstring_free(CString *s) {
	if (s && s->data) {
		free(s->data);
		s->data = NULL;
		s->len = 0;
		s->len = 0;
	}
}

bool cstring_append(CString *s, const char *suffix){
	if (!s || !suffix) return false;

	size_t suffix_len = strlen(suffix);
	size_t total = s->len + suffix_len;

	if (total > s->cap) {
		size_t new_cap = s->cap > 0 ? s->cap : 16;
		while (new_cap < total) {
			new_cap *= 2;
		}

		char *new_data = (char *)realloc(s->data, new_cap);
		if (!new_data) return false;

		s->data = new_data;
		s->cap = new_cap;
	}

	memcpy(s->data + s->len, suffix, suffix_len);
	s->len += suffix_len;
	s->data[s->len] = '\0';
	return true;
}

int main(void) {
	CString s = cstring_new("hello");
	printf("new: %s\nlen: %zu\ncap: %zu\n", s.data, s.len, s.cap);
	cstring_append(&s, " world");
	printf("updated: %s\nlen: %zu\ncap: %zu\n", s.data, s.len, s.cap);
	cstring_free(&s);
	return 0;
}

