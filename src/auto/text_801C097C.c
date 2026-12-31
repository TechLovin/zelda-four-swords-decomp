// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor_801C097C {
    /* 0x000 */ u8 unk_0x000[0x14];
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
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
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x194 - 0xB4];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x230 - 0x195];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x2A8 */ u8 unk_0x2A8[0x2B4 - 0x2A8];
    /* 0x2B4 */ u8 unk_0x2B4;
} UnkActor_801C097C;

extern const AnimFrame* lbl_8053A128[2];
extern const f32 lbl_8053ED30; /* 1.0f */
extern const f32 lbl_8053ED34;
extern const f32 lbl_8053ED58;
extern const f32 lbl_8053ED80;
extern const f32 lbl_8053ED84;
extern const f32 lbl_8053ED88;
extern const f32 lbl_8053ED8C;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor_801C097C* self);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);

void fn_801C097C(UnkActor_801C097C* self) {
    u8 count;

    fn_801D0ED0(self);
    count = self->unk_0x90;
    self->unk_0x2B4 = count > 4 ? count : 4;
    if (self->unk_0x90 >> 31) {
        self->unk_0x230 |= 0x4000;
    }
    self->unk_0x80 = lbl_8053ED30;
    self->unk_0x84 = lbl_8053ED30;
    self->unk_0x88 = lbl_8053ED80;
    self->unk_0x8C = lbl_8053ED80;
    self->unk_0x60 = lbl_8053ED84;
    self->unk_0x64 = lbl_8053ED88;
    self->unk_0x68 = lbl_8053ED8C;
    self->unk_0x6C = lbl_8053ED58;
    if (self->unk_0x230 & 0x4000) {
        self->unk_0x70 = lbl_8053ED30;
        self->unk_0x74 = lbl_8053ED30;
        self->unk_0x78 = lbl_8053ED80;
        self->unk_0x7C = lbl_8053ED80;
        self->unk_0xB0 = 0;
    } else {
        self->unk_0x70 = self->unk_0x60;
        self->unk_0x74 = self->unk_0x64;
        self->unk_0x78 = self->unk_0x68;
        self->unk_0x7C = self->unk_0x6C;
        self->unk_0xB0 = 0x50202;
    }
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x20;
    self->unk_0x194 = 1;
    self->unk_0x14 = lbl_8053ED30;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = fn_801CD664(55) + 6;
    self->unk_0x254 = lbl_8053ED34;
    self->unk_0x258 = lbl_8053ED34;
    fn_801D2608(&self->mAnim, lbl_8053A128, 2);
    fn_801D22DC(&self->mAnim, 0, 0, 0);
}
