// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct UnkStruct_8016005C {
    /* 0x000 */ u8 unk_0x000[0x204];
    /* 0x204 */ s32 unk_0x204[32];
    /* 0x284 */ u8 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
} UnkStruct_8016005C;

extern void* lbl_8053AF80;
extern const f32 lbl_8053D628; // 0.0f
extern const f32 lbl_8053D63C; // 1.0f

void fn_80457E04(void*, s32);

void fn_8016005C(UnkStruct_8016005C* self) {
    s32 i;
    f32 prev;

    for (i = 0; i < 32; i++) {
        if (self->unk_0x204[i] > 0) {
            self->unk_0x204[i]--;
        }
    }

    prev = self->unk_0x288;
    if (self->unk_0x284) {
        f32 next = prev + self->unk_0x28C;
        self->unk_0x288 = next >= 1.0f ? 1.0f : next;
    } else {
        self->unk_0x288 = prev - self->unk_0x28C >= 0.0f ? prev - self->unk_0x28C : 0.0f;
    }
    self->unk_0x284 = 0;

    if (self->unk_0x288 > 0.0f && 0.0f == prev) {
        fn_80457E04(lbl_8053AF80, 1);
    } else if (0.0f == self->unk_0x288 && prev > 0.0f) {
        fn_80457E04(lbl_8053AF80, 0);
    }
}
