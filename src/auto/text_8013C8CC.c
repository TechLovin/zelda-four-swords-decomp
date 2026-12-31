// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkEmitterManager_8013C8CC {
    /* 0x0000 */ u8 unk_0x0[0x4010];
    /* 0x4010 */ JPABaseEmitter* mEmitters[25];
    /* 0x4074 */ u16 mEmitterIds[25]; // length inferred from mEmitters
    /* 0x40A6 */ u8 unk_0x40A6[0x66];
    /* 0x410C */ s32 mEmitterCount;
} UnkEmitterManager_8013C8CC;

void fn_800EB7B8(JPABaseEmitter* self); // JPABaseEmitter::deleteAllParticle

void fn_8013C8CC(UnkEmitterManager_8013C8CC* self) {
    s32 i;

    for (i = 0; i < self->mEmitterCount; i++) {
        if (self->mEmitterIds[i] == 0x349 || self->mEmitterIds[i] == 0x34A || self->mEmitterIds[i] == 0x34B) {
            fn_800EB7B8(self->mEmitters[i]);
        }
    }
}
