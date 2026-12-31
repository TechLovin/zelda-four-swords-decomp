// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801B9960 {
    /* 0x000 */ u8 pad_0x000[0xFC];
    /* 0x0FC */ s32 unk_0x0FC;
    /* 0x100 */ u8 pad_0x100[0x8];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x124];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 pad_0x234[0x14];
    /* 0x248 */ s32 unk_0x248;
} UnkStruct_801B9960;

void fn_801CE32C(UnkStruct_801B9960* self);

static inline u8 UnkStruct_801B9960_isActive(UnkStruct_801B9960* self) {
    u8 active = FALSE;

    if (self->unk_0x248 == 3 ||
        (self->unk_0x108 > 0 && ((self->unk_0x230 & 7) == 0 || self->unk_0x0FC != 5))) {
        active = TRUE;
    }
    return active;
}

void fn_801B9960(UnkStruct_801B9960* self) {
    if (UnkStruct_801B9960_isActive(self)) {
        fn_801CE32C(self);
    }
}
