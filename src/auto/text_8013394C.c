// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
} J3DFrameCtrl;

typedef struct AnimPlayer_8013394C {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer_8013394C;

typedef struct UnkObject_8013394C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x240 - 0x004];
    /* 0x240 */ AnimPlayer_8013394C mAnimPlayer;
    /* 0x268 */ u8 unk_0x268[0x278 - 0x268];
    /* 0x278 */ void* unk_0x278[2];
} UnkObject_8013394C;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049ED30[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

static inline void UnkObject_8013394C_release(UnkObject_8013394C* self) {
    s32 i;

    for (i = 0; i < 2; i++) {
        fn_801EE434(self->unk_0x278[i]);
        self->unk_0x278[i] = NULL;
    }
}

UnkObject_8013394C* fn_8013394C(UnkObject_8013394C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049ED30;
        UnkObject_8013394C_release(self);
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
