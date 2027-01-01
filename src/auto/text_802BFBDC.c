// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
    /* 0x000 */ u8 unk_0x000[0x198];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x258 - 0x19C];
    /* 0x258 */ s32 mTimer;
} UnkActor;

typedef struct UnkScene {
    /* 0x000 */ u8 unk_0x0[0x170];
    /* 0x170 */ u8 unk_0x170;
    /* 0x171 */ u8 unk_0x171;
} UnkScene;

UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, UnkPos* pos, s32 id, u32* ignoredTypes);
u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
u16 fn_80226850(UnkPos* pos, s32 layer); /* the tile at a position */
UnkScene* fn_802D6A9C(void);

static inline u8 checkList(s32 layer, UnkPos* pos, s32 id) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    return fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL);
}

u8 fn_802BFBDC(UnkActor* self, s32 layer, UnkPos* pos) {
    int type;
    int tile;

    if (self->mTimer == 0) {
        if (checkList(layer, pos, self->unk_0x198)) {
            return TRUE;
        }
        type = fn_8022461C(pos, layer);
        tile = fn_80226850(pos, layer);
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
        if (type != 0 && type != 4 && type != 5 && type != 6 && type != 7 && type != 2 && type != 3 && type != 0x50 &&
            type != 0xE && type != 0xC && type != 0x2C && type != 0x2D && type != 0x2E && type != 0x2F &&
            type != 0x20 && type != 0xD && type != 0x39 && type != 0x3A && type != 0x3B && type != 0x4C &&
            type != 0x4D && type != 0x4E && type != 0x4F && type != 0x24) {
            if (type == 0x10 || type == 0x11 || type == 0x12 || type == 0x13) {
                self->mTimer = 120;
                return FALSE;
            }
            if (fn_80226850(pos, layer) == 0x3A || fn_80226850(pos, layer) == 0x3D) {
                return FALSE;
            }
            if (type == 0x25) {
                return fn_802D6A9C()->unk_0x171 == 0;
            }
            if (type == 0x26) {
                return fn_802D6A9C()->unk_0x171 == 1;
            }
            if (type != 0x22 || fn_802D6A9C()->unk_0x170 == 1) {
                return TRUE;
            }
        }
    } else {
        self->mTimer--;
    }
    return FALSE;
}
