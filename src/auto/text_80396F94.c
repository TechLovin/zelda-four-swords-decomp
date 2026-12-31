// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80396F94 {
    /* 0x000 */ u8 unk_0x0[0x8];
    /* 0x008 */ void* unk_0x8;
    /* 0x00C */ u8 unk_0xC[0x3A4];
    /* 0x3B0 */ u8 unk_0x3B0;
} UnkStruct_80396F94;

void fn_80078C0C(void*);
void fn_80396884(UnkStruct_80396F94*);
void fn_80395BE8(UnkStruct_80396F94*);

void fn_80396F94(UnkStruct_80396F94* self) {
    fn_80078C0C(self->unk_0x8);
    fn_80396884(self);
    fn_80395BE8(self);
    self->unk_0x3B0 = 1;
}
