// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x10];
} J3DFrameCtrl;

typedef struct AnimPlayer_80116B08 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
} AnimPlayer_80116B08;

/* Constructed by fn_80116BE8. */
typedef struct UnkActor_80116B08 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x238 - 0x004];
    /* 0x238 */ AnimPlayer_80116B08 unk_0x238;
    /* 0x270 */ AnimPlayer_80116B08 unk_0x270;
    /* 0x2A8 */ u8 unk_0x2A8[0x6C]; /* member object destroyed by dtor_801EB8CC */
    /* 0x314 */ void* unk_0x314;
    /* 0x318 */ void* unk_0x318;
    /* 0x31C */ s32 unk_0x31C;
    /* 0x320 */ s32 unk_0x320;
    /* 0x324 */ s32 unk_0x324;
    /* 0x328 */ s32 unk_0x328;
    /* 0x32C */ s32 unk_0x32C;
} UnkActor_80116B08;

extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_8049D940[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_8010E004(void* self, s16 shouldDelete); /* base class destructor */
void* dtor_801EB8CC(void* self, s16 shouldDelete);
void fn_801EE434(void* arg0);

UnkActor_80116B08* fn_80116B08(UnkActor_80116B08* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_8049D940;
        self->unk_0x31C = 0;
        self->unk_0x320 = 0;
        self->unk_0x324 = 0;
        self->unk_0x328 = 0;
        self->unk_0x32C = 0;
        fn_801EE434(self->unk_0x314);
        self->unk_0x314 = NULL;
        fn_801EE434(self->unk_0x318);
        self->unk_0x318 = NULL;
        dtor_801EB8CC(self->unk_0x2A8, -1);
        if (&self->unk_0x270 != NULL && &self->unk_0x270.mFrameCtrl != NULL) {
            self->unk_0x270.mFrameCtrl.vtable = lbl_8049CC34;
        }
        if (&self->unk_0x238 != NULL && &self->unk_0x238.mFrameCtrl != NULL) {
            self->unk_0x238.mFrameCtrl.vtable = lbl_8049CC34;
        }
        dtor_8010E004(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
