/* Functions from 0x8028F890 to 0x8028F97C, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8028F890 {
    u8 pad_0x0[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    u8 pad_0x70[0x90 - 0x70];
    /* 0x090 */ u32 unk_0x90;
    u8 pad_0x94[0x108 - 0x94];
    /* 0x108 */ s32 unk_0x108;
    u8 pad_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    u8 pad_0x238[0x268 - 0x238];
    /* 0x268 */ s32 unk_0x268;
} UnkStruct_8028F890;

extern const f32 lbl_80540584; /* 8.0f */
extern const f32 lbl_80540590; /* -40.0f */
extern const f32 lbl_80540594; /* -10.0f */
extern const f32 lbl_80540598; /* 40.0f */
extern const f32 lbl_8054059C; /* -8.0f */
extern const f32 lbl_805405A0; /* 10.0f */

void fn_8028F890(UnkStruct_8028F890* self) {
    s32 type = self->unk_0x90 & 0xF;

    switch (type) {
        case 0:
        case 1:
        case 4:
            self->unk_0x60 = lbl_80540590;
            self->unk_0x64 = lbl_80540594;
            self->unk_0x68 = lbl_80540598;
            self->unk_0x6C = lbl_80540584;
            break;
        case 5:
            self->unk_0x60 = lbl_80540590;
            self->unk_0x64 = lbl_8054059C;
            self->unk_0x68 = lbl_80540598;
            self->unk_0x6C = lbl_805405A0;
            break;
        case 6:
            self->unk_0x60 = lbl_8054059C;
            self->unk_0x64 = lbl_80540590;
            self->unk_0x68 = lbl_805405A0;
            self->unk_0x6C = lbl_80540598;
            break;
        case 7:
            self->unk_0x60 = lbl_80540594;
            self->unk_0x64 = lbl_80540590;
            self->unk_0x68 = lbl_80540584;
            self->unk_0x6C = lbl_80540598;
            break;
    }
    self->unk_0x108 = 0;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x268 = 0xFF;
}
