// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8053AB10_0x20 {
    /* 0x0000 */ u8 pad_0x0000[0x235C];
    /* 0x235C */ u8 unk_0x235C[4];
    /* 0x2360 */ u8 unk_0x2360[4];
} UnkStruct_8053AB10_0x20;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_0x20* unk_0x20;
} UnkStruct_8053AB10;

typedef struct UnkStruct_8030C85C {
    /* 0x000 */ u8 pad_0x000[0x154];
    /* 0x154 */ f32 unk_0x154;
    /* 0x158 */ f32 unk_0x158;
    /* 0x15C */ f32 unk_0x15C;
    /* 0x160 */ f32 unk_0x160;
    /* 0x164 */ u8 pad_0x164[0x190 - 0x164];
    /* 0x190 */ f32 unk_0x190;
    /* 0x194 */ f32 unk_0x194;
    /* 0x198 */ f32 unk_0x198;
    /* 0x19C */ f32 unk_0x19C;
    /* 0x1A0 */ u8 pad_0x1A0[0x1B4 - 0x1A0];
    /* 0x1B4 */ f32 unk_0x1B4;
    /* 0x1B8 */ f32 unk_0x1B8;
    /* 0x1BC */ f32 unk_0x1BC;
    /* 0x1C0 */ f32 unk_0x1C0;
    /* 0x1C4 */ u8 pad_0x1C4[0x1E8 - 0x1C4];
    /* 0x1E8 */ u8 unk_0x1E8;
} UnkStruct_8030C85C;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern const f32 lbl_805416C8;

void* fn_802D6A9C(void);
void fn_802DCDF4(void* scene);

static inline void clearPlayerFlag(int i) {
    UnkStruct_8053AB10_0x20* state = lbl_8053AB10->unk_0x20;

    if (state->unk_0x235C[i] != 0) {
        state->unk_0x2360[i] = 0;
    }
}

void fn_8030C85C(UnkStruct_8030C85C* self) {
    int i;

    self->unk_0x1E8 = 0;

    for (i = 0; i < 4; i++) {
        clearPlayerFlag(i);
    }

    fn_802DCDF4(fn_802D6A9C());

    self->unk_0x154 = self->unk_0x190;
    self->unk_0x158 = self->unk_0x194;
    self->unk_0x15C = self->unk_0x198;
    self->unk_0x160 = self->unk_0x19C;
    self->unk_0x1B4 = self->unk_0x1B8 = lbl_805416C8;
    self->unk_0x1BC = self->unk_0x1C0 = lbl_805416C8;
}
