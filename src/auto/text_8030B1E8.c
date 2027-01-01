// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct SinCosEntry {
    f32 sin;
    f32 cos;
} SinCosEntry;

extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */

#define WAVE_LINE_COUNT 160

/* Per-line horizontal offsets of a waving picture. Names are inferred. */
typedef struct UnkWave {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 mOffsets[WAVE_LINE_COUNT];
    /* 0x284 */ u8 mType;
    /* 0x285 */ u8 unk_0x285[0x33];
    /* 0x2B8 */ u16 mAmplitude;
    /* 0x2BA */ s16 mPhase;
    /* 0x2BC */ u8 mId;
} UnkWave;

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 JMASSin(s32 angle) {
    return sinShort(angle);
}

static inline void UnkWave_start(UnkWave* self, u8 id, u8 type) {
    if (type == 4) {
        self->mAmplitude = 0x60;
    } else if (type == 5) {
        self->mAmplitude = 3;
    } else {
        self->mAmplitude = 8;
    }
    self->mPhase = 0;
    self->mId = id;
    self->mType = type;
}

s32* fn_8030B1E8(UnkWave* self, u8 id, u8 type, s32 pos) {
    int i;
    s16 angle;

    if (id != self->mId) {
        if (type == 0 || type == 6) {
            self->mAmplitude = 0;
            self->mPhase = 0;
            self->mId = 0xFF;
            self->mType = 0;
        } else {
            UnkWave_start(self, id, type);
        }
    } else if (type != 6 && type != self->mType) {
        UnkWave_start(self, id, type);
    }

    if (self->mAmplitude == 0) {
        return NULL;
    }

    switch (self->mType) {
        case 2:
            self->mPhase += (352 - pos) * 7 + 0xC0;
            break;
        case 3:
            self->mPhase += pos * 7 + 0xC0;
            break;
        case 5:
            self->mPhase += 0x120;
            break;
        case 4:
        default:
            self->mPhase += self->mAmplitude * 16 + 0x100;
            break;
    }

    angle = self->mPhase;
    for (i = 0; i < WAVE_LINE_COUNT; i++) {
        self->mOffsets[i] = self->mAmplitude * JMASSin(angle);
        angle += 0x200;
    }

    if (self->mType == 0 || self->mType == 4) {
        self->mAmplitude--;
    }
    return self->mOffsets;
}
