// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
typedef struct UnkActor UnkActor;
s32 fn_801CD580(s32 direction);
s32 fn_801CF798(UnkActor* self, s32 direction, s32 newDirection);
u8 fn_801CFCF0(UnkActor* self, s32 direction);

s32 fn_801CF720(UnkActor* self, s32 direction) {
    s32 newDirection = fn_801CD580(direction);

    if (fn_801CFCF0(self, newDirection)) {
        newDirection = fn_801CF798(self, direction, newDirection);
    }
    return newDirection;
}
