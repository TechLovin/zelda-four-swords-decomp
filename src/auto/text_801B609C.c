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

typedef struct Vec3 {
    f32 x, y, z;
} Vec3;

/* constructed by fn_802003C4 */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ u8 unk_0x4[0x260]; /* starts with the base class, destroyed by dtor_801F593C */
    /* 0x264 */ Vec3 unk_0x264[4];
    /* 0x294 */ JPABaseEmitter* unk_0x294[3];
    /* 0x2A0 */ JPABaseEmitter* unk_0x2A0[20];
} UnkActor;

extern u8 lbl_804A38D4[]; /* vtable */

UnkStruct_8013C824* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
void* dtor_801F593C(void* self, s16 shouldDelete);
void dtor_80084580(void* ptr);

UnkActor* fn_801B609C(UnkActor* self, s16 shouldDelete) {
    s32 i;
    s32 j;

    if (self != NULL) {
        self->vtable = lbl_804A38D4;
        for (i = 0; i < 3; i++) {
            if (self->unk_0x294[i] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
                fn_800EC240(manager, self->unk_0x294[i]);
                self->unk_0x294[i] = NULL;
            }
        }
        for (j = 0; j < 20; j++) {
            if (self->unk_0x2A0[j] != NULL) {
                JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
                fn_800EC240(manager, self->unk_0x2A0[j]);
                self->unk_0x2A0[j] = NULL;
            }
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
