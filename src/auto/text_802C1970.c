// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct UnkScene {
    /* 0x00000 */ u8 unk_0x0[0x170];
    /* 0x00170 */ u8 unk_0x170;
    /* 0x00171 */ u8 unk_0x171;
    /* 0x00172 */ u8 unk_0x172[0x131DF - 0x172];
    /* 0x131DF */ u8 unk_0x131DF[0x10];
} UnkScene;

typedef struct UnkStruct_802C18BC {
    /* 0x000 */ u8 pad_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x008[0x14 - 0x8];
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 pad_0x018[0x3C - 0x18];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ u8 pad_0x040[0x280 - 0x40];
    /* 0x280 */ s32 mState;
    /* 0x284 */ u8 pad_0x284[0x288 - 0x284];
    /* 0x288 */ s32 mTimer;
} UnkStruct_802C18BC;

extern const f32 lbl_80540C70;
extern const f32 lbl_80540C74;
extern const f32 lbl_80540C78;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
u16 fn_80226850(UnkPos* pos, s32 layer); /* the tile at a position */
UnkScene* fn_802D6A9C(void);

static inline u8 UnkScene_getUnk131DF(UnkScene* self, s32 layer) {
    return self->unk_0x131DF[layer];
}

static inline void raiseTo(UnkStruct_802C18BC* self, f32 height) {
    if (self->unk_0x14 < height) {
        self->unk_0x14 = height;
    }
}

u8 fn_802C1970(UnkStruct_802C18BC* self, s32 layer, UnkPos* pos) {
    s32 type = fn_8022461C(pos, layer);
    s32 tile = fn_80226850(pos, layer);
    s32 selfLayer;

    if (tile == 0x230 || tile == 0x231) {
        return FALSE;
    }
    if (tile == 0x19E || tile == 0x19F || tile == 0x350 || tile == 0x351 || tile == 0x342 || tile == 0x343 ||
        tile == 0x345 || tile == 0x346 || tile == 0x355 || tile == 0x356 || tile == 0x2EE || tile == 0x2EF ||
        tile == 0x2FE || tile == 0x2FF || tile == 0x338 || tile == 0x339 || tile == 0x32A || tile == 0x32B ||
        tile == 0x32D || tile == 0x32E || tile == 0x33D || tile == 0x33E || tile == 0x2CE || tile == 0x2CF ||
        tile == 0x2DE || tile == 0x2DF || tile == 0x3B0 || tile == 0x3B1 || tile == 0x3A2 || tile == 0x3A3 ||
        tile == 0x3A5 || tile == 0x3A6 || tile == 0x3B6 || tile == 0x398 || tile == 0x399 || tile == 0x38A ||
        tile == 0x38B || tile == 0x39D || tile == 0x38D || tile == 0x38E || tile == 0x39E) {
        return TRUE;
    }
    if ((self->mState == 0 || self->mState == 1 || self->mState == 2 || self->mState == 6 || self->mState == 9) &&
        (tile == 0x1A8 || tile == 0x1A9 || tile == 0x1AA)) {
        return TRUE;
    }

    selfLayer = self->mLayer;
    if (UnkScene_getUnk131DF(fn_802D6A9C(), selfLayer) != 0 && tile == 0x14) {
        return FALSE;
    }

    if (type != 0 && type != 4 && type != 5 && type != 6 && type != 7 && type != 2 && type != 3 && type != 0x50 &&
        type != 0xE && type != 0xC && type != 0x2C && type != 0x2D && type != 0x2E && type != 0x2F && type != 0x20 &&
        type != 0xD && type != 0x39 && type != 0x3A && type != 0x3B && type != 0x4C && type != 0x4D && type != 0x4E &&
        type != 0x4F && type != 0x24) {
        if (type == 0x10 || type == 0x11 || type == 0x12 || type == 0x13 || type == 0x14 || type == 0x15 ||
            type == 0x16 || type == 0x17) {
            if (self->mState == 7 || self->mState == 8) {
                return FALSE;
            }
            if (self->unk_0x14 > lbl_80540C70 && self->unk_0x3C == lbl_80540C74) {
                self->mTimer = 300;
                if (self->unk_0x14 < lbl_80540C78) {
                    self->unk_0x14 = lbl_80540C78;
                }
                return FALSE;
            }
        }
        if (tile == 0x3A) {
            return TRUE;
        }
        if (tile == 0x3D) {
            return FALSE;
        }
        if (type == 0x25) {
            return fn_802D6A9C()->unk_0x171 == 0;
        }
        if (type == 0x26) {
            return fn_802D6A9C()->unk_0x171 == 1;
        }
        if (type == 0x18 || type == 0x19 || type == 0x1A || type == 0x1B) {
            return FALSE;
        }
        if (type != 0x22 || fn_802D6A9C()->unk_0x170 == 1) {
            return TRUE;
        }
    }
    return FALSE;
}
