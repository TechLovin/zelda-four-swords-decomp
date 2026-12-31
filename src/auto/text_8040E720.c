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

typedef struct UnkSoundObject_8040E720 UnkSoundObject_8040E720;

typedef struct UnkSoundObjectVtbl_8040E720 {
    /* 0x00 */ u8 pad_0x0[0x14];
    /* 0x14 */ void (*unk_0x14)(UnkSoundObject_8040E720* self, JAISoundID* id);
} UnkSoundObjectVtbl_8040E720;

struct UnkSoundObject_8040E720 {
    /* 0x0 */ u8 pad_0x0[0x8];
    /* 0x8 */ UnkSoundObjectVtbl_8040E720* vtbl;
};

typedef struct UnkStruct_8040E720 {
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
} UnkStruct_8040E720;

UnkStruct_8053AB10_0x28* fn_8013C824(void);
void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter

static inline u8 isEnableDeleteEmitter(JPABaseEmitter* emitter) {
    return (emitter->mStatus & 8) && emitter->unk_0xD0 + emitter->unk_0xDC == 0;
}
