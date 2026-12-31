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
    /* 0x018 */ u8 unk_0x018[0x90 - 0x18];
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x114 - 0x94];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ u8 unk_0x118[0x240 - 0x118];
    /* 0x240 */ u8 unk_0x240;
} UnkActor;

extern const f32 lbl_8053EC90;

u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_801BD9D0(UnkActor* self) {
    self->unk_0x240 = fn_801F2B7C(self, self->unk_0x114, -1, 1);
    if (self->unk_0x090 == 0) {
        fn_8013CC50(self->mLayer, &self->mPos, 0x54D, 1, 1, NULL, NULL, 1, lbl_8053EC90);
    }
}
