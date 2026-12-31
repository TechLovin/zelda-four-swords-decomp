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

/* Constructed by fn_80131AF0 */
typedef struct UnkActor_80131AF0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0xC - 0x4];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ f32 mPosZ;
    /* 0x018 */ u8 unk_0x18[0x60 - 0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0xB4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ u8 anim[0x38]; /* AnimPlayer */
    /* 0x268 */ s32 unk_0x268;
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ f32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ f32 unk_0x294;
    /* 0x298 */ f32 unk_0x298;
} UnkActor_80131AF0;

extern const AnimFrame* lbl_80539F48[1];
extern const f32 lbl_8053CCA0; /* 0.0f */
extern const f32 lbl_8053CCD8;
extern const f32 lbl_8053CCE8;
extern const f32 lbl_8053CCEC;

void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);

void fn_80131984(UnkActor_80131AF0* self) {
    self->unk_0x274 = (self->mParams >> 8) & 0xFF;
    self->unk_0x270 = (self->mParams >> 16) & 0xFF;
    self->unk_0x60 = lbl_8053CCE8;
    self->unk_0x64 = lbl_8053CCE8;
    self->unk_0x68 = lbl_8053CCD8;
    self->unk_0x6C = lbl_8053CCEC;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x80 = lbl_8053CCA0;
    self->unk_0x84 = lbl_8053CCA0;
    self->unk_0x88 = lbl_8053CCA0;
    self->unk_0x8C = lbl_8053CCA0;
    self->unk_0x108 = 0;
    self->unk_0xB0 = 0x50303;
    fn_801D2608((AnimPlayer*)self->anim, lbl_80539F48, 1);
    fn_801D22DC((AnimPlayer*)self->anim, 0, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053CCA0);
    self->unk_0x284 = self->mPosX;
    self->unk_0x288 = self->mPosY;
    self->unk_0x28C = self->mPosZ;
}
