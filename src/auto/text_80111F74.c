// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x10];
} J3DFrameCtrl;

typedef struct AnimPlayer_80111F74 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer_80111F74;

typedef struct UnkActor_80111F74 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x2F4 - 0x004];
    /* 0x2F4 */ AnimPlayer_80111F74 unk_0x2F4;
    /* 0x32C */ AnimPlayer_80111F74 unk_0x32C;
    /* 0x364 */ void* unk_0x364;
    /* 0x368 */ void* unk_0x368;
    /* 0x36C */ void* unk_0x36C;
    /* 0x370 */ void* unk_0x370[4];
    /* 0x380 */ void* unk_0x380[2];
} UnkActor_80111F74;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049D208[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_8010E004(void* self, s16 shouldDelete); /* base class destructor */
void fn_801EE434(void* arg0);

UnkActor_80111F74* fn_80111F74(UnkActor_80111F74* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_8049D208;
        fn_801EE434(self->unk_0x364);
        self->unk_0x364 = NULL;
        fn_801EE434(self->unk_0x368);
        self->unk_0x368 = NULL;
        fn_801EE434(self->unk_0x36C);
        self->unk_0x36C = NULL;
        for (i = 0; i < 4; i++) {
            fn_801EE434(self->unk_0x370[i]);
            self->unk_0x370[i] = NULL;
            if (i < 2) {
                fn_801EE434(self->unk_0x380[i]);
                self->unk_0x380[i] = NULL;
            }
        }
        if (&self->unk_0x32C != NULL && &self->unk_0x32C.mFrameCtrl != NULL) {
            self->unk_0x32C.mFrameCtrl.vtable = lbl_8049CC34;
        }
        if (&self->unk_0x2F4 != NULL && &self->unk_0x2F4.mFrameCtrl != NULL) {
            self->unk_0x2F4.mFrameCtrl.vtable = lbl_8049CC34;
        }
        dtor_8010E004(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
