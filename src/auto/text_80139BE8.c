// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80139BE8 {
    /* 0x00 */ u8 pad_0x00[0x8];
    /* 0x08 */ void* unk_0x08;
} UnkStruct_80139BE8;

typedef struct UnkStruct_8053AB10_20 {
    /* 0x0000 */ u8 pad_0x0000[0x235C];
    /* 0x235C */ u8 unk_0x235C;
    /* 0x235D */ u8 unk_0x235D;
    /* 0x235E */ u8 unk_0x235E;
    /* 0x235F */ u8 unk_0x235F;
} UnkStruct_8053AB10_20;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 pad_0x00[0x20];
    /* 0x20 */ UnkStruct_8053AB10_20* unk_0x20;
} UnkStruct_8053AB10;

extern UnkStruct_8053AB10* lbl_8053AB10;
extern u8 lbl_8053ACD0;

void fn_801F857C(void* self);
void fn_8030361C(void);
void fn_8038D454(void);
void* fn_8011921C(void); /* returns a lazily constructed singleton */
BOOL fn_801184F0(void* self, u8 arg1);

void fn_80139BE8(UnkStruct_80139BE8* self) {
    fn_801F857C(self->unk_0x08);
    lbl_8053ACD0 = 0;
    fn_8030361C();
    fn_8038D454();
    fn_801184F0(fn_8011921C(), TRUE);
    lbl_8053AB10->unk_0x20->unk_0x235C = 0;
    lbl_8053AB10->unk_0x20->unk_0x235D = 0;
    lbl_8053AB10->unk_0x20->unk_0x235E = 0;
    lbl_8053AB10->unk_0x20->unk_0x235F = 0;
}
