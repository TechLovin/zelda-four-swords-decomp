// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct JPABaseEmitter JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkStruct_8021F924 {
    /* 0x00 */ s32 unk_0x00;
    /* 0x04 */ s32 unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x2C];
    /* 0x34 */ JPABaseEmitter* unk_0x34[3];
} UnkStruct_8021F924;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter);
void dtor_80084580(void* ptr); /* operator delete */

/* same body as fn_8021F924 */
static inline void releaseEmitters(UnkStruct_8021F924* self) {
    s32 i;

    for (i = 0; i < 3; i++) {
        if (self->unk_0x34[i] != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
            fn_800EC240(manager, self->unk_0x34[i]);
            self->unk_0x34[i] = NULL;
        }
    }
    self->unk_0x04 = 0;
    self->unk_0x00 = 0;
}

UnkStruct_8021F924* fn_8021FAB8(UnkStruct_8021F924* self, s16 shouldDelete) {
    if (self != NULL) {
        releaseEmitters(self);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
