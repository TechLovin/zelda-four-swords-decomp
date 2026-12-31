// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size = 0xC */

typedef struct Actor {
    /* 0x000 */ u8 unk_0x000[0x248];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mStateTimer;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0x4C];
    /* 0x2A0 */ f32 unk_0x2A0;
    /* 0x2A4 */ u8 unk_0x2A4[0x4];
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ s32 unk_0x2AC;
    /* 0x2B0 */ f32 unk_0x2B0;
    /* 0x2B4 */ u8 unk_0x2B4[0x8];
    /* 0x2BC */ Vec3f unk_0x2BC;
} Actor;

extern const f32 lbl_8053F2E0;

s32 fn_801D05F8(Actor* actor, Vec3f* pos, f32 range);
void fn_801DB9CC(Actor* actor);

void fn_801DB950(Actor* actor, s32 state) {
    switch (state) {
        case 1:
            actor->unk_0x250 = -1;
            actor->unk_0x2A0 = lbl_8053F2E0;
            actor->unk_0x2AC = 0;
            fn_801DB9CC(actor);
            actor->unk_0x2A8 = fn_801D05F8(actor, &actor->unk_0x2BC, actor->unk_0x2B0);
            break;
    }
    actor->mStateTimer = 0;
    actor->mState = state;
}
