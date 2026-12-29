#include "crypto/rc4.h"

#include <stdint.h> // uintN_t
#include <stddef.h> // size_t

static void swap(uint8_t *a, uint8_t *b)
{
	uint8_t tmp = *a;
	*a = *b;
	*b = tmp;
}

void rc4_init(t_rc4_ctx *ctx, const uint8_t *key, size_t key_len)
{
	for (int i = 0; i < 256; i++)
		ctx->s[i] = i;

	uint8_t j = 0;
	for (int i = 0; i < 256; i++) {
		j = (uint8_t)(j + ctx->s[i] + key[i % key_len]);
		swap(&ctx->s[i], &ctx->s[j]);
	}

	ctx->i = 0;
	ctx->j = 0;
}

void rc4_crypt(t_rc4_ctx *ctx, const uint8_t *in, uint8_t *out, size_t len)
{
	uint8_t i = ctx->i;
	uint8_t j = ctx->j;

	for (size_t n = 0; n < len; n++) {
		i++;
		j += ctx->s[i];

		swap(&ctx->s[i], &ctx->s[j]);

		uint8_t k = ctx->s[(uint8_t)(ctx->s[i] + ctx->s[j])];
		out[n] = in[n] ^ k;
	}

	ctx->i = i;
	ctx->j = j;
}
