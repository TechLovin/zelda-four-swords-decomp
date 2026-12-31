// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

#pragma cplusplus on
class UnkClass_8036C69C_314 {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkClass_8036C69C_314();
};

struct J3DFrameCtrl {
    /* 0x00 */ void* vtable;
};

struct AnimPlayer_8036C69C {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ J3DFrameCtrl mFrameCtrl;
};

struct UnkObject_8036C69C {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x310];
    /* 0x314 */ UnkClass_8036C69C_314* unk_0x314;
    /* 0x318 */ AnimPlayer_8036C69C mAnimPlayer;
};

extern "C" {
extern u8 lbl_8049CC34[]; /* J3DFrameCtrl vtable */
extern u8 lbl_804AE088[]; /* vtable */

void dtor_80084580(void* ptr); /* operator delete */
void* dtor_8010E004(void* self, s16 shouldDelete); /* base class destructor */
void fn_8036A65C(UnkObject_8036C69C* self);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkObject_8036C69C* fn_8036C69C(UnkObject_8036C69C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AE088;
        if (self->unk_0x314 != 0) {
            delete self->unk_0x314;
        }
        self->unk_0x314 = 0;
        fn_8036A65C(self);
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
#pragma cplusplus reset
