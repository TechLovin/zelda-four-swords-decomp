// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkStruct_80217484 {
    /* 0x0 */ s32 unk_0x0;
    /* 0x4 */ s32 unk_0x4;
    /* 0x8 */ s32 unk_0x8;
} UnkStruct_80217484;

typedef struct UnkStruct_8021BA30 {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ s32 unk_0x4;
    /* 0x08 */ s32 unk_0x8;
    /* 0x0C */ s32 unk_0xC;
    /* 0x10 */ s16 unk_0x10;
} UnkStruct_8021BA30;

typedef struct UnkClass_80206810 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x33C]; /* base class, built by fn_801D1974 */
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ s32 unk_0x344;
    /* 0x348 */ u8 unk_0x348;
    /* 0x349 */ u8 unk_0x349;
    /* 0x34A */ u8 unk_0x34A;
    /* 0x34B */ u8 unk_0x34B;
    /* 0x34C */ u8 unk_0x34C;
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ s32 unk_0x358;
    /* 0x35C */ s32 unk_0x35C;
    /* 0x360 */ f32 unk_0x360;
    /* 0x364 */ f32 unk_0x364;
    /* 0x368 */ UnkStruct_80217484 unk_0x368;
    /* 0x374 */ UnkStruct_8021BA30 unk_0x374;
} UnkClass_80206810;

extern void* lbl_804A5A30[]; /* vtable */
extern const f32 lbl_8053F860;

void* fn_801D1974(void* self); /* base class constructor */
void fn_80217484(UnkStruct_80217484* self);
void fn_8021BA30(UnkStruct_8021BA30* self, s16 arg1);

UnkClass_80206810* fn_80206810(UnkClass_80206810* self) {
    fn_801D1974(self);
    self->vtable = lbl_804A5A30;
    self->unk_0x340 = -1;
    self->unk_0x344 = 0;
    self->unk_0x348 = 0;
    self->unk_0x349 = 0;
    self->unk_0x34A = 0;
    self->unk_0x34B = 0;
    self->unk_0x34C = 0;
    self->unk_0x350 = 0;
    self->unk_0x354 = 0;
    self->unk_0x358 = 0;
    self->unk_0x35C = 0;
    self->unk_0x360 = lbl_8053F860;
    self->unk_0x364 = lbl_8053F860;
    fn_80217484(&self->unk_0x368);
    fn_8021BA30(&self->unk_0x374, 0);
    return self;
}
