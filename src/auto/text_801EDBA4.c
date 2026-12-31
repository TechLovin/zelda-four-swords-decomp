// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_801EDBA4_280 {
    /* 0x000 */ u8 unk_0x000[0x10C];
    /* 0x10C */ u8 unk_0x10C[4]; // type unknown, only its address is used
} UnkStruct_801EDBA4_280;

typedef struct UnkActor_801EDBA4 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 unk_0x24C[0x280 - 0x24C];
    /* 0x280 */ UnkStruct_801EDBA4_280* unk_0x280;
} UnkActor_801EDBA4;

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_801EDC0C(UnkActor_801EDBA4* self, void* arg1);

void fn_801EDBA4(UnkActor_801EDBA4* self) {
    Vec3f pos;

    if (self->unk_0x248 != 0x17) {
        Vec3f_copy(&pos, &self->mPos);
        fn_801EDC0C(self, self->unk_0x280->unk_0x10C);
        self->mPos.x = pos.x;
        self->mPos.y = pos.y;
        self->mPos.z = pos.z;
    }
}
#pragma scheduling reset
