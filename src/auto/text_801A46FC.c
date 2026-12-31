// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
s32 fn_801A41D8(void* actor, s32 arg1, void* arg2);
s32 fn_801A46FC(s32 id, s32 arg1, void* arg2) {
    return fn_801A41D8(fn_801F666C(fn_801F856C(), id), arg1, arg2);
}
