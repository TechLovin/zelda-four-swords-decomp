// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_801E61C4 {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x2C8 - 0x18];
    /* 0x2C8 */ void* mEmitter1;
    /* 0x2CC */ void* mEmitter2;
} UnkStruct_801E61C4;

extern const f32 lbl_8053F5AC; /* -40.0f */

void fn_801CB71C(void** emitter, Vec3f* pos, s32 arg2, s32 arg3);

static inline void setVec3f(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_801E61C4(UnkStruct_801E61C4* self) {
    Vec3f pos;

    setVec3f(&pos, self->mPos.x, lbl_8053F5AC + self->mPos.y, self->mPos.z);
    fn_801CB71C(&self->mEmitter1, &pos, 0, 0);
    fn_801CB71C(&self->mEmitter2, &pos, 0, 0);
}
