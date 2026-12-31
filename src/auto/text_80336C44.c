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

typedef struct UnkScene {
    /* 0x000 */ u8 unk_0x0[0x170];
    /* 0x170 */ u8 unk_0x170;
    /* 0x171 */ u8 unk_0x171;
} UnkScene;

typedef struct UnkStruct_80336C44 {
    /* 0x000 */ u8 unk_0x000[0x198];
    /* 0x198 */ s32 unk_0x198;
} UnkStruct_80336C44;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
u8 fn_802265DC(UnkPos* pos, s32 layer, u8 arg2);
UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, UnkPos* pos, s32 id, u32* ignoredTypes);
UnkScene* fn_802D6A9C(void);

static inline u8 checkOtherList(UnkStruct_80336C44* self, int layer, UnkPos* pos) {
    s32 id = self->unk_0x198;
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    return fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL);
}

u8 fn_80336C44(UnkStruct_80336C44* self, s32 layer, UnkPos* pos) {
    s32 id = self->unk_0x198;
    UnkStruct_804CB8B0* manager = fn_8020D58C();
    s32 type;

    if (fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL) == TRUE) {
        return TRUE;
    }

    type = fn_8022461C(pos, layer);
    if (type == 0 || type == 2 || type == 0x50 || type == 0x39 || type == 0xD || type == 0x61) {
        return FALSE;
    }
    if (type == 0x22 && fn_802D6A9C()->unk_0x170 == 0) {
        return FALSE;
    }
    if (type == 0x25 && fn_802D6A9C()->unk_0x171 == 0) {
        return FALSE;
    }

    /* half tiles: only one side of the 16x16 tile blocks */
    if (type == 4) {
        if (((s32)pos->y & 0xF) >= 8) {
            return FALSE;
        }
    } else if (type == 5) {
        if (((s32)pos->y & 0xF) < 8) {
            return FALSE;
        }
    } else if (type == 6) {
        if (((s32)pos->x & 0xF) >= 8) {
            return FALSE;
        }
    } else if (type == 7) {
        if (((s32)pos->x & 0xF) < 8) {
            return FALSE;
        }
    }
    return fn_802265DC(pos, layer, 1);
}
