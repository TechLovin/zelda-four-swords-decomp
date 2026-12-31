/* Functions from 0x80272184 to 0x802721A8, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8027218C {
    /* 0x0000 */ u8 pad_0x0[0x45C];
    /* 0x045C */ s32 unk_0x45C;
    /* 0x0460 */ u8 pad_0x460[0x1240 - 0x460];
    /* 0x1240 */ s32 unk_0x1240;
} UnkStruct_8027218C;

s32 fn_80272184(void) {
    return 4;
}

s32 fn_8027218C(UnkStruct_8027218C* self) {
    if (self->unk_0x1240 != 4) {
        return 0;
    }
    return self->unk_0x45C;
}

