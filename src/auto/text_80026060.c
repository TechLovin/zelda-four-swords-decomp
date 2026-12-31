/* Functions from 0x80026060 to 0x80026158, found by decomp-toolkit. */
#include "common.h"

/* JAudio2's JAISoundHandles methods. */

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

/* The original is C++; class names follow JSystem and text_8003EE14.c. */
#pragma cplusplus on
class JAISoundID {
public:
    JAISoundID(u32 id) { mId = id; }
    JAISoundID(const JAISoundID& other) { mId = other.mId; }
    operator u32() const { return mId; }

    /* 0x0 */ u32 mId;
}; // size 0x4

struct JAIAudible {
    /* 0x0 */ void* vtable;
    /* 0x4 */ Vec3f mPos;
};

struct JAISound {
    const JAISoundID& getID() const { return mSoundID; }

    /* 0x00 */ u8 pad_0x0[0x8];
    /* 0x08 */ JAIAudible* mAudible;
    /* 0x0C */ u8 pad_0xC[0xC];
    /* 0x18 */ JAISoundID mSoundID;
};

struct JAISoundHandle {
    bool isSoundAttached() const { return mSound != 0; }
    JAISound* operator->() const { return mSound; }
    bool hasSoundID(u32 id) const { return mSound != 0 && mSound->getID() == id; }

    /* 0x0 */ JAISound* mSound;
}; // size 0x4

struct JAISoundHandles {
    JAISoundHandle* findHandle(u32 id) {
        for (s32 i = 0; i < mNumHandles; i++) {
            JAISound* sound = mHandles[i].mSound;
            if (sound != 0 && sound->getID() == id) {
                return &mHandles[i];
            }
        }
        return 0;
    }

    /* 0x0 */ JAISoundHandle* mHandles;
    /* 0x4 */ s32 mNumHandles;
}; // size 0x8

extern "C" {
JAISoundHandle* fn_80026060(JAISoundHandles* self, JAISoundID id);
JAISoundHandle* fn_800260B8(JAISoundHandles* self);
void fn_80026100(JAISoundHandles* self, const Vec3f* pos);
}

JAISoundHandle* fn_80026060(JAISoundHandles* self, JAISoundID id) {
    for (s32 i = 0; i < self->mNumHandles; i++) {
        if (self->mHandles[i].hasSoundID(id)) {
            return &self->mHandles[i];
        }
    }
    return 0;
}

JAISoundHandle* fn_800260B8(JAISoundHandles* self) {
    s32 i;

    for (i = 0; i < self->mNumHandles; i++) {
        if (self->mHandles[i].mSound == 0) {
            return &self->mHandles[i];
        }
    }
    return 0;
}

void fn_80026100(JAISoundHandles* self, const Vec3f* pos) {
    f32 z;
    f32 y;
    f32 x;
    s32 i;

    x = pos->x;
    y = pos->y;
    z = pos->z;
    for (i = 0; i < self->mNumHandles; i++) {
        JAISound* sound = self->mHandles[i].mSound;
        if (sound != NULL) {
            JAIAudible* audible = sound->mAudible;
            if (audible != NULL) {
                audible->mPos.x = x;
                audible->mPos.y = y;
                audible->mPos.z = z;
            }
        }
    }
}

