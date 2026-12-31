// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkEffect UnkEffect;

typedef struct UnkStruct_801E6234 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x2C8 - 0x18];
    /* 0x2C8 */ UnkEffect* mEmitter1;
    /* 0x2CC */ UnkEffect* mEmitter2;
} UnkStruct_801E6234;

extern const f32 lbl_8053F5A8;
extern const f32 lbl_8053F5AC; /* -40.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline void setVec3f(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_801E6234(UnkStruct_801E6234* self) {
    Vec3f pos;

    setVec3f(&pos, self->mPos.x, lbl_8053F5AC + self->mPos.y, self->mPos.z);
    self->mEmitter1 = fn_8013CC50(self->mLayer, &pos, 0x25C, 0, 0, NULL, NULL, 1, lbl_8053F5A8);
    self->mEmitter2 = fn_8013CC50(self->mLayer, &pos, 0x25D, 0, 0, NULL, NULL, 1, lbl_8053F5A8);
}
