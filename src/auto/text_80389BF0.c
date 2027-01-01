// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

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
    /* 0x25 */ u8 unk_0x25[0x28 - 0x25];
    /* 0x28 */ u16 unk_0x28; /* flags */
} UnkStruct_80390B64;

typedef struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x114];
    /* 0x114 */ UnkStruct_80390B64* unk_0x114[4];
} UnkStruct_8053AD78;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AD78* lbl_8053AD78;

s32 fn_8022F340(s32 index);
u8 fn_80303750(s32 player);
s32 fn_80390E40(UnkStruct_80390B64* self, s32 arg1, u8 arg2);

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

static inline void setState(s32 index, u8 state) {
    lbl_8053AD78->unk_0x114[remapIndex(index)]->unk_0x24 = state;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" bool fn_80389BF0(s32 player, s32 id) {
    s32 index = remapIndex(player);

    if (getState(index) == 0 && !fn_80303750(index)) {
        fn_80390E40(lbl_8053AD78->unk_0x114[index], id, 0);
        setState(index, 1);
        lbl_8053AD78->unk_0x114[index]->unk_0x28 |= 0x1000;
        lbl_8053AD78->unk_0x114[index]->unk_0x28 |= 0x80;
        lbl_8053AD78->unk_0x114[index]->unk_0x28 |= 0x20;
        return true;
    }
    return false;
}
#pragma cplusplus reset
