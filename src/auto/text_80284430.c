// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x0000 */ u8 unk_0x0[0x344];
    /* 0x0344 */ Vec3f unk_0x344;
    /* 0x0350 */ u8 unk_0x350[0x458 - 0x350];
    /* 0x0458 */ u8 unk_0x458;
    /* 0x0459 */ u8 unk_0x459[0x124D - 0x459];
    /* 0x124D */ u8 unk_0x124D;
} UnkActor;

extern const f32 lbl_80540360;
extern const f32 lbl_80540384;

void fn_8024F0E8(UnkActor* actor, s32 arg1);

void fn_80284430(UnkActor* actor) {
    actor->unk_0x124D = 1;
    actor->unk_0x458 = 0;
    actor->unk_0x344.x = lbl_80540360;
    actor->unk_0x344.y = lbl_80540360;
    actor->unk_0x344.z = lbl_80540384;
    fn_8024F0E8(actor, 0x2002F);
}
