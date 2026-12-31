/* Functions from 0x800FD498 to 0x800FD894, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkEntry_800FD498 {
    /* 0x00 */ u8 unk_0x00[0x90];
    /* 0x90 */ u32 mFlags;
} UnkEntry_800FD498;

typedef struct UnkStruct_800FD498 {
    /* 0x00 */ u8 unk_0x00;
    /* 0x01 */ u8 unk_0x01;
    /* 0x02 */ u8 unk_0x02;
    /* 0x03 */ u8 unk_0x03;
    /* 0x04 */ UnkEntry_800FD498* mEntries[1];
} UnkStruct_800FD498;

typedef struct UnkPos_800FD4A0 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ f32 unk_0x0C;
    /* 0x10 */ f32 unk_0x10;
} UnkPos_800FD4A0;

extern const f32 lbl_8053C0B0;

void fn_800FD498(void) {

}

void fn_800FD49C(void) {

}

void fn_800FD4A0(UnkPos_800FD4A0* self) {
    self->unk_0x0C += lbl_8053C0B0;
    self->unk_0x10 += lbl_8053C0B0;
}

