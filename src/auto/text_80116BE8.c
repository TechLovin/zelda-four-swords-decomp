// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_80116BE8 {
    /* 0x000 */ const void* vtable;
    /* 0x004 */ u8 unk_0x4[0x22C]; /* base class, built by fn_8010E074 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ u8 unk_0x234;
    /* 0x235 */ u8 pad_0x235[0x3];
    /* 0x238 */ u8 unk_0x238[0x38]; /* constructed by fn_801D267C */
    /* 0x270 */ u8 unk_0x270[0x38]; /* constructed by fn_801D267C */
    /* 0x2A8 */ u8 unk_0x2A8[0x6C]; /* constructed by fn_801EB950 */
    /* 0x314 */ s32 unk_0x314;
    /* 0x318 */ s32 unk_0x318;
    /* 0x31C */ s32 unk_0x31C;
    /* 0x320 */ s32 unk_0x320;
    /* 0x324 */ s32 unk_0x324;
    /* 0x328 */ s32 unk_0x328;
    /* 0x32C */ s32 unk_0x32C;
} UnkActor_80116BE8;

extern const u32 lbl_8049D940[]; /* vtable */

void* fn_8010E074(void* self); /* base class constructor */
void* fn_801D267C(void* self);
void* fn_801EB950(void* self);

UnkActor_80116BE8* fn_80116BE8(UnkActor_80116BE8* self) {
    fn_8010E074(self);
    self->vtable = lbl_8049D940;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    fn_801D267C(self->unk_0x238);
    fn_801D267C(self->unk_0x270);
    fn_801EB950(self->unk_0x2A8);
    self->unk_0x314 = 0;
    self->unk_0x318 = 0;
    self->unk_0x32C = 0;
    self->unk_0x31C = 0;
    self->unk_0x320 = 0;
    self->unk_0x324 = 0;
    self->unk_0x328 = 0;
    return self;
}
