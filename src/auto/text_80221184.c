// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 unk_0x8; /* current animation */
    /* 0x0C */ u8 unk_0xC[0x38 - 0xC];
} AnimPlayer; /* size = 0x38 */

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x3C];
    /* 0x03C */ f32 unk_0x3C; // x, y
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ u8 unk_0x44[0x98 - 0x44];
    /* 0x098 */ s32 unk_0x98; // direction (0-3) from fn_801F681C
    /* 0x09C */ u8 unk_0x9C[0x270 - 0x9C];
    /* 0x270 */ AnimPlayer mAnim;
} UnkActor;

extern f32 lbl_80534C00[]; // atan table

extern const f32 lbl_8053FE7C; /* 32768.0f / 3.1415927f */

f32 fn_80093340(const f32* table, f32 y, f32 x); // atan2, in radians
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_801F681C(u16 angle); // direction (0-3) of an angle

static inline s32 atan2Angle(f32 y, f32 x) {
    f32 radians = fn_80093340(lbl_80534C00, y, x);
    return radians * lbl_8053FE7C;
}

void fn_80221184(UnkActor* self) {
    self->unk_0x98 = fn_801F681C(atan2Angle(self->unk_0x3C, self->unk_0x40) - 0x8000);
    fn_801D22DC(&self->mAnim, self->unk_0x98 + 12, 0, 0);
    fn_801F0E34(self, 0x400C2, 0);
}
