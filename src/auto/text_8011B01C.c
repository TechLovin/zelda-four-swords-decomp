// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
} J3DFrameCtrl;

typedef struct AnimPlayer_8011B01C {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer_8011B01C;

typedef struct UnkObject_8011B01C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x24C - 0x004];
    /* 0x24C */ void* unk_0x24C;
    /* 0x250 */ void* unk_0x250;
    /* 0x254 */ void* unk_0x254;
    /* 0x258 */ void* unk_0x258;
    /* 0x25C */ AnimPlayer_8011B01C mAnimPlayer;
} UnkObject_8011B01C;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049DB30[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_8010E004(void* self, s16 shouldDelete); /* base class destructor */
void fn_801EE434(void* arg0);

UnkObject_8011B01C* fn_8011B01C(UnkObject_8011B01C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049DB30;
        fn_801EE434(self->unk_0x24C);
        self->unk_0x24C = NULL;
        fn_801EE434(self->unk_0x250);
        self->unk_0x250 = NULL;
        fn_801EE434(self->unk_0x254);
        self->unk_0x254 = NULL;
        fn_801EE434(self->unk_0x258);
        self->unk_0x258 = NULL;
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
