// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct UnkPos {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkPos;

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkEntry_8020D60C;

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; /* size 0x784 */

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; /* size 0xF0C */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x94];
    /* 0x094 */ u16 unk_0x94;
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x9C[0xFC];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x9C];
    /* 0x238 */ u8 unk_0x238;  /* set over tile types 0x10-0x17, blocks the special tiles */
    /* 0x23C */ s32 unk_0x23C; /* frames since unk_0x238 was set */
    /* 0x240 */ s32 unk_0x240; /* frames spent against a one-way tile */
} UnkActor;

typedef struct UnkScene {
    /* 0x000 */ u8 unk_0x0[0x170];
    /* 0x170 */ u8 unk_0x170;
    /* 0x171 */ u8 unk_0x171;
} UnkScene;

extern const u32 lbl_804662E8[5]; /* { 'TOMI', 'IPOT', 'IBBM', 'BMST', 'NULL' } */

UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, UnkPos* pos, s32 id, const u32* ignoredTypes);
u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
u16 fn_80226850(UnkPos* pos, s32 layer); /* the tile at a position */
UnkScene* fn_802D6A9C(void);

static inline u8 checkList(s32 layer, UnkPos* pos, s32 id, const u32* ignoredTypes) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    return fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, ignoredTypes);
}

u8 fn_8016636C(UnkActor* self, u32 layer, UnkPos* pos) {
    s32 type;
    s32 tile;

    if (checkList(layer, pos, self->unk_0x198, lbl_804662E8) == TRUE) {
        return TRUE;
    }
    type = fn_8022461C(pos, layer);
    tile = fn_80226850(pos, layer);
    if (type == 0x10 || type == 0x11 || type == 0x12 || type == 0x13 || type == 0x14 || type == 0x15 || type == 0x16 ||
        type == 0x17 || (tile >= 0x140 && tile <= 0x15F)) {
        self->unk_0x23C = 0;
        self->unk_0x238 = TRUE;
        return FALSE;
    }
    if ((self->unk_0x94 == 0 || self->unk_0x94 == 4) && tile >= 0x40 && tile <= 0x9A) {
        return FALSE;
    }
    if (tile == 0x230 || tile == 0x231 || tile == 0x234) {
        self->unk_0x238 = FALSE;
        return FALSE;
    }
    if (type != 0 && type != 4 && type != 5 && type != 6 && type != 7 && type != 2 && type != 3 && type != 0x50 &&
        type != 0xE && type != 0xC && type != 0x27 && type != 0x28 && type != 0x29 && type != 0x2A && type != 0x2B &&
        type != 0x2C && type != 0x2D && type != 0x2E && type != 0x2F && type != 0x20 && type != 0xD && type != 0x39 &&
        type != 0x3A && type != 0x3B && type != 0x4C && type != 0x4D && type != 0x4E && type != 0x4F && type != 0x24) {
        if (type == 7 || type == 8 || type == 0xA) {
            if (self->unk_0x98 == 1) {
                return FALSE;
            }
            if (!self->unk_0x238) {
                self->unk_0x240++;
                if (self->unk_0x240 > 20) {
                    return TRUE;
                }
            }
            return FALSE;
        }
        if (type == 6 || type == 9 || type == 0xB) {
            if (self->unk_0x98 == 0) {
                return FALSE;
            }
            if (!self->unk_0x238) {
                self->unk_0x240++;
                if (self->unk_0x240 > 20) {
                    return TRUE;
                }
            }
            return FALSE;
        }
        if (type == 4) {
            if (self->unk_0x98 == 2) {
                return FALSE;
            }
            if (!self->unk_0x238) {
                self->unk_0x240++;
                if (self->unk_0x240 > 20) {
                    return TRUE;
                }
            }
            return FALSE;
        }
        if (type == 5) {
            if (self->unk_0x98 == 3) {
                return FALSE;
            }
            if (!self->unk_0x238) {
                self->unk_0x240++;
                if (self->unk_0x240 > 20) {
                    return TRUE;
                }
            }
            return FALSE;
        }
        if (fn_80226850(pos, layer) == 0x3A || fn_80226850(pos, layer) == 0x3D) {
            self->unk_0x238 = FALSE;
            return FALSE;
        }
        if (tile == 0x14) {
            self->unk_0x238 = FALSE;
            return FALSE;
        }
        if (type == 0x25) {
            if (!self->unk_0x238 && fn_802D6A9C()->unk_0x171 == 0) {
                return TRUE;
            }
            self->unk_0x238 = FALSE;
            return FALSE;
        }
        if (type == 0x26) {
            if (!self->unk_0x238 && fn_802D6A9C()->unk_0x171 == 1) {
                return TRUE;
            }
            self->unk_0x238 = FALSE;
            return FALSE;
        }
        if (!self->unk_0x238 && (type != 0x22 || fn_802D6A9C()->unk_0x170 == 1)) {
            return TRUE;
        }
        if (self->unk_0x238 == TRUE) {
            return FALSE;
        }
    }
    if (self->unk_0x238 == TRUE) {
        self->unk_0x23C++;
        if (self->unk_0x23C > 11) {
            self->unk_0x23C = 0;
            self->unk_0x238 = FALSE;
        }
    }
    return FALSE;
}
