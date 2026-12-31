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

typedef struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0x114];
    /* 0x114 */ void* unk_0x114[4];
} UnkStruct_8053AD78;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AD78* lbl_8053AD78;

s32 fn_8022F340(s32 index);
s32 fn_80390850(void* self);

static inline u8 isRemapMode7F(UnkStruct_8053AAF8* self) {
    u8 result = FALSE;

    if (self->unk_0x4C == UNK_MODE_7) {
        result = TRUE;
    } else if (self->unk_0x4C == UNK_MODE_8) {
        result = TRUE;
    } else if (self->unk_0x4C == UNK_MODE_9) {
        result = TRUE;
    } else if (self->unk_0x4C == UNK_MODE_16) {
        result = TRUE;
    } else if (self->unk_0x4C == UNK_MODE_A) {
        result = TRUE;
    } else if (self->unk_0x4C == UNK_MODE_B) {
        result = TRUE;
    }
    return result;
}

static inline s32 getMode(UnkStruct_8053AAF8* self) {
    return *(u32*)&self->unk_0x4C;
}

static inline u8 isRemapMode(UnkStruct_8053AAF8* self) {
    u8 result = FALSE;

    if (getMode(self) == UNK_MODE_7 || getMode(self) == UNK_MODE_8 || getMode(self) == UNK_MODE_9 ||
        getMode(self) == UNK_MODE_16 || getMode(self) == UNK_MODE_A || getMode(self) == UNK_MODE_B ||
        getMode(self) == UNK_MODE_C) {
        result = TRUE;
    }
    return result;
}

static inline u8 isRemapped(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return isRemapMode7F(lbl_8053AAF8) != 0;
    }
    return isRemapMode(lbl_8053AAF8) != 0;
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

s32 fn_8037E9F4(s32 index) {
    return fn_80390850(lbl_8053AD78->unk_0x114[remapIndex(index)]);
}
