// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x, y, z;
} Vec3f;

typedef struct SoundID {
    u32 id;
} SoundID;

typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x19C - 0x18];
    /* 0x19C */ s32 unk_0x19C;
} UnkActor;

typedef struct UnkSoundObject {
    /* 0x00 */ u8 unk_0x00[0x44];
    /* 0x44 */ u8 unk_0x44;
    /* 0x45 */ u8 unk_0x45;
} UnkSoundObject;

typedef struct UnkStruct_8053AAF8_0x04 {
    /* 0x00 */ u8 unk_0x00[0x8];
    /* 0x08 */ void* unk_0x08;
} UnkStruct_8053AAF8_0x04;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4];
    /* 0x04 */ UnkStruct_8053AAF8_0x04* unk_0x04;
    /* 0x08 */ u8 unk_0x08[0x7E - 0x8];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F[0x82 - 0x7F];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
    /* 0x83 */ u8 unk_0x83; /* two bits per player */
} UnkStruct_8053AAF8;

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0x54];
    /* 0x54 */ s32 unk_0x54;
} UnkScene;

extern UnkStruct_8053AAF8* lbl_8053AAF8;

UnkSoundObject* fn_801F6644(void* arg0, s32 index);
u8 fn_8022BB48(s32 id, const Vec3f* pos);
u8 fn_8022BC38(s32 index, s32 layer, const Vec3f* pos);
UnkScene* fn_802D6A9C(void);
u8 fn_802D7804(UnkScene* scene, s32 layer, u16 mask);
s32 fn_802D7948(UnkScene* scene);
void fn_803037D4(s32 index, u32 value);
u8 fn_8030381C(s32 index);
void* fn_80456334(void* self, const SoundID* soundID, u32 fadeTime);

static inline u32 getPlayerBits83(s32 index) {
    return (lbl_8053AAF8->unk_0x83 >> (index * 2)) & 3;
}

static inline BOOL isLayerBelowLimit(UnkScene* scene, s32 layer) {
    return layer < scene->unk_0x54;
}

static inline BOOL isBelowSceneLimit(UnkActor* self) {
    UnkScene* scene = fn_802D6A9C();

    return self->mLayer < scene->unk_0x54;
}

static inline BOOL isOutOfRange(UnkActor* self) {
    return self->mLayer >= 8 && !fn_8022BB48(self->mLayer, &self->mPos);
}

static inline s32 getLayer(const UnkActor* self) {
    return self->mLayer;
}

static inline UnkSoundObject* getSoundObject(UnkActor* self) {
    return fn_801F6644(lbl_8053AAF8->unk_0x04->unk_0x08, self->unk_0x19C);
}

void* fn_801F0E34(UnkActor* self, u32 soundId, u32 fadeTime) {
    s32 i;
    UnkSoundObject* sound;
    SoundID id;

    if (self->mLayer >= 8 && !fn_8022BB48(self->mLayer, &self->mPos)) {
        return NULL;
    }

    if (self->mLayer >= 8 && (lbl_8053AAF8->unk_0x7E != 0 || getPlayerBits83(0) != 2)) {
        if (soundId == 0x30009) {
            for (i = 0; i < 4; i++) {
                if (fn_8022BC38(i, self->mLayer, &self->mPos) && fn_8030381C(i) &&
                    (lbl_8053AAF8->unk_0x82 & (u8)(1 << i))) {
                    fn_803037D4(i, 8);
                }
            }
            return NULL;
        }
        if (soundId == 0x30004) {
            for (i = 0; i < 4; i++) {
                if (fn_8022BC38(i, self->mLayer, &self->mPos) && fn_8030381C(i) &&
                    (lbl_8053AAF8->unk_0x82 & (u8)(1 << i))) {
                    fn_803037D4(i, 0xB);
                }
            }
            return NULL;
        }
        if (soundId == 0x30022) {
            for (i = 0; i < 4; i++) {
                if (fn_8022BC38(i, self->mLayer, &self->mPos) && fn_8030381C(i) &&
                    (lbl_8053AAF8->unk_0x82 & (u8)(1 << i))) {
                    fn_803037D4(i, 7);
                }
            }
            return NULL;
        }
        if (soundId == 0x3004B) {
            for (i = 0; i < 4; i++) {
                if (fn_8022BC38(i, self->mLayer, &self->mPos) && fn_8030381C(i) &&
                    (lbl_8053AAF8->unk_0x82 & (u8)(1 << i))) {
                    fn_803037D4(i, 8);
                }
            }
            return NULL;
        }
    }

    sound = getSoundObject(self);
    sound->unk_0x44 = self->mLayer >= 8;
    if (fn_802D7804(fn_802D6A9C(), self->mLayer, 0x800)) {
        sound->unk_0x45 = 0;
    } else if (self->mLayer < 8) {
        if (fn_802D7948(fn_802D6A9C()) == 1) {
            sound->unk_0x45 = 2;
        } else {
            sound->unk_0x45 = 0;
        }
    } else if (self->mLayer == 8) {
        sound->unk_0x45 = 3;
    } else if (isBelowSceneLimit(self)) {
        if (fn_802D7948(fn_802D6A9C()) == 1) {
            sound->unk_0x45 = 2;
        } else {
            sound->unk_0x45 = 1;
        }
    } else {
        sound->unk_0x45 = 2;
    }

    id.id = soundId;
    return fn_80456334(sound, &id, fadeTime);
}
