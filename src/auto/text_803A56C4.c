// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
class JKRHeap;
struct JPAEmitterManager;
struct JPABaseEmitter;

/* Any class whose first virtual function is its destructor */
class UnkObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkObject();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
};

class UnkObject2 {
public:
    /* 0x00 */ u8 unk_0x00[8];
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

struct UnkStruct_803A56C4_0x90 {
    /* 0x00 */ u8 unk_0x00[0x18];
    /* 0x18 */ UnkObject2* unk_0x18;
}; // size 0x1C

class UnkStruct_803A56C4 {
public:
    /* 0x000 */ void* vtable;
    /* 0x004 */ UnkObject* unk_0x004;
    /* 0x008 */ UnkObject* unk_0x008;
    /* 0x00C */ UnkObject* unk_0x00C;
    /* 0x010 */ UnkObject* unk_0x010;
    /* 0x014 */ UnkObject* unk_0x014;
    /* 0x018 */ UnkObject* unk_0x018;
    /* 0x01C */ UnkObject* unk_0x01C;
    /* 0x020 */ UnkObject* unk_0x020;
    /* 0x024 */ UnkObject* unk_0x024;
    /* 0x028 */ JPABaseEmitter* unk_0x028[3];
    /* 0x034 */ JPABaseEmitter* unk_0x034[4];
    /* 0x044 */ JPABaseEmitter* unk_0x044;
    /* 0x048 */ UnkObject* unk_0x048;
    /* 0x04C */ u8 unk_0x04C[0x6C - 0x4C];
    /* 0x06C */ s16 unk_0x06C;
    /* 0x06E */ u8 unk_0x06E[0x90 - 0x6E];
    /* 0x090 */ UnkStruct_803A56C4_0x90 unk_0x090[4];
    /* 0x100 */ JKRHeap* mHeap;
};

struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
};

struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[8];
    /* 0x008 */ JKRHeap* unk_0x008;
    /* 0x00C */ u8 unk_0x00C[0x18];
    /* 0x024 */ UnkObject* unk_0x024;
    /* 0x028 */ u8 unk_0x028[0x32C];
}; // size 0x354

extern "C" {
extern u8 lbl_804AF820[]; /* UnkStruct_803A56C4 vtable */
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_803A56C4* lbl_8053AD88;

s32 fn_80083A68(JKRHeap* heap);  /* JKRHeap::getTotalFreeSize */
void fn_8008383C(JKRHeap* heap); /* virtual call, probably JKRHeap::freeAll */
void dtor_80084580(void* ptr);   /* operator delete */
void fn_800EC188(JPAEmitterManager* self);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_80427D94(UnkObject* self);
}

extern "C" UnkStruct_803A56C4* fn_803A56C4(UnkStruct_803A56C4* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804AF820;
        fn_80083A68(lbl_80529DEC.unk_0x008);
        for (s32 i = 0; i < 4; i++) {
            if (self->unk_0x090[i].unk_0x18 != NULL) {
                delete self->unk_0x090[i].unk_0x18;
            }
        }
        if (self->unk_0x06C != 0) {
            fn_80427D94(self->unk_0x048);
            self->unk_0x06C = 0;
        }
        for (s32 i = 0; i < 3; i++) {
            if (self->unk_0x028[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;

                fn_800EC240(manager, self->unk_0x028[i]);
                self->unk_0x028[i] = 0;
            }
        }
        for (s32 i = 0; i < 4; i++) {
            if (self->unk_0x034[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;

                fn_800EC240(manager, self->unk_0x034[i]);
                self->unk_0x034[i] = 0;
            }
        }
        if (self->unk_0x044 != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;

            fn_800EC240(manager, self->unk_0x044);
            self->unk_0x044 = 0;
        }
        fn_800EC188(fn_8013C824()->unk_0x0C);
        fn_8008383C(self->mHeap);
        delete self->unk_0x004;
        self->unk_0x004 = 0;
        delete self->unk_0x024;
        self->unk_0x024 = 0;
        delete self->unk_0x008;
        self->unk_0x008 = 0;
        delete self->unk_0x048;
        self->unk_0x048 = 0;
        delete self->unk_0x00C;
        self->unk_0x00C = 0;
        delete self->unk_0x010;
        self->unk_0x010 = 0;
        delete self->unk_0x014;
        self->unk_0x014 = 0;
        delete self->unk_0x018;
        self->unk_0x018 = 0;
        delete self->unk_0x01C;
        self->unk_0x01C = 0;
        delete self->unk_0x020;
        self->unk_0x020 = 0;
        lbl_80529DEC.unk_0x024->unkVirtual_0x24();
        lbl_8053AD88 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
