// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80124BF0 {
    /* 0x000 */ u8 unk_0x0[0x33C];
    /* 0x33C */ s32 unk_0x33C;
} UnkActor_80124BF0;

s32 fn_80123D88(UnkActor_80124BF0* self);

s32 fn_80124BF0(UnkActor_80124BF0* self) {
    if (self->unk_0x33C >= 6 || self->unk_0x33C <= 3) {
        return 0;
    }
    return fn_80123D88(self);
}
