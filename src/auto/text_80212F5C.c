/* Functions from 0x80212F5C to 0x80212FF4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkVec_80212F5C {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} UnkVec_80212F5C;

typedef struct UnkActor_80212F5C {
    /* 0x000 */ u8 unk_0x0[0xC];
    /* 0x00C */ UnkVec_80212F5C unk_0xC; /* position */
    /* 0x018 */ u8 unk_0x18[0xC];
    /* 0x024 */ UnkVec_80212F5C unk_0x24; /* copy of the position */
    /* 0x030 */ u8 unk_0x30[0x24];
    /* 0x054 */ UnkVec_80212F5C unk_0x54; /* scale */
    /* 0x060 */ u8 unk_0x60[0x10];
    /* 0x070 */ f32 unk_0x70; /* scaled by x */
    /* 0x074 */ f32 unk_0x74; /* scaled by y */
    /* 0x078 */ f32 unk_0x78; /* scaled by x */
    /* 0x07C */ f32 unk_0x7C; /* scaled by y */
    /* 0x080 */ u8 unk_0x80[0x88];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x124];
    /* 0x230 */ u32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x10];
    /* 0x244 */ s32 unk_0x244;
} UnkActor_80212F5C;

extern const f32 lbl_8053FB48; /* 1.0f */
extern const f32 lbl_8053FB4C; /* 1.4f */

void fn_80212F5C(UnkActor_80212F5C* self) {
    self->unk_0xC.y -= lbl_8053FB48;
    self->unk_0x24.x = self->unk_0xC.x;
    self->unk_0x24.y = self->unk_0xC.y;
    self->unk_0x24.z = self->unk_0xC.z;
    self->unk_0x230 |= 0x2200;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x54.x = lbl_8053FB4C;
    self->unk_0x54.y = lbl_8053FB4C;
    self->unk_0x54.z = lbl_8053FB4C;
    self->unk_0x70 *= self->unk_0x54.x;
    self->unk_0x78 *= self->unk_0x54.x;
    self->unk_0x74 *= self->unk_0x54.y;
    self->unk_0x7C *= self->unk_0x54.y;
}
