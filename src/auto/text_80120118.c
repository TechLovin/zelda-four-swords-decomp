// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u8 anim[1]; /* AnimPlayer, size unknown */
} Actor;

extern const char* lbl_8049DF40[14];
extern const f32 lbl_8053C964;

void fn_801D2608(AnimPlayer* anim, const char** names, s32 count);
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);

void fn_80120118(Actor* self) {
    fn_801D2608((AnimPlayer*)self->anim, lbl_8049DF40, 14);
    fn_801D22DC((AnimPlayer*)self->anim, 7, 2, 0);
    fn_801D1F14((AnimPlayer*)self->anim, lbl_8053C964);
}
