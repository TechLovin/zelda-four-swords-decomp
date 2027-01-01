// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class J2DScreen {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~J2DScreen();
};

class J2DPicture {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~J2DPicture();
};

/* A layout pane and its movement (see fn_80402940); the class is a guess: only the virtual destructor is known */
class UnkPane {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkPane();
};

struct JKRHeap;
struct JPAEmitterManager;

struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 mMaxFrame;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mStatus;

    void becomeInvalidEmitter() {
        mStatus |= 1;
        mMaxFrame = 1;
    }
}; /* only the start is known */

struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
}; /* only the start is known */

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ JKRHeap* unk_0x08;
}; /* only the start is known */

/* The object lbl_8053ADC0 points to; it's larger than this (see text_803D8670.c) */
struct UnkClass_803D901C {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J2DScreen* unk_0x04;
    /* 0x08 */ J2DScreen* unk_0x08;
    /* 0x0C */ u8 unk_0x0C[0x10 - 0x0C];
    /* 0x10 */ UnkPane* unk_0x10;
    /* 0x14 */ u8 unk_0x14[0x18 - 0x14];
    /* 0x18 */ UnkPane* unk_0x18;
    /* 0x1C */ J2DPicture* mPicture;
    /* 0x20 */ UnkPane* unk_0x20;
    /* 0x24 */ UnkPane* unk_0x24[2];
    /* 0x2C */ UnkPane* unk_0x2C;
    /* 0x30 */ UnkPane* unk_0x30;
    /* 0x34 */ UnkPane* unk_0x34[4];
    /* 0x44 */ UnkPane* unk_0x44;
    /* 0x48 */ u8 unk_0x48[0x4C - 0x48];
    /* 0x4C */ JPABaseEmitter* mEmitters[3];
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_804B03D8[]; /* UnkClass_803D901C vtable */
extern UnkClass_803D901C* lbl_8053ADC0; /* the only instance */

s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */
void dtor_80084580(void* ptr); /* operator delete */
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkClass_803D901C* fn_803D8D74(UnkClass_803D901C* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B03D8;
        fn_80083A68(lbl_80529DEC.unk_0x08);
        if (self->mEmitters[0] != NULL) {
            self->mEmitters[0]->becomeInvalidEmitter();
            self->mEmitters[0] = 0;
        }
        for (s32 i = 1; i < 3; i++) {
            if (self->mEmitters[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                fn_800EC240(manager, self->mEmitters[i]);
                self->mEmitters[i] = 0;
            }
        }
        delete self->unk_0x04;
        self->unk_0x04 = 0;
        delete self->unk_0x08;
        self->unk_0x08 = 0;
        delete self->mPicture;
        self->mPicture = 0;
        delete self->unk_0x20;
        self->unk_0x20 = 0;
        for (s32 i = 0; i < 2; i++) {
            delete self->unk_0x24[i];
            self->unk_0x24[i] = 0;
        }
        delete self->unk_0x2C;
        self->unk_0x2C = 0;
        delete self->unk_0x30;
        self->unk_0x30 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x34[i];
            self->unk_0x34[i] = 0;
        }
        delete self->unk_0x44;
        self->unk_0x44 = 0;
        delete self->unk_0x10;
        self->unk_0x10 = 0;
        delete self->unk_0x18;
        self->unk_0x18 = 0;
        lbl_8053ADC0 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
