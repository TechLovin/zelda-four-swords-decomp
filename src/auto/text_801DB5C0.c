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
    /* 0x254 */ u8 unk_0x254[0x54];
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ u32 unk_0x2AC;
    /* 0x2B0 */ f32 unk_0x2B0;
    /* 0x2B4 */ u8 unk_0x2B4[0x8];
    /* 0x2BC */ Vec3f unk_0x2BC;
    /* 0x2C8 */ u8 unk_0x2C8[0xC];
    /* 0x2D4 */ f32 unk_0x2D4;
    /* 0x2D8 */ f32 unk_0x2D8;
    /* 0x2DC */ s16 unk_0x2DC;
    /* 0x2DE */ s16 unk_0x2DE;
    /* 0x2E0 */ f32 unk_0x2E0;
} Actor;

extern const f32 lbl_8053F2E0;
extern const f32 lbl_8053F2F4;
extern const f32 lbl_8053F2F8;

s32 fn_801CD930(s16* value, s32 target, s32 step);
s32 fn_801CD950(f32* value, f32 target, f32 step);
s32 fn_801D05F8(Actor* actor, Vec3f* pos, f32 range);
void fn_801DB6C8(Actor* actor);
void fn_801DB950(Actor* actor, s32 state);

void fn_801DB5C0(Actor* actor) {
    s32 index;
    s32 step;

    switch (actor->mState) {
        case 0:
            if (actor->mStateTimer >= actor->unk_0x250) {
                fn_801DB950(actor, 1);
            }
            break;
        case 1:
            fn_801CD950(&actor->unk_0x2D4, actor->unk_0x2D8, lbl_8053F2E0);
            fn_801CD950(&actor->unk_0x2E0, lbl_8053F2F4, lbl_8053F2F8);
            if (actor->unk_0x2DE != 0x200) {
                step = 0x20;
                if (actor->unk_0x2DE > 0x200) {
                    step = 0x800;
                }
                fn_801CD930(&actor->unk_0x2DE, 0x200, step);
            }
            index = fn_801D05F8(actor, &actor->unk_0x2BC, actor->unk_0x2B0);
            if (index == -1) {
                actor->unk_0x2A8 = -1;
                actor->unk_0x2AC = 0;
            } else {
                actor->unk_0x2AC++;
                if (actor->unk_0x2A8 != index && actor->unk_0x2AC >= 90) {
                    actor->unk_0x2A8 = index;
                    actor->unk_0x2AC = 0;
                }
            }
            fn_801DB6C8(actor);
            break;
    }
}
