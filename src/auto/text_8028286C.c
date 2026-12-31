/* Functions from 0x8028286C to 0x802828A8, found by decomp-toolkit. */
#include "common.h"

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f; // size 0xC

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x344];
    /* 0x344 */ Vec3f unk_0x344;
    /* 0x350 */ u8 unk_0x350[0x374 - 0x350];
    /* 0x374 */ Vec3f unk_0x374;
    /* 0x380 */ Vec3f unk_0x380;
    /* 0x38C */ u8 unk_0x38C[0x394 - 0x38C];
    /* 0x394 */ s32 unk_0x394;
    /* 0x398 */ u8 unk_0x398[0x458 - 0x398];
    /* 0x458 */ u8 unk_0x458;
    /* 0x459 */ u8 unk_0x459[0xCEA - 0x459];
    /* 0xCEA */ u8 unk_0xCEA;
} UnkActor;

extern const f32 lbl_80540360;
void fn_8028286C(UnkActor* self) {
    self->unk_0x344.x = self->unk_0x374.x;
    self->unk_0x344.y = self->unk_0x374.y;
    self->unk_0x344.z = self->unk_0x374.z;
    self->unk_0x380.x = lbl_80540360;
    self->unk_0x380.y = lbl_80540360;
    self->unk_0x380.z = lbl_80540360;
    self->unk_0x458 = 0;
    self->unk_0x394 = 0;
    self->unk_0xCEA = 0;
}
