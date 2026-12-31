// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8013C824 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JPAEmitterManager* mEmitterManager;
} UnkStruct_8013C824;

typedef struct UnkStruct_8036F880 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x254]; /* starts with the base class, destroyed by dtor_801F593C */
    /* 0x258 */ JPABaseEmitter* mEmitters[20];
    /* 0x2A8 */ JPABaseEmitter* unk_0x2A8;
} UnkStruct_8036F880;

extern u8 lbl_804AE338[]; /* vtable */

UnkStruct_8013C824* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void* dtor_801F593C(void* self, s16 shouldDelete);
void dtor_80084580(void* ptr);

UnkStruct_8036F880* fn_8036F880(UnkStruct_8036F880* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804AE338;
        for (i = 0; i < 20; i++) {
            if (self->mEmitters[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
                fn_800EC240(manager, self->mEmitters[i]);
                self->mEmitters[i] = NULL;
            }
        }
        if (self->unk_0x2A8 != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
            fn_800EC240(manager, self->unk_0x2A8);
            self->unk_0x2A8 = NULL;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
