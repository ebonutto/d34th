#include "d34th.h"

#include <stddef.h> // size_t, NULL
#include <unistd.h> // close()

int d34th_init(t_d34th *ctx)
{
	backdoor_init();
	return 0;
}

static void d34th_cleanup(t_d34th *ctx)
{
	close(ctx->sockfd);
}

int main(void)
{
	t_d34th ctx;
	if (d34th_init(&ctx) != 0)
		return 0;

	/* Use an absolute path for the daemon */
	const char *paths[] = { "./tests", NULL };
	for (size_t i = 0; paths[i]; i++)
		scan_directory(&ctx, paths[i]);

	d34th_cleanup(&ctx);
	return 0;
}
