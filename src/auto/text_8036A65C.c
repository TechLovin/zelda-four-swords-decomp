// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8013C824 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JPAEmitterManager* mEmitterManager;
} UnkStruct_8013C824;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x350];
    /* 0x350 */ JPABaseEmitter* unk_0x350;
    /* 0x354 */ JPABaseEmitter* unk_0x354;
    /* 0x358 */ JPABaseEmitter* unk_0x358;
    /* 0x35C */ JPABaseEmitter* unk_0x35C[7];
    /* 0x378 */ JPABaseEmitter* unk_0x378[3];
    /* 0x384 */ JPABaseEmitter* unk_0x384[5];
    /* 0x398 */ JPABaseEmitter* unk_0x398;
    /* 0x39C */ JPABaseEmitter* unk_0x39C[6];
    /* 0x3B4 */ JPABaseEmitter* unk_0x3B4[2];
    /* 0x3BC */ JPABaseEmitter* unk_0x3BC[6];
    /* 0x3D4 */ JPABaseEmitter* unk_0x3D4[6];
    /* 0x3EC */ JPABaseEmitter* unk_0x3EC[5];
    /* 0x400 */ JPABaseEmitter* unk_0x400[5];
} UnkActor;

UnkStruct_8013C824* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter

#define DELETE_EMITTER(emitter)                                      \
    if ((emitter) != NULL) {                                         \
        JPAEmitterManager* manager = fn_8013C824()->mEmitterManager; \
        fn_800EC240(manager, (emitter));                             \
        (emitter) = NULL;                                            \
    }

void fn_8036A65C(UnkActor* self) {
    s32 i;

    DELETE_EMITTER(self->unk_0x350);
    DELETE_EMITTER(self->unk_0x354);
    DELETE_EMITTER(self->unk_0x358);
    DELETE_EMITTER(self->unk_0x398);

    for (i = 0; i < 7; i++) {
        DELETE_EMITTER(self->unk_0x35C[i]);
        if (i < 2) {
            DELETE_EMITTER(self->unk_0x3B4[i]);
        }
        if (i < 3) {
            DELETE_EMITTER(self->unk_0x378[i]);
        }
        if (i < 5) {
            DELETE_EMITTER(self->unk_0x384[i]);
            DELETE_EMITTER(self->unk_0x3EC[i]);
            DELETE_EMITTER(self->unk_0x400[i]);
        }
        if (i < 6) {
            DELETE_EMITTER(self->unk_0x3BC[i]);
            DELETE_EMITTER(self->unk_0x3D4[i]);
            DELETE_EMITTER(self->unk_0x39C[i]);
        }
    }
}
