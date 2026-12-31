// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8010F478 {
    /* 0x000 */ u8 pad_0x0[0x234];
    /* 0x234 */ s32 mType;
    /* 0x238 */ s32 mState;
} UnkActor_8010F478;

void fn_8010E2D4(UnkActor_8010F478* self, s32 state);
void fn_8010E7E8(UnkActor_8010F478* self, s32 state);
