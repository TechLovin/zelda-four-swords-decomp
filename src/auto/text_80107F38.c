// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

/* An animation is a list of these, ended by a negative frame. */
typedef struct AnimFrame {
    /* 0x0 */ s16 frame;
    /* 0x2 */ s16 duration;
} AnimFrame;

extern const AnimFrame* lbl_80539ED0[1];
extern const f32 lbl_8053C2C0; /* 0.0f */
extern const f32 lbl_8053C2F8;
extern const f32 lbl_8053C30C;
extern const f32 lbl_8053C310;

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on
/* Constructed by fn_80108168 */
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
    /* 0x34 */ virtual u8 unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38();
    /* 0x3C */ virtual int unkVirtual_0x3C();

    /* 0x004 */ u8 unk_0x004[0xC - 0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ f32 unk_0x070;
    /* 0x074 */ f32 unk_0x074;
    /* 0x078 */ f32 unk_0x078;
    /* 0x07C */ f32 unk_0x07C;
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0x0B0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ u8 anim[0x38]; /* AnimPlayer */
    /* 0x268 */ u8 unk_0x268;
    /* 0x269 */ u8 unk_0x269;
    /* 0x26A */ u8 unk_0x26A;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
    /* 0x290 */ f32 unk_0x290;
};

extern "C" {
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80107F38(UnkActor* self) {
    if ((self->mParams & 0xF) == 1) {
        self->unk_0x274 = 1;
    }
    self->unk_0x27C = (self->mParams >> 4) & 0xF;
    self->unk_0x280 = (self->mParams >> 8) & 0x1F;
    if (((self->mParams >> 16) & 1) == 1) {
        self->unk_0x26A = 1;
    } else {
        self->unk_0x26A = 0;
    }
    self->unk_0x060 = lbl_8053C30C;
    self->unk_0x064 = lbl_8053C30C;
    self->unk_0x068 = lbl_8053C2F8;
    self->unk_0x06C = lbl_8053C310;
    self->unk_0x070 = self->unk_0x060;
    self->unk_0x074 = self->unk_0x064;
    self->unk_0x078 = self->unk_0x068;
    self->unk_0x07C = self->unk_0x06C;
    self->unk_0x080 = lbl_8053C2C0;
    self->unk_0x084 = lbl_8053C2C0;
    self->unk_0x088 = lbl_8053C2C0;
    self->unk_0x08C = lbl_8053C2C0;
    self->unk_0x108 = 0;
    self->unk_0x0B0 = 0x50303;
    fn_801D2608((AnimPlayer*)self->anim, lbl_80539ED0, 1);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C2C0);
    self->unk_0x288 = self->mPosX;
    self->unk_0x28C = self->mPosY;
    self->unk_0x290 = self->mPosZ;
    if (self->unkVirtual_0x3C() && self->unkVirtual_0x34()) {
        self->unk_0x269 = 1;
    }
}
#pragma cplusplus reset
