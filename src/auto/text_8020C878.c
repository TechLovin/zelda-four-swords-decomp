// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct AnimFrame;

struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
}; // size 0x38

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

// JGeometry::TBox2<f32>
struct TBox2 {
    bool contains(f32 left, f32 top, f32 right, f32 bottom) const {
        return left >= x0 && top >= y0 && right < x1 && bottom < y1;
    }

    /* 0x0 */ f32 x0;
    /* 0x4 */ f32 y0;
    /* 0x8 */ f32 x1;
    /* 0xC */ f32 y1;
}; // size 0x10

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ TBox2 unk_0xCC; // layers 0-7
    /* 0xDC */ TBox2 unk_0xDC; // layers 8 and up

    const TBox2& getLayerBox(int layer) const { return layer < 8 ? unk_0xCC : unk_0xDC; }
};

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
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual void unkVirtual_0x3C();
    /* 0x40 */ virtual void unkVirtual_0x40();
    /* 0x44 */ virtual void unkVirtual_0x44();
    /* 0x48 */ virtual void unkVirtual_0x48();
    /* 0x4C */ virtual u8 unkVirtual_0x4C(s32 layer, const Vec3f* pos);

    void setState(s32 state) {
        mState = state;
        unk_0x24C = 0;
    }

    // Whether the actor's box lies within the given box
    bool isInside(const TBox2& box) const {
        return box.contains(unk_0x080.x0 + mPos.x, unk_0x080.y0 + mPos.y, unk_0x080.x1 + mPos.x,
                            unk_0x080.y1 + mPos.y);
    }

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x80 - 0x18];
    /* 0x080 */ TBox2 unk_0x080;
    /* 0x090 */ u32 unk_0x090; // spawn parameters
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x194 - 0xB4];
    /* 0x194 */ bool unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ u32 unk_0x230; // flags
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; // countdown
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2AE - 0x2A8];
    /* 0x2AE */ u16 mAngle;
};

extern "C" {
extern const AnimFrame* lbl_8053A178[1];
extern const f32 lbl_8053F9F4;

s32 fn_801CD664(s32 max); // random integer in [0, max)
u8 fn_801CF144(UnkActor* self);
s32 fn_801CF720(UnkActor* self, s32 direction);
void fn_801D0ED0(UnkActor* self);
void fn_801D1D60(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801F3668(UnkActor* self);
u16 fn_801F6874(s32 direction); // direction to angle
UnkScene* fn_802D6A9C(void);
}

static inline s32 randomRange(s32 min, s32 max) {
    s32 value = fn_801CD664(max - min + 1) + min;

    return value;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8020C878(UnkActor* self) {
    fn_801D0ED0(self);
    if (self->unk_0x090 & 1) {
        self->unk_0x230 |= 0x2000;
    }
    self->unk_0x0B0 = 0x31101;
    if (self->mDirection == 3 && fn_801CF144(self)) {
        self->mDirection = fn_801CF720(self, 3);
    }
    self->mAngle = fn_801F6874(self->mDirection);
    self->unk_0x194 = 1;
    self->mState = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = randomRange(40, 100);
    self->unk_0x254 = lbl_8053F9F4;
    self->unk_0x258 = lbl_8053F9F4;
    fn_801D2608(&self->mAnim, lbl_8053A178, 1);
    fn_801D22DC(&self->mAnim, 0, 2, 0);
    fn_801D1D60(&self->mAnim);
    if (self->unk_0x230 & 0x2000) {
        if (self->unkVirtual_0x4C(self->mLayer, &self->mPos)) {
            fn_801F3668(self);
        } else if (!self->isInside(fn_802D6A9C()->getLayerBox(self->mLayer))) {
            fn_801F3668(self);
        }
    }
}
#pragma cplusplus reset
