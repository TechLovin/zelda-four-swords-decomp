/* Functions from 0x801227D4 to 0x8012285C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0x108];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 pad_0x10C[0x333 - 0x10C];
    /* 0x333 */ u8 unk_0x333;
    /* 0x334 */ u8 pad_0x334[0x350 - 0x334];
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ u8 pad_0x354[0x358 - 0x354];
    /* 0x358 */ s32 unk_0x358;
} UnkActor;

BOOL fn_801227D4(UnkActor* self) {
    self->unk_0x350++;
    if (self->unk_0x350 >= 90) {
        self->unk_0x350 = 0;
        return TRUE;
    }
    return FALSE;
}

BOOL fn_80122804(UnkActor* self) {
    self->unk_0x358++;
    if (self->unk_0x358 >= 15) {
        self->unk_0x358 = 0;
        return TRUE;
    }
    return FALSE;
}

u8 fn_80122834(UnkActor* self) {
    if (self->unk_0x108 == 0 && self->unk_0x333 == 0) {
        return TRUE;
    }
    return FALSE;
}

