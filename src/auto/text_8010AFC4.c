// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_8010AFC4 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x2F4]; /* base class, built by fn_801F5AE0 */
    /* 0x2F8 */ u8 unk_0x2F8;
    /* 0x2FC */ s32 unk_0x2FC;
    /* 0x300 */ s32 unk_0x300;
    /* 0x304 */ s32 unk_0x304;
    /* 0x308 */ s32 unk_0x308;
    /* 0x30C */ s32 unk_0x30C;
    /* 0x310 */ s32 unk_0x310;
    /* 0x314 */ s32 unk_0x314;
    /* 0x318 */ s32 unk_0x318; /* not set by the constructor */
    /* 0x31C */ s32 unk_0x31C;
    /* 0x320 */ s32 unk_0x320;
    /* 0x324 */ s32 unk_0x324;
    /* 0x328 */ s32 unk_0x328;
    /* 0x32C */ s32 unk_0x32C;
    /* 0x330 */ f32 unk_0x330;
    /* 0x334 */ f32 unk_0x334;
    /* 0x338 */ u8 unk_0x338;
    /* 0x339 */ u8 unk_0x339;
    /* 0x33C */ u32 unk_0x33C[0x38 / 4]; /* AnimPlayer, constructed by fn_801D267C */
} UnkActor_8010AFC4;

extern u8 lbl_8049CEE0[]; /* vtable */
extern const f32 lbl_8053C3E0;
extern const f32 lbl_8053C3E8;

void* fn_801F5AE0(void* self); /* base constructor */
void* fn_801D267C(void* self);

UnkActor_8010AFC4* fn_8010AFC4(UnkActor_8010AFC4* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049CEE0;
    self->unk_0x2F8 = 0;
    self->unk_0x2FC = 0;
    self->unk_0x300 = -1;
    self->unk_0x304 = -1;
    self->unk_0x308 = 0;
    self->unk_0x30C = 0;
    self->unk_0x310 = -1;
    self->unk_0x314 = 0;
    self->unk_0x31C = -1;
    self->unk_0x320 = 0;
    self->unk_0x324 = 0;
    self->unk_0x328 = 0;
    self->unk_0x32C = 0;
    self->unk_0x330 = lbl_8053C3E8;
    self->unk_0x334 = lbl_8053C3E0;
    self->unk_0x338 = 1;
    self->unk_0x339 = 1;
    fn_801D267C(self->unk_0x33C);
    return self;
}
