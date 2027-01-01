// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on

struct TVec3f {
    TVec3f(const TVec3f& other) {
        __vec2x32float__ xy = *(const __vec2x32float__*)&other.x;
        f32 otherZ = other.z;

        z = otherZ;
        *(__vec2x32float__*)&x = xy;
    }

    void operator+=(const TVec3f& other) {
        *(__vec2x32float__*)&x = *(__vec2x32float__*)&x + *(const __vec2x32float__*)&other.x;
        z += other.z;
    }

    f32 x;
    f32 y;
    f32 z;
}; // size 0xC

struct SinCosEntry {
    f32 sin;
    f32 cos;
};

struct UnkAnim {
    /* 0x00 */ u8 unk_0x00[0x70];
}; // size unknown

struct UnkStruct_801EB950 {
    /* 0x00 */ u8 unk_0x00[0x58];
}; // constructed by fn_801EB950, size unknown

struct JPABaseEmitter;

struct Actor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ TVec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ TVec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x3C - 0x30];
    /* 0x03C */ TVec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x198 - 0x48];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ s32 mState;
    /* 0x234 */ u8 mAlpha;
    /* 0x235 */ u8 unk_0x235[0x238 - 0x235];
    /* 0x238 */ UnkAnim mAnim;
    /* 0x2A8 */ UnkStruct_801EB950 unk_0x2A8;
    /* 0x300 */ u8 unk_0x300[0x308 - 0x300];
    /* 0x308 */ TVec3f unk_0x308; // starting position
    /* 0x314 */ JPABaseEmitter* unk_0x314;
    /* 0x318 */ JPABaseEmitter* unk_0x318;
};

struct UnkClass_8011921C {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ s32 mFrame;
};

struct UnkStruct_8053AB10_24 {
    /* 0x000 */ u8 unk_0x000[0x7F4];
    /* 0x7F4 */ u8 unk_0x7F4;
    /* 0x7F5 */ u8 unk_0x7F5;
    /* 0x7F6 */ u8 unk_0x7F6;
    /* 0x7F8 */ s32 unk_0x7F8;
    /* 0x7FC */ f32 unk_0x7FC;
    /* 0x800 */ f32 unk_0x800;
    /* 0x804 */ f32 unk_0x804;
};

struct UnkStruct_8053AB10_30 {
    /* 0x000 */ u8 unk_0x000[0x284];
    /* 0x284 */ u8 unk_0x284;
    /* 0x285 */ u8 unk_0x285[0x28C - 0x285];
    /* 0x28C */ f32 unk_0x28C;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkStruct_8053AB10_24* unk_0x24;
    /* 0x28 */ u8 unk_0x28[0x30 - 0x28];
    /* 0x30 */ UnkStruct_8053AB10_30* unk_0x30;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern SinCosEntry lbl_8052EBC0[]; // JMath sin/cos table, 2048 entries
extern s16 lbl_8053AA88;           // angle of the floating motion
extern s8 lbl_8053AA8A;            // guard of lbl_8053AA88
extern const f32 lbl_8053C6D0;     // 0.0f
extern const f32 lbl_8053C704;     // 20.0f
extern const f32 lbl_8053C710;     // 24.0f
extern const f32 lbl_8053C714;     // 0.4f
extern const f32 lbl_8053C718;     // 0.002f
extern const f32 lbl_8053C71C;     // -0.01f
extern const f32 lbl_8053C720;     // 48.0f
extern const f32 lbl_8053C724;     // 4.0f
extern const f32 lbl_8053C734;     // 0.05f

void fn_8010DF78(Actor* self);
s32 fn_80115A7C(Actor* self);
void fn_801183BC(UnkClass_8011921C* self);
UnkClass_8011921C* fn_8011921C(void); // returns a lazily constructed singleton
u8 fn_8013CB44(JPABaseEmitter* emitter, const TVec3f* pos, s32 layer, s32 priority, u8 checkHeight);
s32 fn_801CD950(f32* value, f32 target, f32 step);
void fn_801D1C18(UnkAnim* anim);
void fn_801EB418(UnkStruct_801EB950* self, const TVec3f* pos);
u8 fn_801EB648(UnkStruct_801EB950* self);
void fn_801F0E34(Actor* actor, u32 soundId, s32 arg2);
void fn_8022FE80(s32 player, s32 layer, s32 id, u8 arg3, u8 arg4);
u8 fn_8030C210(UnkStruct_8053AB10_24* self, TVec3f* pos);
u8 fn_803865B8(s32 player);
u8 fn_80388EEC(s32 player);
}

static inline f32 getSin(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline void setUnk28C(UnkStruct_8053AB10_30* self, f32 value) {
    if (self->unk_0x284 == 0) {
        self->unk_0x284 = 1;
        self->unk_0x28C = value;
    }
}

static inline void requestUnk7F8(UnkStruct_8053AB10_24* camera, s32 value, const TVec3f& target) {
    TVec3f pos(target);

    if (camera->unk_0x7F5 == 0) {
        camera->unk_0x7F4 = 1;
        camera->unk_0x7F8 = value;
        camera->unk_0x7FC = pos.x;
        camera->unk_0x800 = pos.y;
        camera->unk_0x804 = pos.z;
        camera->unk_0x7F6 = 0;
    }
}

static inline void Actor_float(Actor* self) {
    if (!lbl_8053AA8A) {
        lbl_8053AA88 = 0;
        lbl_8053AA8A = 1;
    }
    self->mPos.z = lbl_8053C724 * getSin(lbl_8053AA88) + lbl_8053C704;
    lbl_8053AA88 += 500;
}

static inline void Actor_moveEmitters(Actor* self) {
    if (self->unk_0x314 != 0) {
        fn_8013CB44(self->unk_0x314, &self->mPos, 1, 1, 1);
    }
    if (self->unk_0x318 != 0) {
        fn_8013CB44(self->unk_0x318, &self->mPos, 1, 1, 1);
    }
}

#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8011661C(Actor* self) {
    fn_8010DF78(self);

    if (self->mState >= 2 && self->mState <= 10) {
        setUnk28C(lbl_8053AB10->unk_0x30, lbl_8053C734);
        fn_8030C210(lbl_8053AB10->unk_0x24, &self->mPos);
        requestUnk7F8(lbl_8053AB10->unk_0x24, 4, self->mPos);
    }

    switch (self->mState) {
        case 0:
        case 1:
        case 2:
        case 5:
        case 9:
        case 11:
            break;
        case 3:
            if (self->unk_0x024.y - self->mPos.y <= lbl_8053C710) {
                fn_801CD950(&self->mVelocity.y, lbl_8053C714, lbl_8053C718);
            } else {
                fn_801CD950(&self->mVelocity.y, lbl_8053C6D0, lbl_8053C71C);
            }
            if (self->mPos.y - self->unk_0x024.y >= lbl_8053C720) {
                fn_801183BC(fn_8011921C());
            }
            fn_80115A7C(self);
            break;
        case 4:
            fn_80115A7C(self);
            break;
        case 6:
            if (self->mAlpha < 0xFE) {
                self->mAlpha += 5;
                if (self->mAlpha >= 0xFE) {
                    self->mAlpha = 0xFE;
                }
            }
            Actor_float(self);
            Actor_moveEmitters(self);
            break;
        case 7:
            Actor_float(self);
            Actor_moveEmitters(self);
            break;
        case 8:
            if (self->mAlpha > 0) {
                self->mAlpha -= 5;
                if (self->mAlpha <= 0) {
                    self->mAlpha = 0;
                }
            }
            break;
        case 10:
            switch (fn_8011921C()->mFrame) {
                case 0x889:
                case 0x8AC:
                case 0x8CA:
                    fn_801F0E34(self, 0x4006B, 0);
                    break;
            }
            fn_8022FE80(0, self->mLayer, self->mId, 1, 0);
            if (fn_803865B8(0)) {
                fn_80388EEC(0);
                fn_801183BC(fn_8011921C());
            }
            break;
    }

    self->mPos += self->mVelocity;
    if (self->mState <= 6) {
        self->unk_0x308.x = self->mPos.x;
        self->unk_0x308.y = self->mPos.y;
        self->unk_0x308.z = self->mPos.z;
    }
    fn_801EB418(&self->unk_0x2A8, &self->unk_0x308);
    if (fn_801EB648(&self->unk_0x2A8)) {
        fn_801F0E34(self, 0x40051, 0);
    }
    fn_801D1C18(&self->mAnim);
}
#pragma cplusplus reset
