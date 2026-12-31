// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor_801BA320 {
    /* 0x000 */ u8 unk_0x000[0x60];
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
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0x230 - 0x9C];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x270 - 0x25C];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor_801BA320;

extern const AnimFrame* lbl_804A3BB8[16];
extern const f32 lbl_8053EB7C;
extern const f32 lbl_8053EB94;
extern const f32 lbl_8053EB98;
extern const f32 lbl_8053EB9C;
extern const f32 lbl_8053EBA0;
extern const f32 lbl_8053EBA4;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor_801BA320* self);
void fn_801D1D60(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);

void fn_801BA320(UnkActor_801BA320* self) {
    fn_801D0ED0(self);
    if (self->unk_0x90 == 1) {
        self->unk_0x230 |= 0x4000;
    }
    self->unk_0x60 = lbl_8053EB94;
    self->unk_0x64 = lbl_8053EB98;
    self->unk_0x68 = lbl_8053EB9C;
    self->unk_0x6C = lbl_8053EB9C;
    self->unk_0x80 = lbl_8053EBA0;
    self->unk_0x84 = lbl_8053EBA0;
    self->unk_0x88 = lbl_8053EBA4;
    self->unk_0x8C = lbl_8053EBA4;
    self->unk_0x230 |= 0x80;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = fn_801CD664(61) + 60;
    self->unk_0x254 = lbl_8053EB7C;
    self->unk_0x258 = lbl_8053EB7C;
    fn_801D2608(&self->mAnim, lbl_804A3BB8, 16);
    fn_801D22DC(&self->mAnim, self->unk_0x98, 2, 0);
    fn_801D1D60(&self->mAnim);
}
