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

typedef struct UnkActor_801DC6B4 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x008[0x240];
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 mTimer;
} UnkActor_801DC6B4;

extern void* lbl_8053AAF8;
extern const f32 lbl_8053F360; /* 4.0f */
extern const f32 lbl_8053F364;

void fn_80134DE4(void* self, s32 arg1, s32 arg2);
UnkStruct_804C92D0* fn_801DAC6C(void);
void fn_801DAD88(s32* actorId);
void fn_801F0E34(UnkActor_801DC6B4* actor, u32 soundId, s32 arg2);
void fn_801F3668(UnkActor_801DC6B4* self);
void* fn_802D6A9C(void);
void fn_802D79E8(void* self, s32 index, f32 arg2, f32 arg3, u8 arg4);

void fn_801DC7D0(UnkActor_801DC6B4* self) {
    switch (self->mState) {
    case 0:
        break;
    case 1:
        fn_802D79E8(fn_802D6A9C(), self->unk_0x4, lbl_8053F360, lbl_8053F364, 0);
        fn_80134DE4(lbl_8053AAF8, 1, 0);
        if (self->mTimer >= 60) {
            fn_801F0E34(self, 0x40055, 0);
            fn_801DAC6C()->unk_0x84 &= ~1;
            fn_801DAD88(&fn_801DAC6C()->unk_0x0);
            self->mTimer = 0;
            self->mState = 2;
        }
        break;
    case 2:
        if (self->mTimer >= 120) {
            fn_801F3668(self);
        }
        break;
    }
}
