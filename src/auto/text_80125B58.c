// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x10];
} J3DFrameCtrl; /* size = 0x14 */

/* See fn_801D267C, its constructor. */
typedef struct AnimPlayer {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer; /* size = 0x38 */

/* See fn_8020166C, its constructor. */
typedef struct UnkActor_8020166C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x240];
    /* 0x244 */ AnimPlayer unk_0x244;
    /* 0x27C */ AnimPlayer unk_0x27C;
} UnkActor_8020166C;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049E350[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);

UnkActor_8020166C* fn_80125B58(UnkActor_8020166C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049E350;
        if (&self->unk_0x27C != NULL && &self->unk_0x27C.mFrameCtrl != NULL) {
            self->unk_0x27C.mFrameCtrl.vtable = lbl_8049CC34;
        }
        if (&self->unk_0x244 != NULL && &self->unk_0x244.mFrameCtrl != NULL) {
            self->unk_0x244.mFrameCtrl.vtable = lbl_8049CC34;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
