// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef f32 Mtx[3][4];

typedef struct UnkObject_801EDC0C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x248 - 0x18];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ u8 unk_0x250[0x52C - 0x250];
    /* 0x52C */ Mtx unk_0x52C;
} UnkObject_801EDC0C;

extern const f32 lbl_8053F718; /* 1.0f */
extern const char lbl_80469D30[];

u8 fn_801CD2F8(s32 index);
void fn_801D6CEC(const Mtx mtx, Vec3f* offset);
void fn_801EDD0C(UnkObject_801EDC0C* self);
void fn_801F02BC(UnkObject_801EDC0C* self, const char* arg1, s32 arg2, f32 arg3, f32 arg4, s32 arg5, s32 arg6,
                 s32 arg7, s32 arg8);

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
