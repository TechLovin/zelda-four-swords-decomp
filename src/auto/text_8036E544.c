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

typedef struct UnkActor_8036E544 {
    /* 0x000 */ u8 unk_0x000[0x258];
    /* 0x258 */ JPABaseEmitter* unk_0x258[20];
    /* 0x2A8 */ JPABaseEmitter* unk_0x2A8;
} UnkActor_8036E544;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);

void fn_8036E544(UnkActor_8036E544* self) {
    s32 i;

    for (i = 0; i < 20; i++) {
        if (self->unk_0x258[i] != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
            fn_800EC240(manager, self->unk_0x258[i]);
            self->unk_0x258[i] = NULL;
        }
    }
    if (self->unk_0x2A8 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x2A8);
        self->unk_0x2A8 = NULL;
    }
}
