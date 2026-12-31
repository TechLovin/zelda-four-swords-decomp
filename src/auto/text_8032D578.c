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

typedef struct UnkStruct_8032D578 {
    /* 0x000 */ u8 pad_0x000[0x198];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 pad_0x19C[0x283 - 0x19C];
    /* 0x283 */ u8 unk_0x283;
} UnkStruct_8032D578;

/* list of ids ending with 'NULL' */
typedef struct UnkIdList {
    /* 0x0 */ u32 mIds[2];
} UnkIdList;

#pragma cplusplus on

extern "C" {
extern const UnkIdList lbl_80541D80; /* { 'TOMI', 'NULL' } */

UnkStruct_804CB8B0* fn_8020D58C(void);
bool fn_8020D6AC(UnkList_8020D60C* self, s32 layer, UnkPos* pos, s32 id, const u32* ignoredTypes);
u16 fn_8022461C(UnkPos* pos, s32 layer); /* the tile type at a position */
bool fn_802265DC(UnkPos* pos, s32 layer, u8 arg2);
bool fn_8032D578(UnkStruct_8032D578* self, s32 layer, UnkPos* pos);
}

static inline bool checkList(s32 layer, UnkPos* pos, s32 id, const u32* ignoredTypes) {
    UnkStruct_804CB8B0* manager = fn_8020D58C();

    return fn_8020D6AC(&manager->mLists[manager->unk_0x1], layer, pos, id, ignoredTypes);
}

static inline bool checkTile(UnkPos* pos, s32 layer) {
    s32 tile = fn_8022461C(pos, layer);

    if (tile == 0x3B || tile == 0x23) {
        return false;
    }
    return fn_802265DC(pos, layer, 0);
}

bool fn_8032D578(UnkStruct_8032D578* self, s32 layer, UnkPos* pos) {
    UnkIdList ignoredTypes = lbl_80541D80;
    u8 result;

    if (checkList(layer, pos, self->unk_0x198, ignoredTypes.mIds) == TRUE) {
        return TRUE;
    }
    result = checkTile(pos, layer);
    if (!result) {
        self->unk_0x283 = 0;
    }
    return result;
}
