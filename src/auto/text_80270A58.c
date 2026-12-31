/* Functions from 0x80270A58 to 0x80270ABC, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer {
    /* 0x0000 */ u8 pad_0x0000[0xD2D];
    /* 0x0D2D */ u8 unk_0xD2D;
    /* 0x0D2E */ u8 pad_0xD2E[0x1240 - 0xD2E];
    /* 0x1240 */ s32 unk_0x1240; // state
    /* 0x1244 */ s32 unk_0x1244;
} UnkPlayer;

BOOL fn_80270A58(UnkPlayer* self) {
    if (self->unk_0xD2D != 0 || self->unk_0x1244 == 0x34 || self->unk_0x1240 == 0x34) {
        return TRUE;
    }
    return FALSE;
}

BOOL fn_80270A8C(UnkPlayer* self) {
    if (self->unk_0x1244 == 0x33 || self->unk_0x1240 == 0x33 || self->unk_0x1240 == 0x34) {
        return TRUE;
    }
    return FALSE;
}

