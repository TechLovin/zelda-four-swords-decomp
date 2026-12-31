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

typedef struct UnkActor_80124740 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x22C];
    /* 0x230 */ AnimPlayer mAnimPlayer;
} UnkActor_80124740;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049E0C8[]; /* vtable */
extern s32 lbl_80539F30;  /* set to -1 when the actor is destroyed */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);

UnkActor_80124740* fn_80124740(UnkActor_80124740* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049E0C8;
        lbl_80539F30 = -1;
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
