// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimFrame AnimFrame;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x38];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x14];
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x18[0x80];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x9C[0x1AC];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x14];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor;

extern const AnimFrame* lbl_804A3A58[4];
extern const f32 lbl_8053EAFC; /* 0.0f */
extern const f32 lbl_8053EB18; /* 0.001f */

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor* self);
void fn_801D1D60(AnimPlayer* anim);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D2608(AnimPlayer* anim, const AnimFrame** anims, s32 count);

void fn_801B7D34(UnkActor* self) {
    fn_801D0ED0(self);
    if (self->unk_0x14 > lbl_8053EB18) {
        self->unk_0x248 = 3;
        self->unk_0x250 = -1;
    } else {
        self->unk_0x248 = 0;
        self->unk_0x250 = fn_801CD664(61) + 40;
    }
    self->unk_0x24C = 0;
    self->unk_0x254 = lbl_8053EAFC;
    self->unk_0x258 = lbl_8053EAFC;
    fn_801D2608(&self->mAnim, lbl_804A3A58, 4);
    fn_801D22DC(&self->mAnim, self->unk_0x98, 2, 0);
    fn_801D1D60(&self->mAnim);
}
