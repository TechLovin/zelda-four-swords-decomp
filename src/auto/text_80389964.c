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
    /* 0x80 */ u8 unk_0x80[0x2];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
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

u8 fn_8022E438(s32 index, s32 otherIndex);
s32 fn_8022F340(s32 index);
u8 fn_8022FA80(s32 index);
u8 fn_802300EC(s32 index);
u8 fn_80230188(s32 index);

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

static inline u8 getState(s32 index) {
    return lbl_8053AD78->unk_0x114[remapIndex(index)]->unk_0x24;
}

/* whether every player other than `player` is ready (1) or absent (2) */
extern "C" bool fn_80389964(void* self, s32 player, u32 id, u32 flags) {
    u8 ready[4];

    for (s32 i = 0; i < 4; i++) {
        ready[i] = 0;
        if (i != player && (lbl_8053AAF8->unk_0x82 & (u8)(1 << i))) {
            if (!fn_8022FA80(i) && getState(i) == 0) {
                if ((flags & 4) || (flags & 2) || id == 0x265) {
                    if (fn_80230188(i)) {
                        ready[i] = 1;
                        for (s32 j = 0; j < 4; j++) {
                            if (fn_8022E438(i, j) && !fn_80230188(j)) {
                                ready[i] = 0;
                            }
                        }
                    }
                } else if (fn_802300EC(i)) {
                    ready[i] = 1;
                    for (s32 j = 0; j < 4; j++) {
                        if (fn_8022E438(i, j) && !fn_802300EC(j)) {
                            ready[i] = 0;
                        }
                    }
                }
            }
        } else {
            ready[i] = 2;
        }
    }

    if (ready[0] && ready[1] && ready[2] && ready[3]) {
        return true;
    }
    return false;
}
#pragma cplusplus reset
