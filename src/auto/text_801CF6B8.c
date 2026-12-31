// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
typedef struct UnkActor UnkActor;
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
s32 fn_801CF720(UnkActor* self, s32 direction);
u8 fn_801CFCF0(UnkActor* self, s32 direction);
s32 fn_801CF6B8(UnkActor* self) {
    s32 direction = fn_801CD664(4);

    if (fn_801CFCF0(self, direction)) {
        direction = fn_801CF720(self, direction);
    }
    return direction;
}
