// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

void* fn_801F856C(void); /* actor manager */
void* fn_801F8544(void* manager, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

void* fn_801CB434(s32 arg0, s32 arg1, u8 arg2) {
    s32 type = arg2 ? 5 : 4;

    return fn_801F8544(fn_801F856C(), 'RUPY', arg0, arg1, type | 0x261E00);
}
