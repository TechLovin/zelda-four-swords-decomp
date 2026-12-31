// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_801EE508 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x100 - 0x18];
    /* 0x100 */ void* mEmitter1;
    /* 0x104 */ void* mEmitter2;
} UnkStruct_801EE508;

void fn_801CB71C(void** emitter, Vec3f* pos, s32 arg2, s32 arg3);

void fn_801EE508(UnkStruct_801EE508* self) {
    fn_801CB71C(&self->mEmitter1, &self->mPos, 0, -1);
    fn_801CB71C(&self->mEmitter2, &self->mPos, 0, 1);
}
