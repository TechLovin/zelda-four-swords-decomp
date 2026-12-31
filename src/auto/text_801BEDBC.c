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

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ u32 mFlags;
} UnkActor;

extern const f32 lbl_8053ED00;

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);

void fn_801BEDBC(UnkActor* self) {
    if (self->unk_0x11C != 0 && !(self->mFlags & 0x2000)) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x1E, 0, -1, NULL, NULL, 1, lbl_8053ED00);
        fn_8013CC50(self->mLayer, &self->mPos, 0x1F, 0, 0, NULL, NULL, 1, lbl_8053ED00);
        fn_801F0E34(self, 0x30061, 0);
        self->mFlags |= 0x2000;
    }
}
