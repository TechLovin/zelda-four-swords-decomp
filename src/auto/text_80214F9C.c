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

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x11C];
    /* 0x11C */ u8 unk_0x11C;
} UnkActor;

/* JPA emitter callback */
typedef struct UnkCallback_80214F9C {
    /* 0x00 */ void* vtable;
    /* 0x04 */ u8 unk_0x04[0x10];
} UnkCallback_80214F9C; /* size = 0x14 */

/* Built by fn_802150B8 */
typedef struct UnkStruct_80214F9C {
    /* 0x00 */ JPABaseEmitter* unk_0x00;
    /* 0x04 */ UnkCallback_80214F9C unk_0x04;
    /* 0x18 */ JPABaseEmitter* unk_0x18;
    /* 0x1C */ UnkCallback_80214F9C unk_0x1C;
    /* 0x30 */ s32 unk_0x30; /* actor id, -1 if none */
    /* 0x34 */ void* unk_0x34;
} UnkStruct_80214F9C; /* size = 0x38 */

extern void* lbl_804A64A8[];

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); /* JPAEmitterManager::forceDeleteEmitter */
void fn_801CDC8C(void* self, u32 soundId);
void* fn_800EF320(void* self, s16 flag);
void dtor_80084580(void* ptr);

static inline JPAEmitterManager* getEmitterManager(void) {
    return fn_8013C824()->unk_0x0C;
}

/* Same as fn_80214900 */
static inline void UnkStruct_80214F9C_stop(UnkStruct_80214F9C* self) {
    s32 id = self->unk_0x30;

    if (id >= 0) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), id);
        if (actor != NULL) {
            actor->unk_0x11C = 0;
        }
        self->unk_0x30 = -1;
    }
    if (self->unk_0x18 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x18);
        self->unk_0x18 = NULL;
    }
    fn_801CDC8C(self->unk_0x34, 0x4000E);
}

static inline void UnkStruct_80214F9C_release(UnkStruct_80214F9C* self) {
    if (self->unk_0x00 != NULL) {
        JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
        fn_800EC240(manager, self->unk_0x00);
        self->unk_0x00 = NULL;
    }
    UnkStruct_80214F9C_stop(self);
}

static inline void UnkCallback_80214F9C_dtor(UnkCallback_80214F9C* self) {
    if (self != NULL) {
        self->vtable = lbl_804A64A8;
        fn_800EF320(self, 0);
    }
}

UnkStruct_80214F9C* dtor_80214F9C(UnkStruct_80214F9C* self, s16 shouldDelete) {
    if (self != NULL) {
        s32 id;

        if (self->unk_0x00 != NULL) {
            UnkStruct_8053AB10_0x28* particle = fn_8013C824();
            fn_800EC240(particle->unk_0x0C, self->unk_0x00);
            self->unk_0x00 = NULL;
        }
        id = self->unk_0x30;
        if (id >= 0) {
            UnkActor* actor = fn_801F666C(fn_801F856C(), id);
            if (actor != NULL) {
                actor->unk_0x11C = 0;
            }
            self->unk_0x30 = -1;
        }
        if (self->unk_0x18 != NULL) {
            UnkStruct_8053AB10_0x28* particle = fn_8013C824();
            fn_800EC240(particle->unk_0x0C, self->unk_0x18);
            self->unk_0x18 = NULL;
        }
        fn_801CDC8C(self->unk_0x34, 0x4000E);
        UnkCallback_80214F9C_dtor(&self->unk_0x1C);
        UnkCallback_80214F9C_dtor(&self->unk_0x04);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}
