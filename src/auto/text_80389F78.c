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

#pragma cplusplus on
struct Vec3f {
    Vec3f(const Vec3f& other) { copy(other); }

    Vec3f& operator=(const Vec3f& other) {
        copy(other);
        return *this;
    }

    void copy(const Vec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        *(__vec2x32float__*)&x = xy;
        z = otherZ;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkStruct_80390B64 {
    void setPos(Vec3f pos) {
        mPos = pos;
        unk_0x30 = -1;
    }

    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ u8 unk_0x24; /* state */
    /* 0x25 */ u8 unk_0x25[0x28 - 0x25];
    /* 0x28 */ u16 unk_0x28; /* flags */
    /* 0x2A */ u8 unk_0x2A[0x30 - 0x2A];
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ u8 unk_0x34[0x50 - 0x34];
    /* 0x50 */ Vec3f mPos;
};

struct UnkStruct_8053AD78 {
    /* 0x000 */ u8 unk_0x000[0xF8];
    /* 0x0F8 */ s32 unk_0x0F8;    /* number of entries in unk_0x0FC */
    /* 0x0FC */ s32 unk_0x0FC[6]; /* indices of active messages; length inferred from the gap */
    /* 0x114 */ UnkStruct_80390B64* unk_0x114[4];
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AD78* lbl_8053AD78;
extern void* lbl_8053AF80;

s32 fn_8022F340(s32 index);
s32 fn_80390E40(UnkStruct_80390B64* self, s32 arg1, u8 arg2);
void fn_80458880(void* self, u32 arg1, s8 arg2);
}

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

