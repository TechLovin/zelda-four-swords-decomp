// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class JKRHeap;
class JPAEmitterManager;

/* Any class whose first virtual function is its destructor */
class UnkObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkObject();
};

/* Class with its vtable pointer at 0x08 and its destructor at vtable offset 0x30 */
class UnkObject2 {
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
    /* 0x30 */ virtual ~UnkObject2();
};

struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xF4 - 0x28];
    /* 0xF4 */ u32 mFlags;

    void becomeInvalidEmitter() {
        mFlags |= 1;
        unk_0x24 = 1;
    }
}; /* only the start is known */

class UnkStruct_803B6D04 {
public:
    /* 0x000 */ void* vtable;
    /* 0x004 */ UnkObject* unk_0x004[3];
    /* 0x010 */ UnkObject* unk_0x010[3];
    /* 0x01C */ UnkObject* unk_0x01C;
    /* 0x020 */ UnkObject* unk_0x020;
    /* 0x024 */ UnkObject* unk_0x024[3];
    /* 0x030 */ u8 unk_0x030[0x170 - 0x30];
    /* 0x170 */ UnkObject* unk_0x170;
    /* 0x174 */ UnkObject2* unk_0x174[4];
    /* 0x184 */ UnkObject2* unk_0x184;
    /* 0x188 */ JPABaseEmitter* unk_0x188[4];
    /* 0x198 */ JPABaseEmitter* unk_0x198[4];
    /* 0x1A8 */ JPABaseEmitter* unk_0x1A8[4];
    /* 0x1B8 */ JPABaseEmitter* unk_0x1B8[4];
    /* 0x1C8 */ JPABaseEmitter* unk_0x1C8[30];
};

struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
}; /* only the start is known */

struct UnkStruct_80529DEC {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ JKRHeap* unk_0x08;
}; /* only the start is known */

extern "C" {
extern u8 lbl_804AF9A0[]; /* UnkStruct_803B6D04 vtable */
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_803B6D04* lbl_8053ADA0; /* the only instance */

s32 fn_80083A68(JKRHeap* heap);                                     /* JKRHeap::getTotalFreeSize */
void dtor_80084580(void* ptr);                                      /* operator delete */
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
UnkStruct_8053AB10_0x28* fn_8013C824(void);
}

static inline void deleteEmitter(JPABaseEmitter** emitter) {
    JPABaseEmitter* e = *emitter;
    if (e != NULL) {
        e->mFlags |= 1;
        e->unk_0x24 = 1;
        *emitter = 0;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_803B6D04* fn_803B6D04(UnkStruct_803B6D04* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AF9A0;
        for (s32 i = 0; i < 30; i++) {
            if (self->unk_0x1C8[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                fn_800EC240(manager, self->unk_0x1C8[i]);
                self->unk_0x1C8[i] = 0;
            }
        }
        for (s32 i = 0; i < 4; i++) {
            if (self->unk_0x1A8[i] != NULL) {
                self->unk_0x1A8[i]->becomeInvalidEmitter();
                self->unk_0x1A8[i] = 0;
            }
            if (self->unk_0x188[i] != NULL) {
                self->unk_0x188[i]->becomeInvalidEmitter();
                self->unk_0x188[i] = 0;
            }
            if (self->unk_0x198[i] != NULL) {
                self->unk_0x198[i]->becomeInvalidEmitter();
                self->unk_0x198[i] = 0;
            }
            if (self->unk_0x1B8[i] != NULL) {
                self->unk_0x1B8[i]->becomeInvalidEmitter();
                self->unk_0x1B8[i] = 0;
            }
        }
        fn_80083A68(lbl_80529DEC.unk_0x08);
        for (s32 i = 0; i < 3; i++) {
            delete self->unk_0x004[i];
            self->unk_0x004[i] = 0;
            delete self->unk_0x010[i];
            self->unk_0x010[i] = 0;
        }
        delete self->unk_0x020;
        self->unk_0x020 = 0;
        delete self->unk_0x01C;
        self->unk_0x01C = 0;
        for (s32 i = 0; i < 3; i++) {
            delete self->unk_0x024[i];
            self->unk_0x024[i] = 0;
        }
        delete self->unk_0x170;
        self->unk_0x170 = 0;
        for (s32 i = 0; i < 4; i++) {
            delete self->unk_0x174[i];
            self->unk_0x174[i] = 0;
        }
        delete self->unk_0x184;
        self->unk_0x184 = 0;
        lbl_8053ADA0 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
