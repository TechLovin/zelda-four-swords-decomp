// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
typedef struct JKRHeap JKRHeap;
void fn_800838F4(void* ptr, JKRHeap* heap); /* JKRHeap::free */
void fn_804283B0(void* ptr) {
    fn_800838F4(ptr, NULL);
}
