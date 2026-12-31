// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct TVec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} TVec3f;

typedef struct JPABaseEmitter {
    /* 0x000 */ u8 unk_0x0[0xA4];
    /* 0x0A4 */ TVec3f mGlobalTrans;
    /* 0x0B0 */ u8 unk_0xB0[0x44];
    /* 0x0F4 */ u32 mStatus;
} JPABaseEmitter;

typedef struct JPABaseParticle {
    /* 0x00 */ u8 unk_0x0[0x18];
    /* 0x18 */ TVec3f unk_0x18; // set to the emitter's position
} JPABaseParticle;

typedef struct UnkEmitterRequest {
    /* 0x0 */ u16 mEmitterId;
    /* 0x2 */ u16 mCount;
    /* 0x4 */ TVec3f mPos;
} UnkEmitterRequest; // size 0x10

typedef struct UnkEmitterManager_8013C8CC {
    /* 0x0000 */ u8 unk_0x0[0x10];
    /* 0x0010 */ UnkEmitterRequest mRequests[0x400];
    /* 0x4010 */ JPABaseEmitter* mEmitters[25];
    /* 0x4074 */ u16 mEmitterIds[25]; // length inferred from mEmitters
    /* 0x40A8 */ s32 unk_0x40A8[25];
    /* 0x410C */ s32 mEmitterCount;
} UnkEmitterManager_8013C8CC;

s32 fn_800EBA88(const JPABaseEmitter* self);
JPABaseParticle* fn_800EB5A0(JPABaseEmitter* self); // JPABaseEmitter::createParticle

static inline void TVec3f_set(TVec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void JPABaseEmitter_setStatus(JPABaseEmitter* self, u32 status) {
    self->mStatus |= status;
}

static inline void JPABaseEmitter_clearStatus(JPABaseEmitter* self, u32 status) {
    self->mStatus &= ~status;
}

#pragma cplusplus on
extern "C" void fn_8013C958(UnkEmitterManager_8013C8CC* self, JPABaseEmitter* emitter) {
    s32 createNumber = fn_800EBA88(emitter);
    s32 unk;
    u16 emitterId;

    for (int i = 0; i < self->mEmitterCount; i++) {
        if (emitter == self->mEmitters[i]) {
            emitterId = self->mEmitterIds[i];
            unk = self->unk_0x40A8[i];
            break;
        }
    }

    if (createNumber > 0 || unk != 0 || emitterId == 0x54D) {
        JPABaseEmitter_clearStatus(emitter, 1);
        for (int i = 0; i < 0x400; i++) {
            UnkEmitterRequest* request = &self->mRequests[i];
            if (request->mEmitterId == emitterId && request->mCount != 0) {
                if (createNumber > 0) {
                    emitter->mGlobalTrans.x = request->mPos.x;
                    emitter->mGlobalTrans.y = request->mPos.y;
                    emitter->mGlobalTrans.z = request->mPos.z;
                    for (int j = 0; j < createNumber; j++) {
                        JPABaseParticle* particle = fn_800EB5A0(emitter);
                        if (particle != NULL) {
                            particle->unk_0x18.x = request->mPos.x;
                            particle->unk_0x18.y = request->mPos.y;
                            particle->unk_0x18.z = request->mPos.z;
                        }
                    }
                }
                request->mCount--;
            }
        }
        JPABaseEmitter_setStatus(emitter, 1);
    }
}
#pragma cplusplus reset
