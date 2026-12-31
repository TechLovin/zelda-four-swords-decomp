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

/* See fn_80201CA4, its constructor. */
typedef struct UnkActor_8011CEC8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x270];
    /* 0x274 */ AnimPlayer unk_0x274;
} UnkActor_8011CEC8;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049DD68[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_8010E004(void* self, s16 shouldDelete); /* base class destructor */

UnkActor_8011CEC8* fn_8011CEC8(UnkActor_8011CEC8* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049DD68;
        if (&self->unk_0x274 != NULL && &self->unk_0x274.mFrameCtrl != NULL) {
            self->unk_0x274.mFrameCtrl.vtable = lbl_8049CC34;
        }
        dtor_8010E004(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
