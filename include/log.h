#pragma once

#ifdef VERBOSE
#include <stdio.h> // stderr, fprintf()
#define LOG(...) fprintf(stderr, __VA_ARGS__)
#else
#define LOG(...) ((void)0)
#endif
