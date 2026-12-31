/* Functions from 0x8030029C to 0x803004C4, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8030029C {
    /* 0x00 */ u8 unk_0x00[0x1C];
    /* 0x1C */ u8 unk_0x1C[16];
    /* 0x2C */ s32 unk_0x2C;
    /* 0x30 */ s32 unk_0x30;
    /* 0x34 */ s32 unk_0x34;
    /* 0x38 */ u8 unk_0x38;
    /* 0x39 */ u8 unk_0x39;
    /* 0x3A */ u8 unk_0x3A;
    /* 0x3B */ u8 unk_0x3B;
    /* 0x3C */ u8 unk_0x3C;
    /* 0x3D */ u8 unk_0x3D;
    /* 0x3E */ u8 unk_0x3E;
    /* 0x3F */ u8 unk_0x3F;
    /* 0x40 */ u8 unk_0x40;
    /* 0x41 */ u8 unk_0x41;
    /* 0x42 */ u8 unk_0x42;
    /* 0x44 */ s32 unk_0x44;
    /* 0x48 */ u8 unk_0x48;
    /* 0x49 */ u8 unk_0x49;
    /* 0x4A */ u8 unk_0x4A;
    /* 0x4C */ s32 unk_0x4C;
    /* 0x50 */ s32 unk_0x50;
    /* 0x54 */ s32 unk_0x54;
} UnkStruct_8030029C; /* size: 0x58 */

typedef struct UnkStruct_803003AC {
    /* 0x00 */ u8 unk_0x00[0x0C];
    /* 0x0C */ UnkStruct_8030029C unk_0x0C;
    /* 0x64 */ u8 unk_0x64[0x30];
    /* 0x94 */ s32 unk_0x94;
    /* 0x98 */ s32 unk_0x98;
} UnkStruct_803003AC; /* size: 0x9C */

void fn_8030029C(UnkStruct_8030029C* self) {
    u8 i;

    self->unk_0x2C = -1;
    self->unk_0x30 = -1;
    for (i = 0; i < 16; i++) {
        self->unk_0x1C[i] = i;
    }
    self->unk_0x2C = -1;
    self->unk_0x30 = 0;
    self->unk_0x34 = 0;
    self->unk_0x38 = 0;
    self->unk_0x39 = 0;
    self->unk_0x3A = 0;
    self->unk_0x3B = 1;
    self->unk_0x3C = 1;
    self->unk_0x3D = 0;
    self->unk_0x3E = 0;
    self->unk_0x3F = 0;
    self->unk_0x40 = 0;
    self->unk_0x41 = 0;
    self->unk_0x42 = 1;
    self->unk_0x44 = 3;
    self->unk_0x48 = 1;
    self->unk_0x49 = 0;
    self->unk_0x4A = 0;
    self->unk_0x4C = -1;
    self->unk_0x50 = 0;
    self->unk_0x54 = 2;
}

void fn_803003A8(void) {

}

void fn_803003AC(UnkStruct_803003AC* self) {
    fn_8030029C(&self->unk_0x0C);
    self->unk_0x94 = -1;
    self->unk_0x98 = -1;
}

void fn_803004C0(void) {

}

