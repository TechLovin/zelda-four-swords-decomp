// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor_801B9378 {
    /* 0x000 */ u8 unk_0x000[0x54];
    /* 0x054 */ f32 unk_0x54;
    /* 0x058 */ f32 unk_0x58;
    /* 0x05C */ f32 unk_0x5C;
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x070[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u8 unk_0x094[0xB0 - 0x94];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ s32 unk_0x2A8;
} UnkActor_801B9378;

extern const AnimFrame* lbl_8053A120[2];
extern const f32 lbl_8053EB5C;
extern const f32 lbl_8053EB68;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor_801B9378* self);
void fn_801D1D60(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);

void fn_801B9378(UnkActor_801B9378* self) {
    fn_801D0ED0(self);
    if (self->unk_0x90 & 1) {
        u32 kind;

        self->unk_0x230 |= 0x2000;
        kind = (self->unk_0x90 >> 1) & 7;
        if (kind >= 1 && kind <= 4) {
            self->unk_0x230 |= 0x4000;
            self->unk_0x2A8 = kind - 1;
        }
    }
    if (self->unk_0x230 & 0x2000) {
        self->unk_0x54 = lbl_8053EB68;
        self->unk_0x58 = lbl_8053EB68;
        self->unk_0x5C = lbl_8053EB68;
        self->unk_0x60 *= lbl_8053EB68;
        self->unk_0x64 *= lbl_8053EB68;
        self->unk_0x68 *= lbl_8053EB68;
        self->unk_0x6C *= lbl_8053EB68;
        self->unk_0x80 = self->unk_0x60;
        self->unk_0x84 = self->unk_0x64;
        self->unk_0x88 = self->unk_0x68;
        self->unk_0x8C = self->unk_0x6C;
    } else {
        self->unk_0x108 = 1;
    }
    self->unk_0x244 = self->unk_0x108;
    self->unk_0xB0 = 0x4130B;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = fn_801CD664(16) + 30;
    self->unk_0x254 = lbl_8053EB5C;
    self->unk_0x258 = lbl_8053EB5C;
    fn_801D2608(&self->mAnim, lbl_8053A120, 2);
    fn_801D22DC(&self->mAnim, 0, 2, 0);
    fn_801D1D60(&self->mAnim);
}
