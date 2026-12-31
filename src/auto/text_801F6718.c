// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
void* fn_801F9484(void* manager, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
#pragma exceptions on
void* fn_801F6718(void* manager, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    return fn_801F9484(manager, 'SCRE', arg2, arg3, (arg4 & 0xFFFF) | ((arg1 & 0xFF) << 16) | (arg5 << 24), -1, -1);
}
