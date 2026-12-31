// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkHandle_80115590 {
    /* 0x0 */ void* mPtr;
} UnkHandle_80115590;

typedef struct UnkObject_80115590 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_8010E074 */
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231;
    /* 0x232 */ u8 unk_0x232;
    /* 0x233 */ u8 unk_0x233;
    /* 0x234 */ u8 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ s32 unk_0x23C;
    /* 0x240 */ s32 unk_0x240;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 unk_0x248;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ f32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ f32 unk_0x25C;
    /* 0x260 */ s32 unk_0x260;
    /* 0x264 */ u8 unk_0x264[0x38]; /* AnimPlayer, constructed by fn_801D267C */
    /* 0x29C */ s32 unk_0x29C;
    /* 0x2A0 */ s32 unk_0x2A0;
    /* 0x2A4 */ s32 unk_0x2A4;
    /* 0x2A8 */ UnkHandle_80115590 unk_0x2A8[7];
    /* 0x2C4 */ UnkHandle_80115590 unk_0x2C4[3];
    /* 0x2D0 */ UnkHandle_80115590 unk_0x2D0[5];
    /* 0x2E4 */ s32 unk_0x2E4;
    /* 0x2E8 */ UnkHandle_80115590 unk_0x2E8[2];
} UnkObject_80115590;

static inline void UnkHandle_80115590_clear(UnkHandle_80115590* self) {
    self->mPtr = NULL;
}

static inline UnkHandle_80115590 UnkHandle_80115590_null(void) {
    UnkHandle_80115590 handle;
    handle.mPtr = NULL;
    return handle;
}

extern u8 lbl_8049D83C[]; /* vtable */
extern void* lbl_8053AF80;
extern const f32 lbl_8053C69C; /* 0.0f */

void* fn_8010E074(void* self); /* base class constructor */
void* fn_801D267C(void* self);
void fn_80458F9C(void* self, u32 fadeCount);

UnkObject_80115590* fn_80115590(UnkObject_80115590* const self) {
    s32 i;

    fn_8010E074(self);
    self->vtable = lbl_8049D83C;
    self->unk_0x230 = 1;
    self->unk_0x231 = 1;
    self->unk_0x232 = 0;
    self->unk_0x233 = 0;
    self->unk_0x234 = 1;
    self->unk_0x238 = 0;
    self->unk_0x23C = 0;
    self->unk_0x240 = 0;
    self->unk_0x244 = 0;
    self->unk_0x248 = 0;
    self->unk_0x24C = 0;
    self->unk_0x250 = lbl_8053C69C;
    self->unk_0x254 = lbl_8053C69C;
    self->unk_0x258 = lbl_8053C69C;
    self->unk_0x25C = lbl_8053C69C;
    self->unk_0x260 = 0;
    fn_801D267C(self->unk_0x264);
    self->unk_0x29C = 0;
    self->unk_0x2A0 = 0;
    self->unk_0x2A4 = 0;
    self->unk_0x2E4 = 0;
    for (i = 0; i < 7; i++) {
    }
    fn_80458F9C(lbl_8053AF80, 60);
    return self;
}
