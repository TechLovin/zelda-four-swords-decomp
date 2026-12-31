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

typedef struct UnkStruct_801F15BC {
    /* 0x000 */ u8 pad_0x000[0x198];
    /* 0x198 */ s32 unk_0x198;
} UnkStruct_801F15BC;

u8 fn_802265DC(UnkPos* pos, s32 layer, u8 arg2);
UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, UnkPos* pos, s32 id, u32* ignoredTypes);

static inline BOOL checkPos2(UnkStruct_801F15BC* self, UnkPos* pos, int layer) {
    s32 id;
    UnkStruct_804CB8B0* manager;
    BOOL result = TRUE;

    if (!fn_802265DC(pos, layer, 0)) {
        id = self->unk_0x198;
        manager = fn_8020D58C();
        if (!fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL)) {
            result = FALSE;
        }
    }
    return result;
}

static inline BOOL checkPos3(UnkPos* pos, int layer, UnkStruct_801F15BC* self) {
    BOOL result = TRUE;

    if (!fn_802265DC(pos, layer, 0)) {
        s32 id = self->unk_0x198;
        UnkStruct_804CB8B0* manager = fn_8020D58C();

        if (!fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL)) {
            result = FALSE;
        }
    }
    return result;
}

static inline BOOL checkPos(UnkStruct_801F15BC* self, UnkPos* pos, int layer) {
    BOOL result = TRUE;

    if (!fn_802265DC(pos, layer, 0)) {
        s32 id = self->unk_0x198;
        UnkStruct_804CB8B0* manager = fn_8020D58C();

        if (!fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL)) {
            result = FALSE;
        }
    }
    return result;
}

BOOL fn_801F15BC(UnkStruct_801F15BC* self, s32 layer, UnkPos* pos) {
    return checkPos2(self, pos, layer);
}
