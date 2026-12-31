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

/* same class as UnkActor_8020097C (text_8020097C.c), which constructs it */
typedef struct UnkActor_80366D44 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x230]; /* starts with the base class, destroyed by dtor_801F593C */
    /* 0x234 */ s32 unk_0x234;
    /* 0x238 */ u8 unk_0x238[0xC8];
    /* 0x300 */ JPABaseEmitter* unk_0x300;
    /* 0x304 */ JPABaseEmitter* unk_0x304;
    /* 0x308 */ JPABaseEmitter* unk_0x308;
    /* 0x30C */ JPABaseEmitter* unk_0x30C[4];
} UnkActor_80366D44;

extern u8 lbl_804ADF28[]; /* vtable */

UnkStruct_8013C824* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void* dtor_801F593C(void* self, s16 shouldDelete);
void dtor_80084580(void* ptr);

static inline void UnkActor_80366D44_deleteEmitters(UnkActor_80366D44* self) {
    s32 i;

    if (self->unk_0x234 == 3) {
        if (self->unk_0x300 != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
            fn_800EC240(manager, self->unk_0x300);
            self->unk_0x300 = NULL;
        }
    }
    if (self->unk_0x234 == 0x10) {
        if (self->unk_0x304 != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
            fn_800EC240(manager, self->unk_0x304);
            self->unk_0x304 = NULL;
        }
        if (self->unk_0x308 != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
            fn_800EC240(manager, self->unk_0x308);
            self->unk_0x308 = NULL;
        }
        for (i = 0; i < 4; i++) {
            if (self->unk_0x30C[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
                fn_800EC240(manager, self->unk_0x30C[i]);
                self->unk_0x30C[i] = NULL;
            }
        }
    }
}

#pragma cplusplus on
extern "C" UnkActor_80366D44* fn_80366D44(UnkActor_80366D44* self, s16 shouldDelete) {
    if (self != NULL) {
        self->vtable = lbl_804ADF28;
        if (self->unk_0x234 == 3) {
            if (self->unk_0x300 != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
                fn_800EC240(manager, self->unk_0x300);
                self->unk_0x300 = 0;
            }
        }
        if (self->unk_0x234 == 0x10) {
            if (self->unk_0x304 != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
                fn_800EC240(manager, self->unk_0x304);
                self->unk_0x304 = 0;
            }
            if (self->unk_0x308 != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
                fn_800EC240(manager, self->unk_0x308);
                self->unk_0x308 = 0;
            }
            for (s32 i = 0; i < 4; i++) {
                if (self->unk_0x30C[i] != NULL) {
                    JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
                    fn_800EC240(manager, self->unk_0x30C[i]);
                    self->unk_0x30C[i] = 0;
                }
            }
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
#pragma cplusplus reset
