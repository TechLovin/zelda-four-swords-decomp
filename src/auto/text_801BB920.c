// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec2_801BB920 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} UnkVec2_801BB920;

typedef struct UnkActor_801BB920 {
    /* 0x000 */ u8 pad_0x000[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 pad_0x048[0x248 - 0x48];
    /* 0x248 */ u32 mState;
    /* 0x24C */ u8 pad_0x24C[0x2B0 - 0x24C];
    /* 0x2B0 */ UnkVec2_801BB920 mTargetPos;
    /* 0x2B8 */ s32 mPlayer;
} UnkActor_801BB920;

extern const f32 lbl_8053EC08; /* 1.0f */
extern const f32 lbl_8053EC0C; /* 0.0f */
extern const f32 lbl_8053EC18;
extern const f32 lbl_8053EC1C;
extern const f32 lbl_8053EC20;
extern const f32 lbl_8053EC24;

/* velocity towards the given player, at most maxSpeed long */
void fn_801D00B4(UnkActor_801BB920* self, s32 player, f32 maxSpeed, UnkVec2_801BB920* out);
/* velocity towards the given position, at most maxSpeed long */
void fn_801D01A0(UnkActor_801BB920* self, UnkVec2_801BB920* target, UnkVec2_801BB920* out, f32 maxSpeed);
void fn_801CE4E8(UnkActor_801BB920* self);

void fn_801BB920(UnkActor_801BB920* self) {
    self->unk_0x3C = lbl_8053EC0C;
    self->unk_0x40 = lbl_8053EC0C;
    self->unk_0x44 = lbl_8053EC0C;
    switch (self->mState) {
        case 1:
        case 2:
            self->unk_0x44 = lbl_8053EC18;
            if (self->mPlayer >= 0) {
                UnkVec2_801BB920 velocity;

                fn_801D00B4(self, self->mPlayer, lbl_8053EC08, &velocity);
                self->unk_0x3C = velocity.x;
                self->unk_0x40 = velocity.y;
            }
            break;
        case 4:
            self->unk_0x44 = lbl_8053EC1C;
            break;
        case 5:
            self->unk_0x44 = lbl_8053EC20;
            break;
        case 6: {
            UnkVec2_801BB920 velocity;

            fn_801D01A0(self, &self->mTargetPos, &velocity, lbl_8053EC20);
            self->unk_0x3C = velocity.x;
            self->unk_0x40 = velocity.y;
            break;
        }
        case 7:
            self->unk_0x44 = lbl_8053EC1C;
            break;
        case 8:
            self->unk_0x44 = lbl_8053EC24;
            break;
        case 0:
        case 3:
        case 9:
            break;
        case 10:
            fn_801CE4E8(self);
            break;
    }
}
