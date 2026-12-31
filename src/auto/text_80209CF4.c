/* Functions from 0x80209CF4 to 0x80209D54, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f; // size 0x8

typedef struct UnkStruct_80209CF4 {
    /* 0x000 */ u8 unk_0x0[0x230];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x2AC - 0x234];
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ u8 unk_0x2B0;
    /* 0x2B1 */ u8 unk_0x2B1[0x2C8 - 0x2B1];
    /* 0x2C8 */ Vec2f unk_0x2C8;
} UnkStruct_80209CF4;

static inline BOOL checkFlag(const UnkStruct_80209CF4* self, u32 flag) {
    return (self->mFlags & flag) != 0;
}

static inline void setFlag(UnkStruct_80209CF4* self, u32 flag) {
    self->mFlags |= flag;
}

void fn_80209CF4(UnkStruct_80209CF4* __restrict self, const Vec2f* __restrict vec) {
    if (checkFlag(self, 0x2000)) {
        return;
    }
    setFlag(self, 0x8000);
    self->unk_0x2C8.x = vec->x;
    self->unk_0x2C8.y = vec->y;
}

void fn_80209D20(UnkStruct_80209CF4* __restrict self, s32 arg1, u8 arg2) {
    if (!(self->mFlags & 0x2000)) {
        self->mFlags |= 0x4000;
        self->unk_0x2AC = arg1;
        self->unk_0x2B0 = arg2;
    }
}

void fn_80209D44(UnkStruct_80209CF4* self) {
    self->mFlags |= 0x2000;
}

