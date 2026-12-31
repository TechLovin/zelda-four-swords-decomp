// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_801BEA08 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98; /* direction, 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x230 - 0xB4];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x248 - 0x234];
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250; /* timer */
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2A8 - 0x25C];
    /* 0x2A8 */ s16 unk_0x2A8; /* random angle */
    /* 0x2AA */ u16 unk_0x2AA;
    /* 0x2AC */ u8 unk_0x2AC; /* 1-15 */
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
} UnkActor_801BEA08;

extern const f32 lbl_8053ECA0;
extern const f32 lbl_8053ECB4; /* 8.0f */
extern const f32 lbl_8053ECDC;
extern const f32 lbl_8053ECEC; /* -8.0f */
extern const f32 lbl_8053ECF0;
extern const f32 lbl_8053ECF4;
extern const f32 lbl_8053ECF8;

s32 fn_801CD664(s32 max); /* random integer in [0, max) */
void fn_801D0ED0(UnkActor_801BEA08* self);

void fn_801BEA08(UnkActor_801BEA08* self) {
    u8 count;

    fn_801D0ED0(self);
    count = self->unk_0x90;
    if (count > 15) {
        count = 15;
    } else if (count < 1) {
        count = 1;
    }
    self->unk_0x2AC = count;
    self->unk_0x2B0 = (self->unk_0x90 >> 22) & 0x1F;
    self->unk_0x2B4 = self->unk_0x90 >> 27;
    if (self->unk_0x2B0 != 0) {
        self->unk_0x230 |= 0x2000;
    }
    self->unk_0x60 = lbl_8053ECEC;
    self->unk_0x64 = lbl_8053ECF0;
    self->unk_0x68 = lbl_8053ECB4;
    self->unk_0x6C = lbl_8053ECB4;
    self->unk_0x70 = lbl_8053ECEC;
    self->unk_0x74 = lbl_8053ECF4;
    self->unk_0x78 = lbl_8053ECB4;
    self->unk_0x7C = lbl_8053ECB4;
    self->unk_0x80 = lbl_8053ECA0;
    self->unk_0x84 = lbl_8053ECA0;
    self->unk_0x88 = lbl_8053ECF8;
    self->unk_0x8C = lbl_8053ECF8;
    self->unk_0x98 = 2;
    self->unk_0x230 |= 0x180;
    self->unk_0x2A8 = fn_801CD664(0x10000);
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = fn_801CD664(1) + 90;
    self->unk_0x254 = lbl_8053ECDC;
    self->unk_0x258 = lbl_8053ECDC;
    if (self->unk_0x2AA != 0) {
        self->unk_0xB0 = 0x40002;
    } else {
        self->unk_0xB0 = 0x40004;
    }
}
