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
    s32 mLayer;
    u8 unk_0x008[0xC - 0x8];
    Vec3f mPos;
} UnkActor;

extern const f32 lbl_8053F5A8;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_801E62D4(UnkActor* self) {
    fn_8013CC50(self->mLayer, &self->mPos, 0x259, 0, 0, NULL, NULL, 1, lbl_8053F5A8);
}
