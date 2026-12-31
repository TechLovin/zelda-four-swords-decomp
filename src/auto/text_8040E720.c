// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 pad_0x0[0xD0];
    /* 0xD0 */ s32 unk_0xD0;
    /* 0xD4 */ u8 pad_0xD4[0xDC - 0xD4];
    /* 0xDC */ s32 unk_0xDC;
    /* 0xE0 */ u8 pad_0xE0[0xF4 - 0xE0];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 pad_0x0[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct JAISoundID {
    /* 0x0 */ u32 mId;
} JAISoundID; // size 0x4

#pragma cplusplus on
class UnkSoundObject_8040E720 {
public:
    /* 0x0 */ u8 pad_0x0[0x8];

    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14(JAISoundID* id);
};

struct UnkStruct_8040E720 {
    /* 0x000 */ u8 pad_0x0[0x2C8];
    /* 0x2C8 */ UnkSoundObject_8040E720* unk_0x2C8;
    /* 0x2CC */ u8 pad_0x2CC[0x2EC - 0x2CC];
    /* 0x2EC */ JPABaseEmitter* unk_0x2EC[3];
    /* 0x2F8 */ u8 pad_0x2F8[0x350 - 0x2F8];
    /* 0x350 */ s32 unk_0x350;
    /* 0x354 */ u8 pad_0x354[0x35C - 0x354];
    /* 0x35C */ s32 unk_0x35C;
    /* 0x360 */ u8 pad_0x360[0x664 - 0x360];
    /* 0x664 */ u8 unk_0x664;
};

extern "C" {
UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
}

static inline s32 getParticleNumber(JPABaseEmitter* emitter) {
    return emitter->unk_0xD0 + emitter->unk_0xDC;
}

static inline u8 isEnableDeleteEmitter(JPABaseEmitter* emitter) {
    u8 result = FALSE;
    if ((emitter->mStatus & 8) && getParticleNumber(emitter) == 0) {
        result = TRUE;
    }
    return result;
}

// Deletes the emitter once it is finished and counts the ones that are gone
static inline void checkEmitter(JPABaseEmitter** emitter, s32& count) {
    if (*emitter != NULL) {
        if (isEnableDeleteEmitter(*emitter)) {
            JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
            fn_800EC240(manager, *emitter);
            *emitter = 0;
            count++;
        }
    } else {
        count++;
    }
}

// Returns how many of the emitters are gone
static inline s32 updateEmitters(UnkStruct_8040E720* self) {
    s32 i;
    s32 count = 0;

    self->unk_0x35C++;
    if (self->unk_0x35C > 10) {
        if (self->unk_0x35C == 22) {
            JAISoundID id;
            id.mId = 0x30039;
            self->unk_0x2C8->unkVirtual_0x14(&id);
        }
        for (i = 0; i < 3; i++) {
            JPABaseEmitter** emitter = &self->unk_0x2EC[i];
            if (*emitter != NULL) {
                if (isEnableDeleteEmitter(*emitter)) {
                    JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                    fn_800EC240(manager, *emitter);
                    *emitter = 0;
                    count++;
                }
            } else {
                count++;
            }
        }
    }
    return count;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8040E720(UnkStruct_8040E720* self) {
    self->unk_0x35C++;

    s32 count = 0;
    if (self->unk_0x35C > 10) {
        if (self->unk_0x35C == 22) {
            JAISoundID id;
            id.mId = 0x30039;
            self->unk_0x2C8->unkVirtual_0x14(&id);
        }
        for (s32 i = 0; i < 3; i++) {
            if (self->unk_0x2EC[i] != NULL) {
                if (isEnableDeleteEmitter(self->unk_0x2EC[i])) {
                    JPAEmitterManager* manager = fn_8013C824()->unk_0x0C;
                    fn_800EC240(manager, self->unk_0x2EC[i]);
                    self->unk_0x2EC[i] = 0;
                    count++;
                }
            } else {
                count++;
            }
        }
    }
    if (count == 3) {
        self->unk_0x35C = 0;
        self->unk_0x664 = 0;
        self->unk_0x350 = 8;
    }
}
#pragma cplusplus reset
