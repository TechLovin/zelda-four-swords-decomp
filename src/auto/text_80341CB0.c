// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
void* fn_801F856C(void);
void* fn_801F9484(void* manager, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
void* fn_80341CB0(s32 arg0, s32 arg1) {
    return fn_801F9484(fn_801F856C(), 'BBMB', arg0, arg1, 0x30000, -1, -1);
}
