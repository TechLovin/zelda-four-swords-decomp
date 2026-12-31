// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x2C4 - 0x18];
    /* 0x2C4 */ void* mEmitter;
} UnkActor;

u8 fn_80219E04(UnkActor* self);
void fn_801CB71C(void** emitter, Vec3f* pos, s32 arg2, s32 arg3);

void fn_8021B548(UnkActor* self) {
    s8 arg3 = 0;

    if (fn_80219E04(self)) {
        arg3 = -6;
    }
    fn_801CB71C(&self->mEmitter, &self->mPos, 0, arg3);
}
