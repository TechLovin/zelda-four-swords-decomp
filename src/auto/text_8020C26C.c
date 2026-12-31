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

typedef struct UnkActor_8020C26C {
    /* 0x000 */ u8 unk_0x000[0x198];
    /* 0x198 */ s32 unk_0x198;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u32 unk_0x230;
} UnkActor_8020C26C;

/* list of ids ending with 'NULL': { 'TOMI', 'NULL' } */
extern const u32 lbl_8053F9E0[2];

u8 fn_802265DC(UnkPos* pos, s32 layer, u8 arg2);
UnkStruct_804CB8B0* fn_8020D58C(void);
u8 fn_8020D6AC(UnkList_8020D60C* list, s32 layer, UnkPos* pos, s32 id, const u32* excludeIds);

static inline u8 UnkStruct_804CB8B0_check(UnkStruct_804CB8B0* self, s32 layer, UnkPos* pos, s32 id,
                                          const u32* excludeIds) {
    return fn_8020D6AC(&self->mLists[self->unk_0x1], layer, pos, id, excludeIds);
}

static inline BOOL UnkActor_8020C26C_isBlocked(UnkActor_8020C26C* self, s32 layer, UnkPos* pos,
                                               const u32* excludeIds) {
    return fn_802265DC(pos, layer, 0) ||
           UnkStruct_804CB8B0_check(fn_8020D58C(), layer, pos, self->unk_0x198, excludeIds);
}

BOOL fn_8020C26C(UnkActor_8020C26C* self, s32 layer, UnkPos* pos) {
    const u32* excludeIds = NULL;
    BOOL result;

    if (self->unk_0x230 & 7) {
        excludeIds = lbl_8053F9E0;
    }
    result = TRUE;
    if (!fn_802265DC(pos, layer, 0) &&
        !UnkStruct_804CB8B0_check(fn_8020D58C(), layer, pos, self->unk_0x198, excludeIds)) {
        result = FALSE;
    }
    return result;
}
