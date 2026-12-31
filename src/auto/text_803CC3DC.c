// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803CC3DC {
    /* 0x00 */ u8 unk_0x0[0x80];
    /* 0x80 */ s32 unk_0x80;
    /* 0x84 */ u8 unk_0x84[0xB0 - 0x84];
    /* 0xB0 */ s32 unk_0xB0; /* countdown, -1 once it has ended */
} UnkStruct_803CC3DC;

// Memory card manager (lbl_8051C1A0); fn_803B9F40 is its thread's loop.
typedef struct UnkStruct_8051C1A0 {
    /* 0x0000 */ u8 unk_0x0[0x1FF8];
    /* 0x1FF8 */ u64 unk_0x1FF8;
} UnkStruct_8051C1A0;

typedef struct UnkStruct_8050EC80 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ u64 unk_0x08;
    /* 0x10 */ s32 mIndex;
} UnkStruct_8050EC80;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0xFF];
    /* 0xFF */ u8 unk_0xFF;
} UnkStruct_8053AAF8;

extern UnkStruct_8051C1A0 lbl_8051C1A0;
extern UnkStruct_8050EC80 lbl_8050EC80;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern void* lbl_8053AD30; /* global instance */
extern void* lbl_8053AF80;

u32 fn_80309C4C(void* self, u32 mask, s32 count);
void fn_803C24BC(UnkStruct_803CC3DC* self);
void fn_80458880(void* self, u32 arg1, s8 arg2);

void fn_803CC3DC(UnkStruct_803CC3DC* self) {
    if (self->unk_0xB0 > 0) {
        self->unk_0xB0--;
    }
    if (fn_80309C4C(lbl_8053AD30, 0x1300, 1) != 0 || self->unk_0xB0 == 0) {
        self->unk_0xB0 = -1;
        self->unk_0x80 = 0;
        lbl_8053AAF8->unk_0xFF = 1;
        fn_803C24BC(self);
        fn_80458880(lbl_8053AF80, 11, -1);
        lbl_8050EC80.unk_0x08 = lbl_8051C1A0.unk_0x1FF8;
    }
}
