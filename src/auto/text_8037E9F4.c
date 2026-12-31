// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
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

static inline s32 getMode(UnkStruct_8053AAF8* self) {
    return self->unk_0x4C;
}

static inline u8 isMode7F(UnkStruct_8053AAF8* self) {
    u8 result = FALSE;

    if (getMode(self) == 7 || getMode(self) == 8 || getMode(self) == 9 || getMode(self) == 0x16 ||
        getMode(self) == 0xA || getMode(self) == 0xB) {
        result = TRUE;
    }
    return result;
}

static inline u8 isMode(UnkStruct_8053AAF8* self) {
    u8 result = FALSE;

    if (getMode(self) == 7 || getMode(self) == 8 || getMode(self) == 9 || getMode(self) == 0x16 ||
        getMode(self) == 0xA || getMode(self) == 0xB || getMode(self) == 0xC) {
        result = TRUE;
    }
    return result;
}

static inline u8 isRemapped(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return isMode7F(lbl_8053AAF8) != 0;
    }
    return isMode(lbl_8053AAF8) != 0;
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
