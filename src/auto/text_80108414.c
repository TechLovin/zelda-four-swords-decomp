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

/* See fn_801087F4, its constructor. */
typedef struct UnkActor_80108414 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ AnimPlayer unk_0x238;
} UnkActor_80108414;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049CD48[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);

UnkActor_80108414* fn_80108414(UnkActor_80108414* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049CD48;
        if (&self->unk_0x238 != NULL && &self->unk_0x238.mFrameCtrl != NULL) {
            self->unk_0x238.mFrameCtrl.vtable = lbl_8049CC34;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
