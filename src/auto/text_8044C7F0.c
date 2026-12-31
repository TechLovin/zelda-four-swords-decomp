// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ s32 unk_0x24;
    /* 0x28 */ u8 unk_0x28[0xCC];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

typedef struct UnkStruct_8013C824 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JPAEmitterManager* mEmitterManager;
} UnkStruct_8013C824;

typedef struct UnkStruct_8044C7F0 {
    /* 0x00 */ u8 unk_0x00[0x6C];
    /* 0x6C */ JPABaseEmitter* unk_0x6C[7];
    /* 0x88 */ JPABaseEmitter* unk_0x88[7];
    /* 0xA4 */ JPABaseEmitter* unk_0xA4[3];
    /* 0xB0 */ JPABaseEmitter* unk_0xB0[4];
    /* 0xC0 */ JPABaseEmitter* unk_0xC0[3];
} UnkStruct_8044C7F0;

UnkStruct_8013C824* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter

void fn_8044C7F0(UnkStruct_8044C7F0* self) {
    JPABaseEmitter* emitter;
    int i;
    int j;
    int k;

    for (i = 0; i < 7; i++) {
        emitter = self->unk_0x6C[i];
        if (emitter != NULL) {
            emitter->mStatus |= 1;
            emitter->unk_0x24 = 1;
            self->unk_0x6C[i] = NULL;
        }
        emitter = self->unk_0x88[i];
        if (emitter != NULL) {
            emitter->mStatus |= 1;
            emitter->unk_0x24 = 1;
            self->unk_0x88[i] = NULL;
        }
    }
    for (j = 0; j < 4; j++) {
        emitter = self->unk_0xB0[j];
        if (emitter != NULL) {
            emitter->mStatus |= 1;
            emitter->unk_0x24 = 1;
            self->unk_0xB0[j] = NULL;
        }
    }
    for (k = 0; k < 3; k++) {
        if (self->unk_0xA4[k] != NULL) {
            UnkStruct_8013C824* particle = fn_8013C824();
            fn_800EC240(particle->mEmitterManager, self->unk_0xA4[k]);
            self->unk_0xA4[k] = NULL;
        }
        if (self->unk_0xC0[k] != NULL) {
            UnkStruct_8013C824* particle = fn_8013C824();
            fn_800EC240(particle->mEmitterManager, self->unk_0xC0[k]);
            self->unk_0xC0[k] = NULL;
        }
    }
}
