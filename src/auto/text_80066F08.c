// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#define ARRAY_HEADER_SIZE 16

typedef void (*Destructor)(void* object, s32 flag);

void fn_800845A4(void* ptr); /* operator delete[] */

