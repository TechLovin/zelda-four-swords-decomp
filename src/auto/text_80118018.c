// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
} J3DFrameCtrl;

typedef struct AnimPlayer_801180D0 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
    /* 0x28 */ u8 unk_0x28[0x10];
} AnimPlayer_801180D0;

typedef struct UnkObject_801180D0 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x24C]; /* base class, destroyed by dtor_8010E004 */
    /* 0x250 */ AnimPlayer_801180D0 mAnimPlayer;
    /* 0x288 */ void* unk_0x288[4];
    /* 0x298 */ void* unk_0x298[4];
    /* 0x2A8 */ void* unk_0x2A8;
} UnkObject_801180D0;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049DA0C[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_8010E004(void* self, s16 shouldDelete); /* base class destructor */
void fn_801EE434(void* arg0);

static inline void UnkObject_801180D0_release(UnkObject_801180D0* self) {
    s32 i;

    for (i = 0; i < 4; i++) {
        fn_801EE434(self->unk_0x288[i]);
        self->unk_0x288[i] = NULL;
        fn_801EE434(self->unk_0x298[i]);
        self->unk_0x298[i] = NULL;
        fn_801EE434(self->unk_0x2A8);
        self->unk_0x2A8 = NULL;
    }
}

UnkObject_801180D0* fn_80118018(UnkObject_801180D0* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_8049DA0C;
        for (i = 0; i < 4; i++) {
            fn_801EE434(self->unk_0x288[i]);
            self->unk_0x288[i] = NULL;
            fn_801EE434(self->unk_0x298[i]);
            self->unk_0x298[i] = NULL;
            fn_801EE434(self->unk_0x2A8);
            self->unk_0x2A8 = NULL;
        }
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
