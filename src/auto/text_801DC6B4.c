// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_804C92D0 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ u8 unk_0x8[0x78];
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ u16 unk_0x84;
} UnkStruct_804C92D0;

typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x0[0x8];
    /* 0x08 */ s32 index;
} AnimPlayer;

typedef struct UnkActor_801DC6B4 {
    /* 0x000 */ u8 unk_0x000[0x60];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ f32 unk_0x70;
    /* 0x074 */ f32 unk_0x74;
    /* 0x078 */ f32 unk_0x78;
    /* 0x07C */ f32 unk_0x7C;
    /* 0x080 */ u8 unk_0x080[0x30];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x194];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u8 unk_0x250[0x20];
    /* 0x270 */ AnimPlayer mAnim;
    /* 0x27C */ u8 unk_0x27C[0x2C];
    /* 0x2A8 */ u8 unk_0x2A8;
} UnkActor_801DC6B4;

extern const f32 lbl_8053F340; /* 1.0f */
extern const f32 lbl_8053F35C;

BOOL fn_801D22A0(AnimPlayer* anim, s32 index, s32 mode);
UnkStruct_804C92D0* fn_801DAC6C(void);

void fn_801DC6B4(UnkActor_801DC6B4* self) {
    fn_801D22A0(&self->mAnim, 0, 2);
    if (self->unk_0x2A8 >= 10) {
        self->unk_0x60 = lbl_8053F340;
        self->unk_0x64 = lbl_8053F340;
        self->unk_0x68 = lbl_8053F35C;
        self->unk_0x6C = lbl_8053F35C;
        self->unk_0x70 = self->unk_0x60;
        self->unk_0x74 = self->unk_0x64;
        self->unk_0x78 = self->unk_0x68;
        self->unk_0x7C = self->unk_0x6C;
        self->unk_0xB0 = 0;
        fn_801DAC6C()->unk_0x84 |= 1;
        self->mTimer = 0;
        self->mState = 1;
    }
}
