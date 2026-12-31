// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkBox {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkBox; // size 0x10

typedef struct UnkActor_801E77A0 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ UnkBox unk_0x60;
    /* 0x070 */ UnkBox unk_0x70;
    /* 0x080 */ UnkBox unk_0x80;
    /* 0x090 */ u32 unk_0x90; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 mDirection; /* 0-3 */
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x230 - 0x10C];
    /* 0x230 */ s32 unk_0x230; /* flags */
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2B0 - 0x25C];
    /* 0x2B0 */ s16 mAngle;
    /* 0x2B4 */ s32 unk_0x2B4;
} UnkActor_801E77A0;

extern const f32 lbl_8053F5C4;
extern const f32 lbl_8053F5DC;
extern const f32 lbl_8053F5E8;

void fn_801D0ED0(UnkActor_801E77A0* self);
u16 fn_801F6874(s32 direction); /* direction to angle */
void fn_80210990(UnkActor_801E77A0* self, s32 direction, UnkBox* box);

static inline void UnkActor_801E77A0_resetState(UnkActor_801E77A0* self) {
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053F5C4;
    self->unk_0x258 = lbl_8053F5C4;
}

static inline void UnkBox_set(UnkBox* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

void fn_801E77A0(UnkActor_801E77A0* self) {
    fn_801D0ED0(self);
    self->mDirection = self->unk_0x90 & 3;
    self->unk_0x2B4 = (self->unk_0x90 >> 2) & 0x1F;
    if ((self->unk_0x90 >> 21) & 1) {
        self->unk_0x230 |= 0x8000;
    } else if ((self->unk_0x90 >> 23) & 1) {
        self->unk_0x230 |= 0x2000;
    } else if ((self->unk_0x90 >> 22) & 1) {
        self->unk_0x230 |= 0x4000;
    }
    UnkBox_set(&self->unk_0x80, lbl_8053F5DC, lbl_8053F5DC, lbl_8053F5E8, lbl_8053F5E8);
    if (self->unk_0x230 & 0x8000) {
        UnkBox_set(&self->unk_0x60, lbl_8053F5DC, lbl_8053F5DC, lbl_8053F5E8, lbl_8053F5E8);
        self->unk_0x70.left = self->unk_0x60.left;
        self->unk_0x70.top = self->unk_0x60.top;
        self->unk_0x70.right = self->unk_0x60.right;
        self->unk_0x70.bottom = self->unk_0x60.bottom;
        self->unk_0xB0 = 0;
    } else {
        fn_80210990(self, self->mDirection, &self->unk_0x60);
        self->unk_0xB0 = 0x40004;
    }
    self->unk_0x230 |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->mAngle = fn_801F6874(self->mDirection);
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053F5C4;
    self->unk_0x258 = lbl_8053F5C4;
}
