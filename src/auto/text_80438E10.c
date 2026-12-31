/* Functions from 0x80438E10 to 0x80438E94, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_80438E10 {
    /* 0x00 */ u8 unk_0x0[0xC];
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s32 unk_0x10;
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ s32 unk_0x18;
    /* 0x1C */ s32 unk_0x1C;
    /* 0x20 */ s32 unk_0x20;
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ s32 unk_0x28;
    /* 0x2C */ s32 unk_0x2C;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ u8 unk_0x34[0x8];
    /* 0x3C */ s32 unk_0x3C;
    /* 0x40 */ u8 unk_0x40;
    /* 0x41 */ u8 unk_0x41;
    /* 0x42 */ u8 unk_0x42;
    /* 0x44 */ s32 unk_0x44;
    /* 0x48 */ s32 unk_0x48;
    /* 0x4C */ f32 unk_0x4C;
    /* 0x50 */ f32 unk_0x50;
    /* 0x54 */ s16 unk_0x54;
    /* 0x56 */ s16 unk_0x56;
    /* 0x58 */ u8 unk_0x58;
    /* 0x59 */ u8 unk_0x59;
    /* 0x5A */ u8 unk_0x5A;
    /* 0x5B */ u8 unk_0x5B[0x2];
    /* 0x5D */ u8 unk_0x5D;
    /* 0x5E */ u8 unk_0x5E;
    /* 0x5F */ u8 unk_0x5F;
} UnkStruct_80438E10;

extern const f32 lbl_80543C40; // 255.0f
extern const f32 lbl_80543C44; // 0.0f

void fn_80438E10(UnkStruct_80438E10* self, u8 arg1) {
    self->unk_0x40 = arg1;
    if (arg1 == 0) {
        self->unk_0x40 = 0;
        self->unk_0x42 = 0;
        self->unk_0x5D = 0;
        self->unk_0x44 = -1;
        self->unk_0x48 = 0;
        self->unk_0x58 = 0;
        self->unk_0x59 = 0xFF;
        self->unk_0x5A = 0xFF;
        self->unk_0x4C = lbl_80543C40;
        self->unk_0x50 = lbl_80543C44;
        self->unk_0x54 = 0;
        self->unk_0x56 = 0;
        self->unk_0x3C = 0;
        self->unk_0xC = 0;
        self->unk_0x10 = 0;
        self->unk_0x14 = 0;
        self->unk_0x18 = 0;
        self->unk_0x1C = 0;
        self->unk_0x20 = 0;
        self->unk_0x24 = 0;
        self->unk_0x28 = 0;
        self->unk_0x2C = 0;
        self->unk_0x30 = 0;
        self->unk_0x5F = 0;
    }
}
