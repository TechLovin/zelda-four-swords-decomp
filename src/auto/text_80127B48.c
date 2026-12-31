// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_80127B48 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_801F5AE0 */
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ s32 unk_0x254;
    /* 0x258 */ u8 unk_0x258;
    /* 0x259 */ u8 unk_0x259;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ f32 unk_0x260;
    /* 0x264 */ f32 unk_0x264;
    /* 0x268 */ f32 unk_0x268;
    /* 0x26C */ f32 unk_0x26C;
    /* 0x270 */ f32 unk_0x270;
    /* 0x274 */ f32 unk_0x274;
    /* 0x278 */ f32 unk_0x278;
    /* 0x27C */ u8 unk_0x27C[0x100]; /* starts with the AnimPlayer constructed by fn_801D267C */
    /* 0x37C */ void* unk_0x37C;
    /* 0x380 */ void* unk_0x380;
} UnkObject_80127B48;

extern u8 lbl_8049E424[]; /* vtable */
extern const f32 lbl_8053CAA4; /* 1.0f */
extern const f32 lbl_8053CAA8;

void* fn_801F5AE0(void* self); /* base class constructor */
void* fn_801D267C(void* self);

UnkObject_80127B48* fn_80127B48(UnkObject_80127B48* self) {
    fn_801F5AE0(self);
    self->vtable = lbl_8049E424;
    self->unk_0x230 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = 0;
    self->unk_0x23C = -1;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = 0;
    self->unk_0x254 = 255;
    self->unk_0x258 = 0;
    self->unk_0x259 = 0;
    self->unk_0x25C = lbl_8053CAA8;
    self->unk_0x260 = lbl_8053CAA4;
    self->unk_0x264 = lbl_8053CAA8;
    self->unk_0x268 = lbl_8053CAA8;
    self->unk_0x26C = lbl_8053CAA8;
    self->unk_0x270 = lbl_8053CAA8;
    self->unk_0x274 = lbl_8053CAA8;
    self->unk_0x278 = lbl_8053CAA8;
    fn_801D267C(self->unk_0x27C);
    self->unk_0x37C = NULL;
    self->unk_0x380 = NULL;
    return self;
}
