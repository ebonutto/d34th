#pragma once

#include <stddef.h> // size_t

typedef struct s_file {
	const char *path;
	int fd;
	size_t size;
	unsigned char *map;
} t_file;

int file_open(t_file *file, const char *path);
int file_map(t_file *file);
void file_unmap(t_file *file);
void file_close(t_file *file);
