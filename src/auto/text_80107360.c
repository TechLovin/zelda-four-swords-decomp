// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_80107360 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x26C - 0x18];
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 mState;
    /* 0x278 */ s32 mPrevState;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
} UnkActor_80107360;

typedef struct UnkEffect UnkEffect;

extern void* lbl_8053AAF8;
extern const f32 lbl_8053C2C0; /* 0.0f */
extern const f32 lbl_8053C2D4;
extern const f32 lbl_8053C308;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_80134DE4(void* self, s32 arg1, s32 arg2);
void fn_80230FD0(s32 index, s32 arg1);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void setState(UnkActor_80107360* self, s32 state) {
    self->mPrevState = self->mState;
    self->mState = state;

    switch (self->mState) {
    case 0:
    case 1:
        break;
    case 2:
        fn_80230FD0(self->unk_0x26C, 0x20035);
        break;
    case 3:
        break;
    }
    self->unk_0x284 = lbl_8053C2C0;
}

#pragma push
#pragma optimization_level 1
#pragma optimize_for_size on
BOOL fn_80107360(UnkActor_80107360* self) {
    Vec3f pos;

    if (self->mState != 2) {
        return FALSE;
    }

    self->mPos.y = self->unk_0x28C;
    Vec3f_copy(&pos, &self->mPos);
    pos.y -= lbl_8053C308;
    if (self->mLayer == 0) {
        fn_8013CC50(self->mLayer, &pos, 0x5A, 0, 1, NULL, NULL, 1, lbl_8053C2D4);
    }
    fn_80230FD0(self->unk_0x26C, 0x20036);
    fn_80134DE4(lbl_8053AAF8, 1, 0);
    setState(self, 3);
    return TRUE;
}
