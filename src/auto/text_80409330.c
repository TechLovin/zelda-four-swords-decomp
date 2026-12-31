// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
} SinCosEntry;

typedef struct UnkStruct_80409330_Child {
    /* 0x00 */ u8 unk_0x00[0x26];
    /* 0x26 */ s16 unk_0x26;
} UnkStruct_80409330_Child;

typedef struct UnkStruct_80409330 {
    /* 0x000 */ u8 unk_0x000[0x278];
    /* 0x278 */ UnkStruct_80409330_Child* unk_0x278[3][5];
    /* 0x2B4 */ u8 unk_0x2B4[0x350 - 0x2B4];
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ u8 unk_0x354[0x3A0 - 0x354];
    /* 0x3A0 */ f32 unk_0x3A0;
    /* 0x3A4 */ f32 unk_0x3A4;
    /* 0x3A8 */ u8 unk_0x3A8[0x434 - 0x3A8];
    /* 0x434 */ s16 unk_0x434; /* angle */
    /* 0x436 */ s16 unk_0x436; /* angle */
    /* 0x438 */ u8 unk_0x438[0x65D - 0x438];
    /* 0x65D */ u8 unk_0x65D;
    /* 0x65E */ u8 unk_0x65E[0x663 - 0x65E];
    /* 0x663 */ u8 unk_0x663;
    /* 0x664 */ u8 unk_0x664[0x668 - 0x664];
    /* 0x668 */ s32 unk_0x668;
} UnkStruct_80409330;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_805438E8;     /* 5.0f */
extern const f32 lbl_805438FC;     /* 15.0f */

u8 fn_8037AA28(void);
void fn_8037AA34(void);

void fn_80409330(UnkStruct_80409330* self) {
    int i;
    int j;

    fn_8037AA34();
    if (fn_8037AA28() == 0x1A) {
        if (self->unk_0x65D == 0) {
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 5; j++) {
                    self->unk_0x278[i][j]->unk_0x26 = 0;
                    self->unk_0x65D = 1;
                }
            }
        }
        self->unk_0x350 = 15;
    } else if (fn_8037AA28() == 0x19) {
        self->unk_0x668 = 1;
    }

    if (self->unk_0x663 != 0) {
        self->unk_0x434 += 0x200;
        self->unk_0x436 += 0x400;
        self->unk_0x3A0 = lbl_805438FC * lbl_8052EBC0[(u16)self->unk_0x434 >> 5].sin;
        self->unk_0x3A4 = lbl_805438E8 * lbl_8052EBC0[(u16)self->unk_0x436 >> 5].sin;
    }
}
