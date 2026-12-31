// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    void* vtable;
    void* unk_0x004;
    u8 unk_0x008[0xC - 0x8];
    Vec3f mPos;
} UnkActor;

extern const f32 lbl_8053F5A8;

UnkEffect* fn_8013CC50(void* self, Vec3f* pos, s32 id, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale);
