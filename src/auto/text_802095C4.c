// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct UnkActor_802095C4 {
    /* 0x000 */ const void* vtable;
    /* 0x004 */ u8 unk_0x4[0x33C]; /* includes the base class, built by fn_80207AC0 */
    /* 0x340 */ s32 unk_0x340;
    /* 0x344 */ s32 unk_0x344;
    /* 0x348 */ s32 unk_0x348;
    /* 0x34C */ s32 unk_0x34C;
    /* 0x350 */ f32 unk_0x350;
    /* 0x354 */ f32 unk_0x354;
    /* 0x358 */ s32 unk_0x358;
    /* 0x35C */ s16 unk_0x35C;
    /* 0x35E */ s16 unk_0x35E;
    /* 0x360 */ f32 unk_0x360;
    /* 0x364 */ f32 unk_0x364;
    /* 0x368 */ f32 unk_0x368;
    /* 0x36C */ f32 unk_0x36C;
} UnkActor_802095C4;

extern const u32 lbl_804A5C88[]; /* vtable */
extern const f32 lbl_8053F918;

void* fn_80207AC0(void* self); /* base constructor */

UnkActor_802095C4* fn_802095C4(UnkActor_802095C4* self) {
    fn_80207AC0(self);
    self->vtable = lbl_804A5C88;
    self->unk_0x340 = 0;
    self->unk_0x344 = 0;
    self->unk_0x348 = 0;
    self->unk_0x34C = 0;
    self->unk_0x350 = lbl_8053F918;
    self->unk_0x354 = lbl_8053F918;
    self->unk_0x358 = 0;
    self->unk_0x35C = -0x8000;
    self->unk_0x35E = 0;
    self->unk_0x360 = lbl_8053F918;
    self->unk_0x364 = lbl_8053F918;
    self->unk_0x368 = lbl_8053F918;
    self->unk_0x36C = lbl_8053F918;
    return self;
}
