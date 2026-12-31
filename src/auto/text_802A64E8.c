// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkActor_802A64E8 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x004[0x2B0]; /* base class, destroyed by dtor_801F593C */
    /* 0x2B4 */ JPABaseEmitter* unk_0x2B4[4];
    /* 0x2C4 */ JPABaseEmitter* unk_0x2C4[4];
    /* 0x2D4 */ JPABaseEmitter* unk_0x2D4[4];
    /* 0x2E4 */ JPABaseEmitter* unk_0x2E4[4];
    /* 0x2F4 */ JPABaseEmitter* unk_0x2F4[4];
} UnkActor_802A64E8;

extern u8 lbl_804A7EB0[]; /* vtable */

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
void* dtor_801F593C(void* self, s16 shouldDelete); /* base class destructor */
void dtor_80084580(void* ptr); /* operator delete */

UnkActor_802A64E8* fn_802A64E8(UnkActor_802A64E8* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A7EB0;
        for (i = 0; i < 4; i++) {
            if (self->unk_0x2B4[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                fn_800EC240(manager, self->unk_0x2B4[i]);
            }
            if (self->unk_0x2C4[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                fn_800EC240(manager, self->unk_0x2C4[i]);
            }
            if (self->unk_0x2D4[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                fn_800EC240(manager, self->unk_0x2D4[i]);
            }
            if (self->unk_0x2E4[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                fn_800EC240(manager, self->unk_0x2E4[i]);
            }
            if (self->unk_0x2F4[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                fn_800EC240(manager, self->unk_0x2F4[i]);
            }
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
