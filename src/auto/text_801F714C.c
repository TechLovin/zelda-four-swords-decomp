/* Functions from 0x801F714C to 0x801F7274, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkObject {
    /* 0x000 */ u8 unk_0x0[0x90];
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x94[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x1A0 - 0x11D];
    /* 0x1A0 */ u32 mTag;
} UnkObject;

typedef struct UnkObjectManager {
    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ UnkObject* mObjects[0x400];
    /* 0x1008 */ s32 mCount;
} UnkObjectManager;

static inline s32 getCount(const UnkObjectManager* self) { return self->mCount; }
static inline UnkObject* getObject(const UnkObjectManager* self, s32 index) { return self->mObjects[index]; }

void fn_801F714C(u16* angle, s32 target, u16 divisor, u16 maxStep) {
    s16 step = (s16)(target - *angle) / divisor;

    if (step > maxStep) {
        *angle += maxStep;
    } else if (step < -maxStep) {
        *angle -= maxStep;
    } else {
        *angle += (u16)step;
    }
}

void fn_801F71A4(f32* value, f32 target, f32 scale, f32 maxStep) {
    if (*value != target) {
        f32 step = scale * (target - *value);

        if (step > maxStep) {
            step = maxStep;
        } else if (step < -maxStep) {
            step = -maxStep;
        }
        *value += step;
    }
}

BOOL fn_801F71E8(UnkObjectManager* self, u32 id, UnkObject** out, s32* outCount, s32 maxCount) {
    s32 i;
    s32 count;

    *outCount = 0;
    for (i = 0, count = self->mCount; i < count; i++) {
        UnkObject* object = self->mObjects[i];

        if (object != NULL && object->unk_0x11C != 0 && object->mTag == 'RAIL' && id == ((object->mParams >> 8) & 0xFF)) {
            out[*outCount] = object;
            (*outCount)++;
            if (*outCount == maxCount) {
                return FALSE;
            }
        }
    }
    return TRUE;
}

