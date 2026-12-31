// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
} J3DFrameCtrl;

typedef struct AnimPlayer_8011342C {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer_8011342C;

typedef struct UnkObject_8011342C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x260 - 0x004];
    /* 0x260 */ AnimPlayer_8011342C mAnimPlayer;
    /* 0x288 */ u8 unk_0x288[0x298 - 0x288];
    /* 0x298 */ void* unk_0x298;
    /* 0x29C */ void* unk_0x29C;
    /* 0x2A0 */ void* unk_0x2A0;
} UnkObject_8011342C;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049D740[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_8010E004(void* self, s16 shouldDelete); /* base class destructor */
void fn_801EE434(void* arg0);

UnkObject_8011342C* fn_8011342C(UnkObject_8011342C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049D740;
        fn_801EE434(self->unk_0x298);
        self->unk_0x298 = NULL;
        fn_801EE434(self->unk_0x29C);
        self->unk_0x29C = NULL;
        fn_801EE434(self->unk_0x2A0);
        self->unk_0x2A0 = NULL;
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
