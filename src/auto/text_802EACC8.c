// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkScene {
    /* 0x0 */ u8 pad_0x0[0x4];
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkScene;

typedef struct UnkStruct_802EACC8 {
    /* 0x000 */ u8 pad_0x000[0x230];
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 pad_0x238[0x4];
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 pad_0x244[0x2C];
    /* 0x270 */ f32 unk_0x270; /* current value */
    /* 0x274 */ f32 unk_0x274; /* target value */
    /* 0x278 */ f32 unk_0x278; /* step per frame */
    /* 0x27C */ u8 pad_0x27C[0x4];
    /* 0x280 */ s32 unk_0x280;
    /* 0x284 */ s32 unk_0x284;
    /* 0x288 */ u8 pad_0x288[0x5];
    /* 0x28D */ u8 unk_0x28D;
    /* 0x28E */ u8 pad_0x28E[0x6];
    /* 0x294 */ u8 unk_0x294;
    /* 0x295 */ u8 unk_0x295;
    /* 0x296 */ u8 pad_0x296[0x2];
    /* 0x298 */ u8 unk_0x298;
    /* 0x299 */ u8 unk_0x299;
    /* 0x29A */ u8 unk_0x29A;
} UnkStruct_802EACC8;

extern void* lbl_8053AF30;
extern void* lbl_8053AF80;
extern const f32 lbl_805412EC;
extern const f32 lbl_80541318;

UnkScene* fn_802D6A9C(void);
u8 fn_8044B80C(void* self, u8 arg1);
void fn_80458FF0(void* self, s32 id, u8 arg2, u8 arg3);

void fn_802EACC8(UnkStruct_802EACC8* self) {
    self->unk_0x284 = fn_802D6A9C()->unk_0x4;
    self->unk_0x280 = fn_802D6A9C()->unk_0x8;
    self->unk_0x23C = 0;
    self->unk_0x230 = 0;
    self->unk_0x28D = 0;
    self->unk_0x298 = 0;
    self->unk_0x240 = 0;
    self->unk_0x294 = 0;
    self->unk_0x295 = 0;
    self->unk_0x299 = 1;
    self->unk_0x270 = lbl_80541318;
    self->unk_0x274 = lbl_80541318;
    self->unk_0x278 = lbl_805412EC;
    fn_80458FF0(lbl_8053AF80, 0x01000028, 1, 0);
    self->unk_0x234 = 0;
    self->unk_0x231 = 0;
    self->unk_0x29A = fn_8044B80C(lbl_8053AF30, self->unk_0x294);
}
