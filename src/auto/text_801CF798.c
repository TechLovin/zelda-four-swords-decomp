// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor UnkActor;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
u8 fn_801CFCF0(UnkActor* self, s32 direction);

s32 fn_801CF798(UnkActor* self, s32 direction, s32 newDirection) {
    s32 candidates[2];
    s32* candidate = candidates;
    s32 index;
    int i;

    for (i = 0; i < 4; i++) {
        if (i != direction && i != newDirection) {
            *candidate++ = i;
        }
    }

    index = fn_801CD664(2);
    if (fn_801CFCF0(self, candidates[index]) == 0) {
        return candidates[index];
    }
    return candidates[1 - index];
}
