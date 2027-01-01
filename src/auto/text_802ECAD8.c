// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }

    /* 0x0 */ u32 mId;
}; // size 0x4

class UnkSoundObject {
public:
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 vtable */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void startSound(const JAISoundID& id);
};

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct JPABaseEmitter {
    void becomeInvalidEmitter() {
        mFlags |= 1;
        mMaxFrame = 1;
    }

    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 mFlags;
};

struct UnkCamera {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ u8 unk_0x14[0xC];
    /* 0x20 */ f32 unk_0x20;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C;
};

struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xC9];
    /* 0xC9 */ u8 unk_0xC9;
};

struct UnkClass_802ECDA4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x88];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x19C];
    /* 0x230 */ UnkSoundObject* mSoundObject;
    /* 0x234 */ JPABaseEmitter* mEffect;
    /* 0x238 */ u8 unk_0x238[0x4];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 mTimer;
    /* 0x244 */ Vec3f mEffectPos;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805413F8; /* 0.0f */
extern const f32 lbl_805413FC;

void fn_80136798(UnkStruct_8053AAF8* self, s32 arg1, s32 arg2);
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
s32 fn_80230534(u8 arg0);
u8 fn_8023077C(void);
UnkScene* fn_802D6A9C(void);
void fn_802D9FF4(UnkScene* self, s32 arg1, s32 arg2);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802ECAD8(UnkClass_802ECDA4* self) {
    UnkCamera* camera = lbl_8053AB10->unk_0x24;
    self->mEffectPos.x = -camera->unk_0x10;
    self->mEffectPos.y = -camera->unk_0x20;
    self->mEffectPos.z = lbl_805413F8;
    fn_8013CB44(self->mEffect, &self->mEffectPos, 1, 1, 1);

    if (self->mTimer != 0) {
        self->mTimer--;
        if (self->mTimer == 0) {
            fn_80230534(0);
            u32 params = self->mParams;
            fn_802D9FF4(fn_802D6A9C(), (params >> 8) & 0xF, (params >> 12) & 0xF);
            fn_80136798(lbl_8053AAF8, 0xD, 0);
        }
    } else {
        if (lbl_8053AAF8->unk_0x4C != 0xB) {
            self->mSoundObject->startSound(0x50079);
        }

        if (self->unk_0x250 == 0 && fn_802D6A9C()->unk_0xC9) {
            self->unk_0x250 = 1;
            self->mEffect->becomeInvalidEmitter();
            self->mEffect = 0;

            if (self->unk_0x23C & 1) {
                self->mEffect = fn_8013CC50(self->mLayer, &self->mEffectPos, 0x3E9, 1, 1, 0, 0, 1, lbl_805413FC);
            } else if (self->unk_0x23C & 2) {
                self->mEffect = fn_8013CC50(self->mLayer, &self->mEffectPos, 0x3E8, 1, 1, 0, 0, 1, lbl_805413FC);
            } else if (self->unk_0x23C & 4) {
                self->mEffect = fn_8013CC50(self->mLayer, &self->mEffectPos, 0x3E7, 1, 1, 0, 0, 1, lbl_805413FC);
            } else {
                self->mEffect = fn_8013CC50(self->mLayer, &self->mEffectPos, 0x3EA, 1, 1, 0, 0, 1, lbl_805413FC);
            }

            self->mTimer = 100;
            fn_8023077C();
            self->mSoundObject->startSound(0x400B9);
        }
    }
}
#pragma cplusplus reset
