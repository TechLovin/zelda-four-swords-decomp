// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_801F320C {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ s32 unk_0x04;
} UnkStruct_801F320C;

s32 fn_8023DE58(s32 player);

static inline s32 UnkStruct_801F320C_getUnk4(UnkStruct_801F320C* self) {
    return self->unk_0x04;
}

static inline BOOL isPlayerUnk4(s32 player, s32 value) {
    return fn_8023DE58(player) == value;
}

/* same check as fn_801F329C */
static inline u8 UnkStruct_801F320C_isShared(UnkStruct_801F320C* self, s32 player) {
    u8 result = FALSE;
    if (fn_8023DE58(player) < 8 && self->unk_0x04 == 8) {
        result = TRUE;
    }
    return result;
}

BOOL fn_801F320C(UnkStruct_801F320C* self, s32 player) {
    s32 current = self->unk_0x04;
    BOOL result = FALSE;
    if (fn_8023DE58(player) == current || UnkStruct_801F320C_isShared(self, player)) {
        result = TRUE;
    }
    return result;
}
