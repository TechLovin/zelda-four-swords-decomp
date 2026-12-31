// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_803CBE38 {
    /* 0x000 */ u8 unk_0x0[0x5C];
    /* 0x05C */ void* unk_0x5C; /* 0x258 bytes read from the memory card */
    /* 0x060 */ void* unk_0x60; /* 0x1D4C bytes read from the memory card */
    /* 0x064 */ u8 unk_0x64[0x110 - 0x64];
    /* 0x110 */ u8 unk_0x110;
    /* 0x111 */ u8 unk_0x111;
    /* 0x112 */ u8 unk_0x112;
} UnkStruct_803CBE38;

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

s32 fn_803B9A94(UnkStruct_8051C1A0* self, void* dst1, u32 size1, void* dst2, u32 size2, s32 offset);
void fn_803C24BC(UnkStruct_803CBE38* self);

void fn_803CBE38(UnkStruct_803CBE38* self) {
    s32 result = fn_803B9A94(&lbl_8051C1A0, self->unk_0x5C, 0x258, self->unk_0x60, 0x1D4C, 0);

    if (result != 0) {
        if (result == 1) {
            lbl_8053AAF8->unk_0xFF = 1;
            fn_803C24BC(self);
            lbl_8050EC80.unk_0x08 = lbl_8051C1A0.unk_0x1FF8;
        } else if (result == 2) {
            self->unk_0x112 = self->unk_0x110;
            self->unk_0x110 = 1;
        }
    }
}
