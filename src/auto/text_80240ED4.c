/* Functions from 0x80240ED4 to 0x80240F28, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor_80240ED4 {
    /* 0x0000 */ u8 pad_0x0[0x1240];
    /* 0x1240 */ s32 unk_0x1240; // state
} UnkActor_80240ED4;

BOOL fn_80240ED4(UnkActor_80240ED4* self) {
    return self->unk_0x1240 == 0x1E || self->unk_0x1240 == 0x32;
}

BOOL fn_80240EF4(UnkActor_80240ED4* self) {
    return self->unk_0x1240 == 0x42 || self->unk_0x1240 == 0x43;
}

BOOL fn_80240F14(UnkActor_80240ED4* self) {
    return self->unk_0x1240 == 0x41;
}

