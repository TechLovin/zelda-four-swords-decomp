// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    Vec3f() {}
    Vec3f(f32 x_, f32 y_, f32 z_) {
        x = x_;
        y = y_;
        z = z_;
    }

    f32 x;
    f32 y;
    f32 z;
};

struct SinCosEntry {
    f32 sin;
    f32 cos;
};

struct UnkActor_801BE6C4 {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0xB0 - 0x18];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x248 - 0xB4];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 mTimer;
    /* 0x254 */ u8 unk_0x254[0x2A8 - 0x254];
    /* 0x2A8 */ s16 mAngle;
    /* 0x2AA */ u16 unk_0x2AA;
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053ECA0;     /* 1.0f */
extern const f32 lbl_8053ECA4;     /* -15.0f */
extern const f32 lbl_8053ECA8;     /* 6.0f */
extern const f32 lbl_8053ECAC;     /* 10.0f */

void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801BE86C(UnkActor_801BE6C4* self);
s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801F0E34(UnkActor_801BE6C4* actor, u32 soundId, s32 arg2);
void fn_801BE6C4(UnkActor_801BE6C4* self, s32 state);
}

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 getCos(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

void fn_801BE6C4(UnkActor_801BE6C4* self, s32 state) {
    switch (state) {
    case 0:
        self->mTimer = fn_801CD664(1) + 90;
        break;
    case 2: {
        Vec3f pos(lbl_8053ECAC * getSin(self->mAngle) + self->mPos.x,
                  lbl_8053ECA4 + (lbl_8053ECA8 * getCos(self->mAngle) + self->mPos.y), self->mPos.z);
        BOOL inFront = FALSE;

        if (pos.y >= lbl_8053ECA4 + self->mPos.y) {
            inFront = TRUE;
        }
        fn_8013CC50(self->mLayer, &pos, 0x1C, 0, inFront, NULL, NULL, 1, lbl_8053ECA0);
        fn_8013CC50(self->mLayer, &pos, 0x1D, 0, inFront, NULL, NULL, 1, lbl_8053ECA0);
        fn_801F0E34(self, 0x30062, 0);
        self->unk_0x2AA = 60;
        break;
    }
    case 3:
        self->mTimer = fn_801CD664(1) + 90;
        fn_801BE86C(self);
        fn_801F0E34(self, 0x30063, 0);
        break;
    }

    self->unk_0x24C = 0;
    self->mState = state;
    if (self->unk_0x2AA != 0) {
        self->unk_0xB0 = 0x40002;
    } else {
        self->unk_0xB0 = 0x40004;
    }
}
