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

typedef struct UnkStruct_801BEE6C {
    /* 0x00 */ u8 unk_0x00[0x90];
    /* 0x90 */ s32 unk_0x90;
} UnkStruct_801BEE6C;

u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
u8 fn_802265DC(UnkPos* pos, s32 layer, u8 arg2);
UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* self, s32 layer, UnkPos* pos, s32 id, u32* ignoredTypes);

static inline u8 UnkStruct_804CB8B0_check(UnkStruct_804CB8B0* self, s32 layer, UnkPos* pos, s32 id,
                                          u32* ignoredTypes) {
    return fn_8020D6AC(&self->mLists[self->unk_0x1], layer, pos, id, ignoredTypes);
}

static inline BOOL checkPos(UnkPos* pos, int layer, s32* idPtr) {
    s32 id;
    UnkStruct_804CB8B0* manager;
    BOOL result = TRUE;

    if (!fn_802265DC(pos, layer, 0)) {
        id = *idPtr;
        manager = fn_8020D58C();
        if (!fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL)) {
            result = FALSE;
        }
    }
    return result;
}

static inline BOOL checkPos3(UnkStruct_801BEE6C* self, int layer, UnkPos* pos) {
    s32 id;
    UnkStruct_804CB8B0* manager;
    BOOL result = TRUE;

    if (!fn_802265DC(pos, layer, 0)) {
        id = self->unk_0x90;
        manager = fn_8020D58C();
        if (!fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL)) {
            result = FALSE;
        }
    }
    return result;
}

static inline BOOL checkPosDefault(UnkStruct_801BEE6C* self, int layer, UnkPos* pos) {
    BOOL result = TRUE;
    s32 id;
    UnkStruct_804CB8B0* manager;

    if (!fn_802265DC(pos, layer, 0)) {
        id = self->unk_0x90;
        manager = fn_8020D58C();
        if (!fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL)) {
            result = FALSE;
        }
    }
    return result;
}

static inline BOOL checkPos2(UnkStruct_801BEE6C* self, UnkPos* pos, int layer) {
    s32 id;
    UnkStruct_804CB8B0* manager;
    s32 result;

    switch (fn_8022461C(pos, layer)) {
        case 3:
        case 13:
        case 14:
            return FALSE;
    }

    result = TRUE;
    if (!fn_802265DC(pos, layer, 0)) {
        id = self->unk_0x90;
        manager = fn_8020D58C();
        if (!fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, NULL)) {
            result = FALSE;
        }
    }
    return result;
}

BOOL fn_801BEE6C(UnkStruct_801BEE6C* self, int layer, UnkPos* pos) {
    switch (fn_8022461C(pos, layer)) {
        case 3:
        case 13:
        case 14:
            return FALSE;
    }

    return checkPosDefault(self, layer, pos);
}
