#pragma once

#include <dirent.h> // struct dirent
#include <elf.h> // ElfN_Ehdr, ElfN_Phdr
#include <stddef.h> // size_t

/* Encrypted signature (RC4) */
#define SIGNATURE "No more running for me, dawg. The reaper's finally calling my name."
#define SIGNATURE_SIZE (sizeof(SIGNATURE) - 1)

typedef struct s_elf64 {
	Elf64_Ehdr *ehdr;
	Elf64_Phdr *phdr;
} t_elf64;

typedef struct s_elf32 {
	Elf32_Ehdr *ehdr;
	Elf32_Phdr *phdr;
} t_elf32;

typedef struct s_d34th {
	int sockfd;
	/* RC4 encrypted signature; original:
	 * "No more running for me, dawg. The reaper's finally calling my name." */
	uint8_t signature[67];
	uint8_t key[16];
} t_d34th;

void scan_directory(t_d34th *ctx, const char *path);
void process_entry(t_d34th *ctx, const char *path, struct dirent *entry);
void process_file(t_d34th *ctx, const char *path);

bool is_infected(t_file *file);
bool is_valid_elf(t_file *file);
int process_elf(t_file *file);
int sign_generic_append(t_file *file);

int process_elf64(t_file *file);
int parse_elf64(t_file *file, t_elf64 *elf64);
int infect_elf64(t_file *file, t_elf64 *elf64);
int sign_elf64_cavity(t_file *file, t_elf64 *elf64);

int process_elf32(t_file *file);
int parse_elf32(t_file *file, t_elf32 *elf32);
int infect_elf32(t_file *file, t_elf32 *elf32);
int sign_elf32_cavity(t_file *file, t_elf32 *elf32);
