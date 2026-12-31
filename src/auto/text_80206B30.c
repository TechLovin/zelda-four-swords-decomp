// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* The table of fn_80204834 and fn_80204A20. */
typedef struct SlotTable {
    /* 0x00 */ u8 unk_0x0;
    /* 0x04 */ void* unk_0x4[10][2]; /* actors */
    /* 0x54 */ s32 unk_0x54;
    /* 0x58 */ Vec3f unk_0x58[10];
} SlotTable;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xC4 - 0x18];
    /* 0x0C4 */ u8 unk_0xC4;
    /* 0x0C5 */ u8 unk_0x0C5[0x248 - 0xC5];
    /* 0x248 */ s32 mState;
} UnkActor;

extern const f32 lbl_8053F8A8;

u8 fn_801F15BC(void* self, s32 layer, UnkPos* pos);
SlotTable* fn_80204638(void);
u8 fn_802064E0(UnkActor* self);
u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */

u8 fn_80206B30(UnkActor* self, s32 layer, UnkPos* pos) {
    if (self->unk_0xC4 != 0 || self->mState == 3) {
        return FALSE;
    }

    switch (fn_8022461C(pos, layer)) {
        case 0x39:
            return FALSE;
        case 0x20:
            if (fn_80204638()->unk_0x0 != 0 || fn_802064E0(self)) {
                return TRUE;
            }
            if (self->mState == 4 && self->mPos.z > lbl_8053F8A8) {
                return FALSE;
            }
            break;
    }
    return fn_801F15BC(self, layer, pos);
}
