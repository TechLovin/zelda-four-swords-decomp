// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x0[0x3C];
    /* 0x03C */ f32 unk_0x3C;
    /* 0x040 */ f32 unk_0x40;
    /* 0x044 */ f32 unk_0x44;
    /* 0x048 */ u8 unk_0x48[0x60 - 0x48];
    /* 0x060 */ f32 mLeft;
    /* 0x064 */ f32 mTop;
    /* 0x068 */ f32 mRight;
    /* 0x06C */ f32 mBottom;
    /* 0x070 */ u8 unk_0x70[0x90 - 0x70];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C; /* active */
    /* 0x11D */ u8 unk_0x11D[0x230 - 0x11D];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
} UnkActor;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x0[0x7E];
    /* 0x7E */ u8 unk_0x7E;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_80543158; /* 0.0f */
extern const f32 lbl_80543164; /* 16.0f */

u8 fn_80138AB0(void);

void fn_8038FD08(UnkActor* self) {
    self->mLeft = lbl_80543158;
    self->mTop = lbl_80543158;
    self->mRight = lbl_80543164;
    self->mBottom = lbl_80543164;
    self->unk_0x3C = lbl_80543158;
    self->unk_0x40 = lbl_80543158;
    self->unk_0x44 = lbl_80543158;
    self->unk_0x230 = 0;
    self->unk_0x234 = -1;
    if (lbl_8053AAF8->unk_0x7E == 1) {
        if (self->mParams & 0x80000000) {
            self->unk_0x11C = 0;
        } else if (fn_80138AB0() == 1 && (self->mParams & 0x20000000)) {
            self->unk_0x11C = 0;
        } else if (self->mParams & 0x10000000) {
            self->unk_0x11C = 0;
        }
    } else {
        if (self->mParams & 0x40000000) {
            self->unk_0x11C = 0;
        } else if (fn_80138AB0() == 1 && (self->mParams & 0x20000000)) {
            self->unk_0x11C = 0;
        } else if (self->mParams & 0x10000000) {
            self->unk_0x11C = 0;
        }
    }
}
