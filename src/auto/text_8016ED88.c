/* Functions from 0x8016ED88 to 0x8016EE84, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkStruct_8016ED88_Entry {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ u8 unk_0x04[0x10];
    /* 0x14 */ s32 unk_0x14;
    /* 0x18 */ u8 unk_0x18[0x4];
} UnkStruct_8016ED88_Entry; /* size = 0x1C */

typedef struct UnkStruct_8016ED88 {
    /* 0x00 */ UnkStruct_8016ED88_Entry entries[4];
} UnkStruct_8016ED88; /* size = 0x70 */

typedef struct UnkStruct_8016EDB0 {
    /* 0x000 */ u8 unk_0x000[0x124];
    /* 0x124 */ s32 unk_0x124;
    /* 0x128 */ s32 unk_0x128;
    /* 0x12C */ s32 unk_0x12C;
    /* 0x130 */ s32 unk_0x130;
    /* 0x134 */ s32 unk_0x134;
    /* 0x138 */ s32 unk_0x138;
    /* 0x13C */ s32 unk_0x13C;
    /* 0x140 */ UnkStruct_8016ED88 unk_0x140;
    /* 0x1B0 */ s32 unk_0x1B0;
    /* 0x1B4 */ u8 unk_0x1B4;
    /* 0x1B8 */ s32 unk_0x1B8;
    /* 0x1BC */ u8 unk_0x1BC;
    /* 0x1C0 */ s32 unk_0x1C0;
    /* 0x1C4 */ u8 unk_0x1C4;
    /* 0x1C5 */ u8 unk_0x1C5;
    /* 0x1C6 */ u8 unk_0x1C6;
    /* 0x1C7 */ u8 unk_0x1C7;
    /* 0x1C8 */ u8 unk_0x1C8;
    /* 0x1C9 */ u8 unk_0x1C9;
    /* 0x1CA */ u8 unk_0x1CA;
    /* 0x1CB */ u8 unk_0x1CB;
    /* 0x1CC */ u8 unk_0x1CC;
    /* 0x1CD */ u8 unk_0x1CD;
    /* 0x1CE */ u8 unk_0x1CE;
    /* 0x1CF */ u8 unk_0x1CF;
    /* 0x1D0 */ u8 unk_0x1D0;
    /* 0x1D1 */ u8 unk_0x1D1;
    /* 0x1D2 */ u8 unk_0x1D2;
    /* 0x1D3 */ u8 unk_0x1D3;
    /* 0x1D4 */ u8 unk_0x1D4[0x4];
    /* 0x1D8 */ s32 unk_0x1D8;
    /* 0x1DC */ u8 unk_0x1DC;
    /* 0x1DD */ u8 unk_0x1DD;
    /* 0x1DE */ u8 unk_0x1DE[0xE];
    /* 0x1EC */ u8 unk_0x1EC;
    /* 0x1ED */ u8 unk_0x1ED;
    /* 0x1EE */ u8 unk_0x1EE;
    /* 0x1EF */ u8 unk_0x1EF;
    /* 0x1F0 */ u8 unk_0x1F0;
    /* 0x1F1 */ u8 unk_0x1F1;
    /* 0x1F2 */ u8 unk_0x1F2;
    /* 0x1F3 */ u8 unk_0x1F3;
    /* 0x1F4 */ u8 unk_0x1F4;
    /* 0x1F5 */ u8 unk_0x1F5;
} UnkStruct_8016EDB0;

void fn_8016ED88(UnkStruct_8016ED88* self) {
    self->entries[0].unk_0x00 = 0;
    self->entries[0].unk_0x14 = 0;
    self->entries[1].unk_0x00 = 0;
    self->entries[1].unk_0x14 = 0;
    self->entries[2].unk_0x00 = 0;
    self->entries[2].unk_0x14 = 0;
    self->entries[3].unk_0x00 = 0;
    self->entries[3].unk_0x14 = 0;
}

void fn_8016EDB0(UnkStruct_8016EDB0* self) {
    self->unk_0x1EC = 0;
    self->unk_0x1ED = 0;
    self->unk_0x1EE = 0;
    self->unk_0x1EF = 0;
    self->unk_0x1F0 = 0;
    self->unk_0x1F1 = 0;
    self->unk_0x1F2 = 0;
    self->unk_0x1F3 = 0;
    self->unk_0x1F4 = 0;
    self->unk_0x1F5 = 0;
    self->unk_0x1C4 = 0;
    self->unk_0x1C5 = 0;
    self->unk_0x1C6 = 0;
    self->unk_0x1C7 = 0;
    self->unk_0x1C8 = 0;
    self->unk_0x1C9 = 0;
    self->unk_0x1CA = 0;
    self->unk_0x1CB = 0;
    self->unk_0x1CC = 0;
    self->unk_0x1CD = 0;
    self->unk_0x1CE = 0;
    self->unk_0x1CF = 0;
    self->unk_0x1D1 = 0;
    self->unk_0x1D2 = 0;
    self->unk_0x1D3 = 0;
    self->unk_0x1D8 = -1;
    self->unk_0x1DC = 0;
    self->unk_0x1DD = 0;
    self->unk_0x130 = 0;
    self->unk_0x134 = 0;
    self->unk_0x124 = 0;
    self->unk_0x128 = 0;
    self->unk_0x12C = 0;
    self->unk_0x13C = 0;
    self->unk_0x138 = 0;
    self->unk_0x1B0 = 120;
    self->unk_0x1B8 = 60;
    self->unk_0x1B4 = 0;
    fn_8016ED88(&self->unk_0x140);
    self->unk_0x1BC = 0;
    self->unk_0x1C0 = 0;
}

