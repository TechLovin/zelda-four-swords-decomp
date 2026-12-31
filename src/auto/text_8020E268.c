// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_8020E268 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_8020E268;

typedef struct UnkActor_8020E268 {
    /* 0x000 */ u8 pad_0x000[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 pad_0x048[0x248 - 0x48];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ u8 pad_0x24C[0x2B8 - 0x24C];
    /* 0x2B8 */ s32 mPlayer;
} UnkActor_8020E268;

extern const f32 lbl_8053FA28;
extern const f32 lbl_8053FA2C; /* 0.0f */

/* velocity towards the given player, at most maxSpeed long */
void fn_801D00B4(UnkActor_8020E268* self, s32 player, f32 maxSpeed, UnkVec2_8020E268* out);

void fn_8020E268(UnkActor_8020E268* self) {
    UnkVec2_8020E268 velocity;

    self->unk_0x3C = lbl_8053FA2C;
    self->unk_0x40 = lbl_8053FA2C;
    self->unk_0x44 = lbl_8053FA2C;
    switch (self->unk_0x248) {
        case 1:
            if (self->mPlayer >= 0) {
                fn_801D00B4(self, self->mPlayer, lbl_8053FA28, &velocity);
                self->unk_0x3C = velocity.x;
                self->unk_0x40 = velocity.y;
            }
            break;
    }
}
