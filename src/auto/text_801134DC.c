// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801134DC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_8010E074 */
    /* 0x230 */ u8 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ f32 unk_0x248;
    /* 0x24C */ f32 unk_0x24C;
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ u8 unk_0x254[0xC];
    /* 0x260 */ u8 unk_0x260[0x38]; /* AnimPlayer, constructed by fn_801D267C */
    /* 0x298 */ s32 unk_0x298;
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
} UnkObject_801134DC;

extern u8 lbl_8049D740[]; /* vtable */
extern const f32 lbl_8053C628; /* 0.0f */
extern const f32 lbl_8053C65C; /* 0.37f */

void* fn_8010E074(void* self); /* base class constructor */
void* fn_801D267C(void* self);

UnkObject_801134DC* fn_801134DC(UnkObject_801134DC* self) {
    fn_8010E074(self);
    self->vtable = lbl_8049D740;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = -1;
    self->unk_0x244 = 0;
    self->unk_0x248 = lbl_8053C628;
    self->unk_0x24C = lbl_8053C628;
    self->unk_0x250 = lbl_8053C65C;
    fn_801D267C(self->unk_0x260);
    self->unk_0x298 = 0;
    self->unk_0x29C = 0;
    self->unk_0x2A0 = 0;
    return self;
}
