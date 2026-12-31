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

typedef struct UnkActor_80223534 {
    /* 0x000 */ u8 unk_0x000[0x2B8];
    /* 0x2B8 */ JPABaseEmitter* unk_0x2B8;
    /* 0x2BC */ void* unk_0x2BC;
    /* 0x2C0 */ void* unk_0x2C0;
} UnkActor_80223534;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);
void fn_801CDC8C(void* self, u32 soundId);
void fn_801EE434(void* arg0);
void fn_80221184(UnkActor_80223534* self);

void fn_80223534(UnkActor_80223534* self) {
    fn_80221184(self);
    if (self->unk_0x2B8 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x2B8);
        self->unk_0x2B8 = NULL;
    }
    fn_801CDC8C(self, 0x4000E);
    fn_801EE434(self->unk_0x2BC);
    fn_801EE434(self->unk_0x2C0);
    self->unk_0x2BC = NULL;
    self->unk_0x2C0 = NULL;
}
