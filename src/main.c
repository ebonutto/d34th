#include "d34th.h"

#include <stddef.h> // size_t, NULL

/* Do not forget to use absolute paths for daemon to work (forgot count: 3) */
int main(void)
{
	const char *paths[] = {
		"./tests",
		NULL
	};

	for (size_t i = 0; paths[i]; i++)
		scan_directory(paths[i]);

	return (0);
}
