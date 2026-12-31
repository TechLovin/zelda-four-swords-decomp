// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
} J3DFrameCtrl;

typedef struct AnimPlayer_80133624 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer_80133624;

typedef struct UnkObject_80133624 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x250 - 0x004];
    /* 0x250 */ AnimPlayer_80133624 mAnimPlayer;
    /* 0x278 */ u8 unk_0x278[0x288 - 0x278];
    /* 0x288 */ void* unk_0x288;
} UnkObject_80133624;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049EB8C[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_8010E004(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkObject_80133624* fn_80133624(UnkObject_80133624* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049EB8C;
        fn_801EE434(self->unk_0x288);
        self->unk_0x288 = NULL;
        if (&self->mAnimPlayer != NULL && &self->mAnimPlayer.mFrameCtrl != NULL) {
            self->mAnimPlayer.mFrameCtrl.vtable = lbl_8049CC34;
        }
        dtor_8010E004(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
