// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct UnkEffect UnkEffect;

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3B4 - 0x14];
    /* 0x03B4 */ s32 unk_0x3B4; // layer
    /* 0x03B8 */ u8 unk_0x3B8[0x3FB - 0x3B8];
    /* 0x03FB */ u8 unk_0x3FB;
    /* 0x03FC */ u8 unk_0x3FC[0x458 - 0x3FC];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0x124D - 0x459];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

extern const f32 lbl_80540600;

void fn_8024F0E8(UnkActor* actor, s32 arg1);
UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);

void fn_802927B0(UnkActor* actor) {
    actor->unk_0x124D = 1;
    actor->unk_0x458 = 0;
    actor->unk_0x3FB = 0;
    fn_8024F0E8(actor, 0x20060);
    fn_8013CC50(actor->unk_0x3B4, &actor->mPos, 0x547, -1, 0, NULL, NULL, 1, lbl_80540600);
}
