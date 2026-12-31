// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_8021ACE0 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s16 unk_0x4;
    /* 0x6 */ s16 unk_0x6;
    /* 0x8 */ s16 unk_0x8;
    /* 0xA */ s16 unk_0xA;
    /* 0xC */ u8 unk_0xC;
    /* 0xD */ u8 unk_0xD;
} UnkStruct_8021ACE0;

typedef struct UnkActor_8021A2D0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2A4]; /* base class, built by fn_801D0F40 */
    /* 0x2A8 */ s32 unk_0x2A8;
    /* 0x2AC */ f32 unk_0x2AC;
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
    /* 0x2B8 */ s32 unk_0x2B8;
    /* 0x2BC */ f32 unk_0x2BC;
    /* 0x2C0 */ f32 unk_0x2C0;
    /* 0x2C4 */ s32 unk_0x2C4;
    /* 0x2C8 */ UnkStruct_8021ACE0 unk_0x2C8;
    /* 0x2D8 */ f32 unk_0x2D8;
} UnkActor_8021A2D0;

extern u8 lbl_804A6550[]; /* vtable */
extern const f32 lbl_8053FC5C;
extern const f32 lbl_8053FC94;

void* fn_801D0F40(void* self); /* base class constructor */
void fn_8021ACE0(UnkStruct_8021ACE0* self);

UnkActor_8021A2D0* fn_8021A2D0(UnkActor_8021A2D0* self) {
    fn_801D0F40(self);
    self->vtable = lbl_804A6550;
    self->unk_0x2A8 = 0;
    self->unk_0x2AC = lbl_8053FC94;
    self->unk_0x2B0 = 0;
    self->unk_0x2B4 = 0;
    self->unk_0x2B8 = -1;
    self->unk_0x2BC = lbl_8053FC5C;
    self->unk_0x2C0 = lbl_8053FC5C;
    self->unk_0x2C4 = 0;
    fn_8021ACE0(&self->unk_0x2C8);
    self->unk_0x2D8 = lbl_8053FC5C;
    return self;
}
