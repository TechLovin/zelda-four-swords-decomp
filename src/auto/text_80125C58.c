// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer AnimPlayer;

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x231];
    /* 0x231 */ u8 unk_0x231;
    /* 0x232 */ u8 unk_0x232[0x238 - 0x232];
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ u8 unk_0x23C[0x27C - 0x23C];
    /* 0x27C */ u8 anim[1]; /* AnimPlayer, size unknown */
} Actor;

extern const f32 lbl_8053CA70;

void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801D1F14(AnimPlayer* anim, f32 value);

void fn_80125C58(Actor* self, u8 arg1) {
    self->unk_0x231 = arg1;
    if (self->unk_0x231) {
        switch (self->unk_0x238) {
            case 1:
                fn_801D22DC((AnimPlayer*)self->anim, 0, 0, 0);
                break;
            case 0:
            default:
                fn_801D22DC((AnimPlayer*)self->anim, 1, 0, 0);
                break;
        }
        fn_801D1F14((AnimPlayer*)self->anim, lbl_8053CA70);
    }
}
