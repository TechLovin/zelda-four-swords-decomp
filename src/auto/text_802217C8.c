// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor_802217C8 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ f32 mPosX;
    /* 0x010 */ f32 mPosY;
    /* 0x014 */ u8 unk_0x014[0x60 - 0x14];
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
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x194 - 0x10C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ u8 unk_0x248[0x270 - 0x248];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u8 unk_0x2AC;
    /* 0x2AD */ u8 unk_0x2AD;
    /* 0x2B0 */ f32 unk_0x2B0; /* initial position */
    /* 0x2B4 */ f32 unk_0x2B4;
} UnkActor_802217C8;

extern const AnimFrame* lbl_804A6990[28];
extern const f32 lbl_8053FE74;
extern const f32 lbl_8053FE84;
extern const f32 lbl_8053FE94;
extern const f32 lbl_8053FE98;

void fn_801D0ED0(UnkActor_802217C8* self);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);

void fn_802217C8(UnkActor_802217C8* self) {
    fn_801D0ED0(self);
    self->unk_0x2A8 = (self->mParams >> 4) & 3;
    self->unk_0x2AC = (self->mParams >> 8) & 3;
    self->unk_0x2AD = (self->mParams >> 12) & 0xFF;
    self->unk_0x80 = lbl_8053FE94;
    self->unk_0x84 = lbl_8053FE94;
    self->unk_0x88 = lbl_8053FE98;
    self->unk_0x8C = lbl_8053FE98;
    self->unk_0x60 = lbl_8053FE74;
    self->unk_0x64 = lbl_8053FE74;
    self->unk_0x68 = lbl_8053FE84;
    self->unk_0x6C = lbl_8053FE84;
    self->unk_0x70 = self->unk_0x60;
    self->unk_0x74 = self->unk_0x64;
    self->unk_0x78 = self->unk_0x68;
    self->unk_0x7C = self->unk_0x6C;
    self->unk_0x60 = lbl_8053FE94;
    self->unk_0x64 = lbl_8053FE94;
    self->unk_0x68 = lbl_8053FE98;
    self->unk_0x6C = lbl_8053FE98;
    self->unk_0xB0 = 0;
    self->unk_0x230 |= 0x300;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x194 = 1;
    self->unk_0x2B0 = self->mPosX;
    self->unk_0x2B4 = self->mPosY;
    fn_801D2608(&self->mAnim, lbl_804A6990, 28);
}
