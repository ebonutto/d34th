#include "d34th.h"

#include <dirent.h> // DIR, struct dirent, closedir(), opendir(), readdir()
#include <stddef.h> // NULL

void scan_directory(t_backdoor *ctx, const char *path)
{
	DIR *dir;
	struct dirent *entry;

	LOG("[*] Scanning directory '%s'\n", path);

	dir = opendir(path);
	if (dir == NULL)
		return ;

	while ((entry = readdir(dir)) != NULL)
		process_entry(ctx, path, entry);

	closedir(dir);
}
