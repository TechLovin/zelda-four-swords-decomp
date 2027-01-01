// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef enum UnkMode {
    UNK_MODE_7 = 7,
    UNK_MODE_8 = 8,
    UNK_MODE_9 = 9,
    UNK_MODE_A = 0xA,
    UNK_MODE_B = 0xB,
    UNK_MODE_C = 0xC,
    UNK_MODE_16 = 0x16
} UnkMode;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ UnkMode unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x2F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80390B64 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ u8 unk_0x24;
} UnkStruct_80390B64;

typedef struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x114];
    /* 0x114 */ UnkStruct_80390B64* unk_0x114[4];
} UnkStruct_8053AD78;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AD78* lbl_8053AD78;

s32 fn_8022CAF8(s32 player); /* mode of a player */
s32 fn_8022EA0C(s32 player); /* the player whose turn it is in this player's group */
s32 fn_8022F340(s32 index);
BOOL fn_8022FB1C(s32 index, s32 arg1);
u8 fn_8023061C(s32 index, s32 arg1);

#pragma cplusplus on
static inline bool isRemapMode7F(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B)
               ? true
               : false;
}

static inline bool isRemapMode(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B ||
            self->unk_0x4C == UNK_MODE_C)
               ? true
               : false;
}

static inline bool isRemapped(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return isRemapMode7F(lbl_8053AAF8);
    }
    return isRemapMode(lbl_8053AAF8);
}

static inline s32 remapIndex(s32 index) {
    if (isRemapped()) {
        s32 remapped = fn_8022F340(index);
        if (remapped >= 0 && remapped < 4) {
            return remapped;
        }
    }
    return index;
}

static inline UnkStruct_80390B64* getEntry(s32 index) {
    return lbl_8053AD78->unk_0x114[index];
}

static inline u8 getState(s32 index) {
    return getEntry(remapIndex(index))->unk_0x24;
}

static inline void setState(s32 index, u8 state) {
    getEntry(remapIndex(index))->unk_0x24 = state;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_803895EC(void* self, s32 player, s32 value, bool arg3, bool arg4) {
    s32 originalPlayer = player;
    player = remapIndex(player);

    for (s32 i = 0; i < 4; i++) {
        if (getState(i) == 9) {
            if (arg4) {
                if (i == player) {
                    fn_8022FB1C(originalPlayer, value);
                } else if (fn_8022CAF8(i) == 4) {
                    fn_8022FB1C(fn_8022EA0C(i), value);
                } else {
                    fn_8022FB1C(i, value);
                }
            }
            if (arg3) {
                fn_8023061C(i, 0);
            }
            setState(i, 0);
        }
    }
}
#pragma cplusplus reset
