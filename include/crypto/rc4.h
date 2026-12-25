#ifndef RC4_H
#define RC4_H

#include <stddef.h> // size_t
#include <stdint.h> // uintN_t

typedef struct s_rc4_ctx
{
	uint8_t s[256];
	uint8_t i;
	uint8_t j;
} t_rc4_ctx;

/* key_len must be between 1 and 256 */
void rc4_init(t_rc4_ctx *ctx, const uint8_t *key, size_t key_len);

/* Encrypts or decrypts; in and out may be the same buffer */
void rc4_crypt(t_rc4_ctx *ctx, const uint8_t *in, uint8_t *out, size_t len);

#endif
