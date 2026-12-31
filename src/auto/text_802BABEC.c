// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_802BABEC {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x98 - 0x8];
    /* 0x098 */ s32 unk_0x098;
    /* 0x09C */ u8 unk_0x09C[0x110 - 0x9C];
    /* 0x110 */ s32 unk_0x110;
    /* 0x114 */ u8 unk_0x114[0x260 - 0x114];
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ s32 unk_0x264;
} UnkActor_802BABEC;

void* fn_801F856C(void);
s32 fn_801F9484(void* manager, s32 type, s32 arg2, f32* pos, s32 params, s32 arg5, s32 arg6);

void fn_802BABEC(UnkActor_802BABEC* self, f32* pos, u8 arg2) {
    if (!arg2) {
        if (self->unk_0x264 == 0 || self->unk_0x264 == 1 || self->unk_0x264 == 5) {
            s32 item = self->unk_0x260;
            if (item < 0) {
                fn_801F9484(fn_801F856C(), 'BLZE', self->unk_0x004, pos, (self->unk_0x098 << 4) | 0xF, -1, -1);
            } else {
                fn_801F9484(fn_801F856C(), 'BLZE', self->unk_0x004, pos, (self->unk_0x098 << 4) | item, -1,
                            self->unk_0x110);
            }
        }
    } else {
        fn_801F9484(fn_801F856C(), 'BLZE', self->unk_0x004, pos, (self->unk_0x098 << 4) | 0x18F, -1, -1);
    }
}
