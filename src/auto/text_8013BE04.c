// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8013BE04 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ void* unk_0x24;
    /* 0x28 */ void* unk_0x28;
    /* 0x2C */ void* unk_0x2C;
    /* 0x30 */ void* unk_0x30;
    /* 0x34 */ u8 pad_0x34[4];
    /* 0x38 */ u8 unk_0x38;
    /* 0x39 */ u8 unk_0x39;
} UnkStruct_8013BE04;

void fn_802FF798(void* arg0);
void fn_8030E5BC(void* arg0);
void fn_8013DDEC(void* arg0);
void fn_8015945C(void* arg0);
void fn_801601E0(void* arg0);

void fn_8013BE04(UnkStruct_8013BE04* self) {
    fn_802FF798(self->unk_0x20);
    fn_8030E5BC(self->unk_0x24);
    fn_8013DDEC(self->unk_0x28);
    fn_8015945C(self->unk_0x2C);
    fn_801601E0(self->unk_0x30);
    self->unk_0x39 = 0;
    self->unk_0x38 = 0;
}
