/* Functions from 0x803581AC to 0x8035823C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_803581AC {
    u8 pad_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    u8 pad_0x70[0x80 - 0x70];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90;
    u8 pad_0x94[0x230 - 0x94];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkStruct_803581AC;

extern const f32 lbl_80542854; /* -8.0f */
extern const f32 lbl_80542858; /* 8.0f */
extern const f32 lbl_8054285C; /* -16.0f */
extern const f32 lbl_80542860; /* 16.0f */

void fn_803581AC(UnkStruct_803581AC* self) {
    self->unk_0x234 = self->unk_0x90 & 0xF;
    switch (self->unk_0x234) {
        case 0:
        case 2:
        case 3:
            self->unk_0x80 = lbl_80542854;
            self->unk_0x84 = lbl_80542854;
            self->unk_0x88 = lbl_80542858;
            self->unk_0x8C = lbl_80542858;
            self->unk_0x60 = lbl_80542854;
            self->unk_0x64 = lbl_80542854;
            self->unk_0x68 = lbl_80542858;
            self->unk_0x6C = lbl_80542858;
            break;
        case 1:
            self->unk_0x80 = lbl_8054285C;
            self->unk_0x84 = lbl_8054285C;
            self->unk_0x88 = lbl_80542860;
            self->unk_0x8C = lbl_80542860;
            self->unk_0x60 = lbl_8054285C;
            self->unk_0x64 = lbl_8054285C;
            self->unk_0x68 = lbl_80542860;
            self->unk_0x6C = lbl_80542860;
            break;
    }
    self->unk_0x230 = 0;
}
