// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x2C0 - 0x18];
    /* 0x2C0 */ UnkEffect* unk_0x2C0;
    /* 0x2C4 */ UnkEffect* unk_0x2C4;
} UnkActor;

extern const f32 lbl_8053F5A8;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_801E63D8(UnkActor* self) {
    self->unk_0x2C0 = fn_8013CC50(self->mLayer, &self->mPos, 0x25E, 0, 0, NULL, NULL, 1, lbl_8053F5A8);
    self->unk_0x2C4 = fn_8013CC50(self->mLayer, &self->mPos, 0x25F, 0, 0, NULL, NULL, 1, lbl_8053F5A8);
}
