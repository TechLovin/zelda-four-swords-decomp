// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class J2DPicture {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~J2DPicture();
};

class UnkCallBack_803B82FC {
public:
    /* 0x00 */ u8 unk_0x00[0x8];
    /* vtable pointer at 0x08 */
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual ~UnkCallBack_803B82FC();
}; /* only the start is known */

struct JKRHeap;
struct JPABaseEmitter;
struct JPAEmitterManager;

struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
};

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ JKRHeap* unk_0x08;
}; /* only the start is known */

/* The object lbl_8053ADA8 points to; it's larger than this (see text_803B7E64.c) */
struct UnkStruct_8053ADA8 {
    /* 0x00 */ void* vtable;
    /* 0x04 */ J2DPicture* mPicture;
    /* 0x08 */ u8 unk_0x08[0x14];
    /* 0x1C */ UnkCallBack_803B82FC* unk_0x1C;
    /* 0x20 */ UnkCallBack_803B82FC* unk_0x20;
    /* 0x24 */ JPABaseEmitter* mEmitters[50];
};

extern "C" {
extern UnkStruct_80529DEC lbl_80529DEC;
extern u8 lbl_804AFAB0[]; /* UnkStruct_8053ADA8 vtable */
extern UnkStruct_8053ADA8* lbl_8053ADA8;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
s32 fn_80083A68(JKRHeap* heap); /* JKRHeap::getTotalFreeSize */
void dtor_80084580(void* ptr); /* operator delete */
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053ADA8* fn_803B82FC(UnkStruct_8053ADA8* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AFAB0;
        for (s32 i = 0; i < 50; i++) {
            if (self->mEmitters[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                fn_800EC240(manager, self->mEmitters[i]);
                self->mEmitters[i] = 0;
            }
        }
        fn_80083A68(lbl_80529DEC.unk_0x08);
        delete self->mPicture;
        self->mPicture = 0;
        delete self->unk_0x1C;
        self->unk_0x1C = 0;
        delete self->unk_0x20;
        self->unk_0x20 = 0;
        lbl_8053ADA8 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
