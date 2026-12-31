// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
struct UnkVec3 {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
};

struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 unk_0x8; /* current animation */
    /* 0x0C */ u8 unk_0xC[0x38 - 0xC];
}; // size 0x38

class UnkActor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();

    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ UnkVec3 mPos;
    /* 0x018 */ u8 unk_0x18[0x98 - 0x18];
    /* 0x098 */ s32 unk_0x98; // direction (0-3)
    /* 0x09C */ u8 unk_0x9C[0x24C - 0x9C];
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x270 - 0x250];
    /* 0x270 */ AnimPlayer mAnim;
};

extern "C" {
void* fn_801CB434(s32 arg0, UnkVec3* pos, u8 arg2); // spawns a rupee
s32 fn_801CD30C(s32 direction);                     // next direction when turning
void fn_801D22DC(AnimPlayer* anim, s32 index, s32 mode, s32 arg3);
}

/* Spins on the spot, then turns into a rupee */
extern "C" void fn_80221408(UnkActor* self) {
    if (self->mTimer >= 0xA0) {
        fn_801CB434(self->unk_0x4, &self->mPos, 0);
        self->unkVirtual_0x24();
    } else if (self->mTimer % 8 == 0) {
        self->unk_0x98 = fn_801CD30C(self->unk_0x98);
        fn_801D22DC(&self->mAnim, self->unk_0x98, 0, 0);
    }
}
#pragma cplusplus reset
