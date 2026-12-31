// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_8010D7A0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s16 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ s32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ u8 unk_0x274[0x100]; /* starts with the AnimPlayer constructed by fn_801D267C */
    /* 0x374 */ s32 unk_0x374;
    /* 0x378 */ s32 unk_0x378;
    /* 0x37C */ s32 unk_0x37C;
} UnkObject_8010D7A0;

extern u8 lbl_8049D020[]; /* vtable */
extern const f32 lbl_8053C490; /* 0.0f */
extern const f32 lbl_8053C4D4; /* 1.0f */

void* fn_801F5AE0(void* self); /* base class constructor */
void* fn_801D267C(void* self);

UnkObject_8010D7A0* fn_8010D7A0(UnkObject_8010D7A0* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049D020;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = -1;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 0;
    self->unk_0x258 = 0;
    self->unk_0x25C = 0;
    self->unk_0x260 = lbl_8053C4D4;
    self->unk_0x264 = lbl_8053C490;
    self->unk_0x268 = lbl_8053C490;
    self->unk_0x26C = lbl_8053C4D4;
    self->unk_0x270 = lbl_8053C4D4;
    fn_801D267C(self->unk_0x274);
    self->unk_0x374 = 0;
    self->unk_0x378 = 0;
    self->unk_0x37C = 0;
    return self;
}
