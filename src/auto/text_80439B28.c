// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

#pragma cplusplus on
/* Any class whose first virtual function is its destructor */
class UnkObject {
public:
    /* vtable pointer at 0x00 */
    /* 0x08 */ virtual ~UnkObject();
};

class JPAEmitterManager;
class JPABaseEmitter;

extern "C" void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */

class UnkStruct_8053AB10_0x28 {
public:
    void forceDeleteEmitter(JPABaseEmitter* emitter) { fn_800EC240(unk_0x0C, emitter); }

    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
};

/* The object lbl_8053AEC8 points to */
class UnkStruct_8053AEC8 {
public:
    /* 0x00 */ void* vtable;
    /* 0x04 */ UnkObject* unk_0x04;
    /* 0x08 */ UnkObject* unk_0x08;
    /* 0x0C */ JPABaseEmitter* unk_0x0C[8];
    /* 0x2C */ JPABaseEmitter* unk_0x2C;
    /* 0x30 */ JPABaseEmitter* unk_0x30;
    /* 0x34 */ UnkObject* unk_0x34;
};

extern "C" {
extern u8 lbl_804B17A0[]; /* UnkStruct_8053AEC8 vtable */
extern UnkStruct_8053AEC8* lbl_8053AEC8;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
void dtor_80084580(void* ptr); /* operator delete */
}

static inline void deleteEmitter(JPABaseEmitter** emitter) {
    if (*emitter != 0) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, *emitter);
        *emitter = 0;
    }
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" UnkStruct_8053AEC8* fn_80439B28(UnkStruct_8053AEC8* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804B17A0;
        delete self->unk_0x04;
        self->unk_0x04 = 0;
        delete self->unk_0x08;
        self->unk_0x08 = 0;
        delete self->unk_0x34;
        self->unk_0x34 = 0;
        for (s32 i = 0; i < 8; i++) {
            if (self->unk_0x0C[i] != 0) {
                UnkStruct_8053AB10_0x28* particle = fn_8013C824();
                fn_800EC240(particle->unk_0x0C, self->unk_0x0C[i]);
                self->unk_0x0C[i] = 0;
            }
        }
        if (self->unk_0x2C != 0) {
            UnkStruct_8053AB10_0x28* particle = fn_8013C824();
            fn_800EC240(particle->unk_0x0C, self->unk_0x2C);
            self->unk_0x2C = 0;
        }
        if (self->unk_0x30 != 0) {
            UnkStruct_8053AB10_0x28* particle = fn_8013C824();
            fn_800EC240(particle->unk_0x0C, self->unk_0x30);
            self->unk_0x30 = 0;
        }
        lbl_8053AEC8 = 0;
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
