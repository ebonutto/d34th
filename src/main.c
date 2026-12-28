#include "d34th.h"

/* Do not forget to use absolute paths for daemon to work (forgot count: 3) */
int main(void)
{
	t_backdoor ctx;
	if (backdoor_init(&ctx) == 0)
		return 0;

	const char *paths[] = { "./tests", NULL };
	for (size_t i = 0; paths[i]; i++)
		scan_directory(&ctx, paths[i]);

	backdoor_close(&ctx);
	return 0;
}
