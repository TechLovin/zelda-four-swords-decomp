// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkClass_80218A8C {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s16 unk_0x4; /* random timer, 60 to 180 */
} UnkClass_80218A8C;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */

UnkClass_80218A8C* fn_80218A8C(UnkClass_80218A8C* self) {
    self->unk_0x0 = 0;
    self->unk_0x4 = fn_801CD664(121) + 60;
    return self;
}
