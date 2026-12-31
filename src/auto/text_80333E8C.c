// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

extern const f32 lbl_80541F50; /* 0.5f */

#pragma cplusplus on
class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual bool unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual bool unkVirtual_0x4C(s32 layer, const Vec3f* pos);

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x11C - 0x48];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x234 - 0x11D];
    /* 0x234 */ s32 unk_0x234; /* distance left until the next sound */
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x244 - 0x23C];
    /* 0x244 */ s32 unk_0x244; /* frame counter */
};

extern "C" void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
extern "C" u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);

static inline f32 fabsf(f32 x) {
    return (f32)__fabs(x);
}

static inline s32 roundToInt(f32 x) {
    return (s32)(lbl_80541F50 + x);
}

static inline void Vec3f_add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80333E8C(UnkActor* self) {
    fn_801F2B7C(self, -100, -1, 1);
    if (!self->unkVirtual_0x34()) {
        Vec3f_add(&self->mPos, &self->mVelocity);
        if (self->unkVirtual_0x4C(self->mLayer, &self->mPos) || self->unk_0x244 > 600) {
            self->unk_0x11C = 0;
        }
        self->unk_0x234 -= (s32)(0.5f + (fabsf(self->mVelocity.x) + fabsf(self->mVelocity.y)));
        if (self->unk_0x234 <= 15) {
            self->unk_0x238 = 1;
            if (self->unk_0x234 <= 0) {
                self->unk_0x234 = 30;
                self->unk_0x238 = 0;
                fn_801F0E34(self, 0x30010, 0);
            }
        }
        self->unk_0x244++;
    }
}
#pragma cplusplus reset
