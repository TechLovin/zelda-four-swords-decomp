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

/* whether the position is blocked; certain tiles let the actor through for the next 120 calls */
u8 fn_801F132C(UnkActor* self, s32 layer, UnkPos* pos, s32* timer) {
    s32 type;
    s32 tile;

    if (*timer == 0) {
        if (checkList(layer, pos, self->unk_0x198)) {
            return TRUE;
        }
        type = fn_8022461C(pos, layer);
        tile = fn_80226850(pos, layer);
        if (tile == 0x230 || tile == 0x231) {
            return FALSE;
        }
        if (type != 0 && type != 4 && type != 5 && type != 6 && type != 7 && type != 2 && type != 3 && type != 0x50 &&
            type != 0xE && type != 0xC && type != 0x27 && type != 0x28 && type != 0x29 && type != 0x2A &&
            type != 0x2B && type != 0x2C && type != 0x2D && type != 0x2E && type != 0x2F && type != 0x20 &&
            type != 0xD && type != 0x39 && type != 0x3A && type != 0x3B && type != 0x4C && type != 0x4D &&
            type != 0x4E && type != 0x4F && type != 0x24) {
            if ((type == 0x10 || type == 0x11 || type == 0x12 || type == 0x13 || (tile >= 0x140 && tile <= 0x15F)) &&
                tile != 0x146 && tile != 0x147 && tile != 0x148 && tile != 0x159 && tile != 0x15A && tile != 0x15B) {
                *timer = 120;
                return FALSE;
            }
            if (tile == 0x3A || tile == 0x3D) {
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
        (*timer)--;
    }
    return FALSE;
}
