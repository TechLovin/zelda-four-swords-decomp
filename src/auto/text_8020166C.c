// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8020166C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0x38]; /* constructed by fn_801D267C */
    /* 0x27C */ u8 unk_0x27C[0x38]; /* constructed by fn_801D267C */
} UnkActor_8020166C;

extern u8 lbl_8049E350[]; /* vtable */

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_801D267C(void* self);

UnkActor_8020166C* fn_8020166C(UnkActor_8020166C* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049E350;
    self->unk_0x230 = 0;
    self->unk_0x231 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = -1;
    self->unk_0x240 = -1;
    fn_801D267C(self->unk_0x244);
    fn_801D267C(self->unk_0x27C);
    return self;
}
