
#include "file.h"

#include <sys/mman.h> // MAP_FAILED, MAP_SHARED, PROT_READ, PROT_WRITE, munmap(), mmap()
#include <sys/stat.h> // struct stat, S_ISREG(), fstat()

#include <fcntl.h> // O_RDWR, open()
#include <stddef.h> // NULL
#include <unistd.h> // close()

int file_open(t_file *file, const char *path)
{
	file->path = path;

	int fd = open(path, O_RDWR);
	if (fd == -1)
		return 1;

	struct stat st;
	if (fstat(fd, &st) == -1) {
		close(fd);
		return 1;
	}

	if (!S_ISREG(st.st_mode) || st.st_size <= 0) {
		close(fd);
		return 1;
	}

	file->fd = fd;
	file->size = st.st_size;

	return 0;
}

void file_close(t_file *file)
{
	close(file->fd);
}

int file_map(t_file *file)
{
	file->map = mmap(NULL, file->size, PROT_READ | PROT_WRITE, MAP_SHARED,
	                 file->fd, 0);
	if (file->map == MAP_FAILED)
		return 1;
	return 0;
}

void file_unmap(t_file *file)
{
	munmap(file->map, file->size);
}
