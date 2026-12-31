/* Functions from 0x801E4D54 to 0x801E4D88, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_801E4D54 {
    /* 0x000 */ u8 unk_0x000[0x230];
    /* 0x230 */ u32 unk_0x230;
    /* 0x234 */ u8 unk_0x234[0x288];
    /* 0x4BC */ f32 unk_0x4BC;
    /* 0x4C0 */ u8 unk_0x4C0[0x10E];
    /* 0x5CE */ u8 unk_0x5CE;
} UnkStruct_801E4D54;

extern const f32 lbl_8053F578;
extern const f32 lbl_8053F57C;

void fn_801E4D54(UnkStruct_801E4D54* self) {
    self->unk_0x230 &= ~0x4000;
    self->unk_0x5CE = 0;
    self->unk_0x4BC = lbl_8053F578;
}

void fn_801E4D74(UnkStruct_801E4D54* self) {
    self->unk_0x5CE = 50;
    self->unk_0x4BC = lbl_8053F57C;
}

