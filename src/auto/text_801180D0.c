// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkObject_801180D0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C]; /* base class, built by fn_8010E074 */
    /* 0x230 */ u8 unk_0x230;
    /* 0x231 */ u8 unk_0x231;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ s32 unk_0x238;
    /* 0x23C */ f32 unk_0x23C;
    /* 0x240 */ f32 unk_0x240;
    /* 0x244 */ u8 unk_0x244[0xC];
    /* 0x250 */ u8 unk_0x250[0x38]; /* AnimPlayer, constructed by fn_801D267C */
    /* 0x288 */ s32 unk_0x288[4];
    /* 0x298 */ s32 unk_0x298[4];
    /* 0x2A8 */ s32 unk_0x2A8;
} UnkObject_801180D0;

extern u8 lbl_8049DA0C[]; /* vtable */
extern const f32 lbl_8053C75C;

void* fn_8010E074(void* self); /* base class constructor */
void* fn_801D267C(void* self);

UnkObject_801180D0* fn_801180D0(UnkObject_801180D0* self) {
    s32 i;

    fn_8010E074(self);
    self->vtable = lbl_8049DA0C;
    self->unk_0x230 = 0;
    self->unk_0x231 = 0;
    self->unk_0x234 = 0;
    self->unk_0x238 = -1;
    self->unk_0x23C = lbl_8053C75C;
    self->unk_0x240 = lbl_8053C75C;
    fn_801D267C(self->unk_0x250);
    self->unk_0x2A8 = 0;
    for (i = 0; i < 4; i++) {
        self->unk_0x288[i] = 0;
        self->unk_0x298[i] = 0;
    }
    return self;
}
