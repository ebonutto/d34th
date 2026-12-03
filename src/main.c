#include "d34th.h"

#include <stddef.h> // size_t, NULL

/* Do not forget to use absolute paths for daemon to work (forgot count: 3) */
int main(void)
{
	t_backdoor ctx;
	const char *paths[] = {
		"./tests",
		NULL
	};

	if (backdoor_init(&ctx))
		return (0);

	for (size_t i = 0; paths[i]; i++)
		scan_directory(&ctx, paths[i]);

	backdoor_close(&ctx);
	return (0);
}
