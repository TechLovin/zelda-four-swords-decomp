// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkAnim {
    /* 0x00 */ s32 mAnim;
    /* 0x04 */ s32 mPrevAnim;
    /* 0x08 */ s32 mFrame;
    /* 0x0C */ s8 mDirection;
    /* 0x0D */ u8 mIndex;
    /* 0x10 */ s32 mTimer;
    /* 0x14 */ u32 mFlags;
} UnkAnim; // size: 0x18

struct UnkActor;

typedef struct UnkActorRect {
    /* 0x00 */ struct UnkActor* unk_0x00;
    /* 0x04 */ f32 unk_0x04[4];
    /* 0x14 */ s32 unk_0x14;
} UnkActorRect; // size: 0x18

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0x98];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 pad_0x09C[0x230 - 0x9C];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 pad_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 pad_0x250[0x340 - 0x250];
    /* 0x340 */ UnkAnim unk_0x340;
    /* 0x358 */ u8 pad_0x358[0x528 - 0x358];
    /* 0x528 */ UnkActorRect unk_0x528;
} UnkActor;

void fn_800FE8C0(UnkAnim* self);
void fn_80216A8C(UnkActorRect* self);

void fn_801C2E70(UnkActor* self) {
    self->unk_0x340.mDirection = self->unk_0x098;
    if ((self->unk_0x248 != 0x13 || self->unk_0x24C <= 1) && !(self->unk_0x230 & 0x80000)) {
        fn_800FE8C0(&self->unk_0x340);
    }
    fn_80216A8C(&self->unk_0x528);
}
