// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkVec3 {
    f32 x;
    f32 y;
    f32 z;
} UnkVec3;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x3C];
    /* 0x03C */ UnkVec3 unk_0x03C;
    /* 0x048 */ u8 unk_0x048[0x18];
    /* 0x060 */ f32 unk_0x060;
    /* 0x064 */ f32 unk_0x064;
    /* 0x068 */ f32 unk_0x068;
    /* 0x06C */ f32 unk_0x06C;
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ f32 unk_0x080;
    /* 0x084 */ f32 unk_0x084;
    /* 0x088 */ f32 unk_0x088;
    /* 0x08C */ f32 unk_0x08C;
    /* 0x090 */ u32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x4];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0x7C];
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C; /* active */
    /* 0x11D */ u8 unk_0x11D[0x113];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
} UnkActor;

extern const f32 lbl_8053DC84;
extern const f32 lbl_8053DC8C;
extern const f32 lbl_8053DC90;
extern const f32 lbl_8053DC94;
extern const f32 lbl_8053DC98;

void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
s32 fn_80237060(s32 index);
s32 fn_8023B630(s32 index);

void fn_8017AE18(UnkActor* self) {
    self->unk_0x080 = lbl_8053DC8C;
    self->unk_0x084 = lbl_8053DC8C;
    self->unk_0x088 = lbl_8053DC90;
    self->unk_0x08C = lbl_8053DC90;
    self->unk_0x060 = lbl_8053DC94;
    self->unk_0x064 = lbl_8053DC94;
    self->unk_0x068 = lbl_8053DC98;
    self->unk_0x06C = lbl_8053DC98;
    self->unk_0x098 = (self->unk_0x090 >> 4) & 3;
    self->unk_0x258 = self->unk_0x090 & 0xF;
    self->unk_0x25C = (self->unk_0x090 >> 8) & 0xF;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;

    if (fn_80237060(self->unk_0x258) == 1) {
        self->unk_0x11C = FALSE;
        return;
    }

    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x254 = 0;
    self->unk_0x118 = fn_8023B630(self->unk_0x258);
    self->unk_0x03C.x = self->unk_0x03C.y = self->unk_0x03C.z = lbl_8053DC84;
    self->unk_0x23C = 2;
    self->unk_0x230 = 0;
    fn_801F0E34(self, 0x30026, 0);
}
