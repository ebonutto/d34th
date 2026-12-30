#pragma once

typedef struct s_backdoor {
	int sockfd;
} t_backdoor;

int backdoor_init(t_d34th *ctx);
void backdoor_run(t_d34th *ctx, t_file *file);
void backdoor_close(t_d34th *ctx);
