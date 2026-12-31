// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
} J3DFrameCtrl;

typedef struct AnimPlayer_80127AAC {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer_80127AAC;

typedef struct UnkObject_80127AAC {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x27C - 0x004];
    /* 0x27C */ AnimPlayer_80127AAC mAnimPlayer;
    /* 0x2A4 */ u8 unk_0x2A4[0x37C - 0x2A4];
    /* 0x37C */ void* unk_0x37C;
    /* 0x380 */ void* unk_0x380;
} UnkObject_80127AAC;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049E424[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkObject_80127AAC* fn_80127AAC(UnkObject_80127AAC* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049E424;
        fn_801EE434(self->unk_0x37C);
        fn_801EE434(self->unk_0x380);
        self->unk_0x37C = NULL;
        self->unk_0x380 = NULL;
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
