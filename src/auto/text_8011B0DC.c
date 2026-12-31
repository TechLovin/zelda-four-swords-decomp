// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_8011B0DC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_8010E074 */
    /* 0x230 */ u8 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ u8 unk_0x244;
    /* 0x245 */ u8 unk_0x245;
    /* 0x246 */ u8 unk_0x246;
    /* 0x247 */ u8 unk_0x247;
    /* 0x248 */ u8 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x28]; /* AnimPlayer, constructed by fn_801D267C */
} UnkObject_8011B0DC;

extern u8 lbl_8049DB30[]; /* vtable */

void* fn_8010E074(void* self); /* base class constructor */
void* fn_801D267C(void* self);

UnkObject_8011B0DC* fn_8011B0DC(UnkObject_8011B0DC* self) {
    fn_8010E074(self);
    self->vtable = lbl_8049DB30;
    self->unk_0x230 = 1;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0x9F;
    self->unk_0x245 = 0xAF;
    self->unk_0x246 = 0xFF;
    self->unk_0x247 = 0;
    self->unk_0x248 = 0xFF;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    fn_801D267C(self->unk_0x25C);
    return self;
}
