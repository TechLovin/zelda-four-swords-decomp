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

/* See fn_801D0F40, its constructor. */
typedef struct UnkActor_801B7E1C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x26C];
    /* 0x270 */ AnimPlayer mAnimPlayer;
} UnkActor_801B7E1C;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_804A4808[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);

UnkActor_801B7E1C* dtor_801B7E1C(UnkActor_801B7E1C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804A4808;
        if (&self->mAnimPlayer != NULL && &self->mAnimPlayer.mFrameCtrl != NULL) {
            self->mAnimPlayer.mFrameCtrl.vtable = lbl_8049CC34;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
