// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
}; // size 0xC

struct UnkScene {
    u8 getUnk131DF(s32 layer) const { return unk_0x131DF[layer]; }

    /* 0x00000 */ u8 unk_0x00000[0x131DF];
    /* 0x131DF */ u8 unk_0x131DF[0x10]; // by layer
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
};

struct UnkEffect;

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
    /* 0x4C */ virtual void unkVirtual_0x4C();
    /* 0x50 */ virtual void unkVirtual_0x50();
    /* 0x54 */ virtual void unkVirtual_0x54();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x3C - 0x18];
    /* 0x03C */ Vec3f mVelocity;
    /* 0x048 */ u8 unk_0x048[0x60 - 0x48];
    /* 0x060 */ f32 unk_0x060[4];
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x080[4];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ s16 unk_0x094;
    /* 0x096 */ u8 unk_0x096[0xB0 - 0x96];
    /* 0x0B0 */ u32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x11F - 0x10C];
    /* 0x11F */ u8 unk_0x11F;
    /* 0x120 */ u8 unk_0x120[0x230 - 0x120];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ f32 mScale;
    /* 0x278 */ f32 unk_0x278;
    /* 0x27C */ f32 unk_0x27C;
    /* 0x280 */ u8 unk_0x280;
    /* 0x281 */ u8 unk_0x281[0x290 - 0x281];
    /* 0x290 */ s32 unk_0x290;
    /* 0x294 */ UnkEffect* unk_0x294;
    /* 0x298 */ UnkEffect* unk_0x298;
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern s32 lbl_8049F760[9];
extern const f32 lbl_8053D128; // 0.0f
extern const f32 lbl_8053D130;
extern const f32 lbl_8053D138;
extern const f32 lbl_8053D144;
extern const f32 lbl_8053D16C;
extern const f32 lbl_8053D170;
extern const f32 lbl_8053D174;
extern const f32 lbl_8053D19C;
extern const f32 lbl_8053D1A0;

UnkScene* fn_802D6A9C(void);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8014CFBC(UnkActor* self) {
    self->unk_0x060[0] = lbl_8053D16C;
    self->unk_0x060[1] = lbl_8053D16C;
    self->unk_0x060[2] = lbl_8053D170;
    self->unk_0x060[3] = lbl_8053D170;
    self->unk_0x080[0] = lbl_8053D16C;
    self->unk_0x080[1] = lbl_8053D16C;
    self->unk_0x080[2] = lbl_8053D170;
    self->unk_0x080[3] = lbl_8053D170;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x260 = 0;
    self->unk_0x264 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x108 = 2;
    self->unk_0x26C = 0;
    self->unk_0x280 = 0;
    self->unk_0x27C = lbl_8053D130;
    self->unk_0x290 = 0;
    self->unk_0x294 = 0;
    self->unk_0x298 = 0;
    self->mScale = lbl_8053D130;
    self->unk_0x268 = -1;
    self->unk_0x0B0 = 0x53308;
    self->unk_0x270 = (self->mParams >> 8) & 1;
    self->mParams &= 0xFF;
    self->unk_0x094 = 0;
    self->unk_0x260 = -1;
    self->unk_0x278 = lbl_8053D128;

    switch (self->mParams) {
    case 10:
        self->unk_0x248 = 20;
        // fallthrough
    case 0:
    case 8: {
        self->unk_0x238 = 300;
        self->mState = 2;
        self->unk_0x0B0 = 0x73308;
        s32 layer = self->mLayer;
        if (fn_802D6A9C()->getUnk131DF(layer)) {
            self->mPos.y -= self->mPos.z;
            self->mPos.z = lbl_8053D128;
            self->mVelocity.z = lbl_8053D128;
        }
        if (self->mParams == 8) {
            self->unk_0x060[0] = lbl_8053D19C;
            self->unk_0x060[1] = lbl_8053D19C;
            self->unk_0x060[2] = lbl_8053D1A0;
            self->unk_0x060[3] = lbl_8053D1A0;
            self->mScale = lbl_8053D174;
        }
        if (self->unk_0x294 == 0) {
            self->unk_0x294 = fn_8013CC50(self->mLayer, &self->mPos, 0x66, 0, 0, 0, 0, 0, self->mScale);
        }
        if (self->unk_0x298 == 0) {
            self->unk_0x298 = fn_8013CC50(self->mLayer, &self->mPos, 0x67, 0, 0, 0, 0, 0, self->mScale);
        }
        break;
    }
    case 5:
    case 6:
    default:
        self->unk_0x240 = 50;
        // fallthrough
    case 3:
    case 9:
        self->unk_0x240 = 50;
        if (self->mParams == 9) {
            self->unk_0x060[0] = lbl_8053D19C;
            self->unk_0x060[1] = lbl_8053D19C;
            self->unk_0x060[2] = lbl_8053D1A0;
            self->unk_0x060[3] = lbl_8053D1A0;
            self->mScale = lbl_8053D174;
        }
        self->unk_0x0B0 = 0x73308;
        self->mState = 0;
        break;
    case 1:
        self->unk_0x060[0] = lbl_8053D128;
        self->unk_0x060[1] = lbl_8053D128;
        self->unk_0x060[2] = lbl_8053D128;
        self->unk_0x060[3] = lbl_8053D128;
        self->mScale = lbl_8053D128;
        self->unk_0x0B0 = 0;
        self->mState = 9;
        break;
    case 2:
        self->mScale = lbl_8053D128;
        // fallthrough
    case 4:
        if (lbl_8053AAF8->unk_0x7F == 0) {
            self->unk_0x11F = 1;
        }
        self->unk_0x060[0] = lbl_8053D138;
        self->unk_0x060[1] = lbl_8053D138;
        self->unk_0x060[2] = lbl_8053D144;
        self->unk_0x060[3] = lbl_8053D144;
        self->unk_0x0B0 = 0x53303;
        self->mState = 10;
        break;
    case 12:
        self->unkVirtual_0x54();
        break;
    case 7:
    case 11:
    case 13:
        self->unk_0x24C = 2;
        self->mScale = lbl_8053D130;
        if ((s32)self->mParams == 13) {
            self->mScale = lbl_8053D174;
            self->unk_0x27C = lbl_8053D174;
        }
        fn_801F0E34(self, 0x30001, 0);
        self->unk_0x234 = lbl_8049F760[self->unk_0x24C];
        self->mState = 4;
        break;
    }
}
#pragma cplusplus reset
