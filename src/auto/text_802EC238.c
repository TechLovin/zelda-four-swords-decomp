// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

/* The original is C++: these are virtual calls, which C function pointers don't reproduce. */
#pragma cplusplus on
class UnkSpawner {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10();
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void unkVirtual_0x18();
    /* 0x1C */ virtual void unkVirtual_0x1C();
    /* 0x20 */ virtual void unkVirtual_0x20();
    /* 0x24 */ virtual void unkVirtual_0x24();
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void unkVirtual_0x30();
    /* 0x34 */ virtual u8 isActive();

    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x018[0x218];
    /* 0x230 */ s32 mState;
    /* 0x234 */ s32 mParamsIndex;
    /* 0x238 */ s32 mInterval;
    /* 0x23C */ s32 mSpawnCount;
    /* 0x240 */ s32 mMode;
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 mSpawnsLeft;
    /* 0x24C */ s32 mTimer;
    /* 0x250 */ u32 mSpawnName;
};

struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 pad_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
};

struct UnkStruct_8053AF80 {
    /* 0x00 */ u8 pad_0x00[0x58];
    /* 0x58 */ u32 unk_0x58; /* current sound id */
};

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AF80* lbl_8053AF80;
extern const s32 lbl_8046F450[]; /* spawn parameters */
extern const f32 lbl_805413F0;

void* fn_801F856C(void); /* actor manager */
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
void fn_801F35AC(UnkSpawner* self);
void fn_80458FF0(void* self, u32 soundId, u8 arg2, u8 arg3);
}

static inline void spawnAppearEffect(s32 layer, const Vec3f* pos) {
    if (layer >= 8) {
        fn_801F9484(fn_801F856C(), 'KMRI', layer, pos, 3, -1, -1);
    } else {
        fn_8013CC50(layer, pos, 0x35C, 1, 1, NULL, NULL, 1, lbl_805413F0);
    }
}

static inline void spawnActor(UnkSpawner* self, s32 params) {
    fn_801F9484(fn_801F856C(), self->mSpawnName, self->mLayer, &self->mPos, params, -1, -1);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_802EC238(UnkSpawner* self) {
    switch (self->mState) {
        case 0:
            if (self->isActive()) {
                self->mState = 1;
                self->mTimer = 1;
            }
            break;
        case 1:
            self->mTimer--;
            if (self->mTimer == 0) {
                s32 count = 0;

                if (self->mMode == 1) {
                    s32 id = -1;

                    while (TRUE) {
                        s32 nextId = fn_801F78F4(fn_801F856C(), self->mSpawnName, id);

                        id = nextId;
                        if (nextId < 0) {
                            break;
                        }
                        count++;
                        if (count >= 30) {
                            self->mSpawnsLeft = self->mSpawnCount;
                            self->mState = 4;
                            return;
                        }
                    }
                }

                s32 layer = self->mLayer;
                if (layer >= 8) {
                    fn_801F9484(fn_801F856C(), 'KMRI', layer, &self->mPos, 3, -1, -1);
                } else {
                    fn_8013CC50(layer, &self->mPos, 0x35C, 1, 1, NULL, NULL, 1, lbl_805413F0);
                }
            }
            self->mState = 2;
            self->mTimer = 2;
            break;
        case 2:
            self->mTimer--;
            if (self->mTimer == 0) {
                s32 params = lbl_8046F450[self->mParamsIndex];

                fn_801F9484(fn_801F856C(), self->mSpawnName, self->mLayer, &self->mPos, params, -1, -1);
                if (lbl_8053AF80->unk_0x58 != 0x01000021 && lbl_8053AAF8->unk_0x7F == 1 && self->unk_0x244 == 0) {
                    fn_80458FF0(lbl_8053AF80, 0x01000021, 1, 0);
                }
                self->mTimer = self->mInterval;
                self->mSpawnsLeft--;
                if (self->mSpawnsLeft == 0) {
                    if (self->mMode == 0) {
                        fn_801F35AC(self);
                    } else if (self->mMode == 1) {
                        self->mSpawnsLeft = self->mSpawnCount;
                        self->mState = 4;
                    }
                } else {
                    self->mState = 1;
                }
            }
            break;
        case 4:
            if (!self->isActive()) {
                self->mState = 0;
            }
            break;
    }
}
#pragma cplusplus reset
