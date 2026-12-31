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
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
} UnkActor;

extern const f32 lbl_8053FCD4;

u8 fn_80219E04(UnkActor* self);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

static inline s8 getEffectArg4(UnkActor* self) {
    s8 arg4 = 0;

    if (fn_80219E04(self)) {
        arg4 = -6;
    }
    return arg4;
}

void fn_8021B668(UnkActor* self) {
    s8 arg4 = 0;
    s32 layer = self->mLayer;

    if (fn_80219E04(self)) {
        arg4 = -6;
    }
    fn_8013CC50(layer, &self->mPos, 0x343, 0, arg4, NULL, NULL, 1, lbl_8053FCD4);
}
