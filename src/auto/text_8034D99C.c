// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

/* an actor taken by fn_8034D99C */
typedef struct UnkEntry_8034D99C {
    /* 0x00 */ u32 mName;
    /* 0x04 */ Vec3f mPos;
    /* 0x10 */ u32 mParams;
    /* 0x14 */ s32 unk_0x14;
} UnkEntry_8034D99C; // size 0x18

/* fn_8034DBF4 sets the fields from 0x230 on */
typedef struct UnkActor_8034D99C {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x24 - 0x18];
    /* 0x024 */ Vec3f unk_0x024;
    /* 0x030 */ u8 unk_0x030[0x80 - 0x30];
    /* 0x080 */ UnkRect unk_0x080;
    /* 0x090 */ u32 mParams;
    /* 0x094 */ u8 unk_0x094[0x11C - 0x94];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x16C - 0x11D];
    /* 0x16C */ s32 unk_0x16C; /* shared by linked actors, -1 if none */
    /* 0x170 */ u8 unk_0x170[0x198 - 0x170];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x1A0 - 0x19C];
    /* 0x1A0 */ u32 mName;
    /* 0x1A4 */ u8 unk_0x1A4[0x1A8 - 0x1A4];
    /* 0x1A8 */ u8 unk_0x1A8;
    /* 0x1A9 */ u8 unk_0x1A9[0x260 - 0x1A9];
    /* 0x260 */ UnkEntry_8034D99C mEntries[8];
    /* 0x320 */ u8 unk_0x320[0x370 - 0x320];
    /* 0x370 */ s32 unk_0x370;
    /* 0x374 */ s32 mEntryCount;
    /* 0x378 */ u8 unk_0x378[0x380 - 0x378];
    /* 0x380 */ u8 unk_0x380;
    /* 0x381 */ u8 unk_0x381;
    /* 0x382 */ u8 unk_0x382;
    /* 0x383 */ u8 unk_0x383;
    /* 0x384 */ u8 unk_0x384;
    /* 0x385 */ u8 unk_0x385;
} UnkActor_8034D99C;

typedef struct UnkActorManager {
    /* 0x0000 */ u8 unk_0x0000[0x8];
    /* 0x0008 */ UnkActor_8034D99C* mActors[0x400];
    /* 0x1008 */ s32 mCount;
} UnkActorManager;

UnkActorManager* fn_801F856C(void);
u16 fn_80226850(const Vec3f* pos, s32 layer); /* the tile at a position */

static inline s32 getCount(const UnkActorManager* self) {
    return self->mCount;
}

static inline UnkActor_8034D99C* getActor(const UnkActorManager* self, s32 index) {
    return self->mActors[index];
}

static inline u8 isInside(const Vec3f* pos, f32 left, f32 top, f32 right, f32 bottom) {
    u8 result = FALSE;

    if (pos->x >= left) {
        f32 y = pos->y;

        if (y >= top && pos->x < right && y < bottom) {
            result = TRUE;
        }
    }
    return result;
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

void fn_8034D99C(UnkActor_8034D99C* self) {
    s32 tile = fn_80226850(&self->mPos, self->mLayer);

    if ((tile >= 0x64 && tile <= 0x67) || (tile >= 0x2C2 && tile <= 0x2C3) || tile == 0x2D2 || tile == 0x2D3) {
        self->unk_0x380 = 1;
        self->unk_0x385 = 1;
    }

    if (self->unk_0x370 == 1) {
        f32 left = self->unk_0x080.left + self->mPos.x;
        f32 top = self->unk_0x080.top + self->mPos.y;
        f32 right = self->unk_0x080.right + self->mPos.x;
        f32 bottom = self->unk_0x080.bottom + self->mPos.y;
        s32 count = fn_801F856C()->mCount;
        s32 i;

        for (i = 0; i < count; i++) {
            UnkActor_8034D99C* actor = fn_801F856C()->mActors[i];

            if (actor != NULL && self->mId != actor->mId && actor->unk_0x11C == 1 && self->mLayer == actor->mLayer &&
                isInside(&actor->unk_0x024, left, top, right, bottom) == TRUE) {
                if (self->mEntryCount >= 8) {
                    break;
                }
                if (actor->unk_0x1A8 == 1) {
                    self->unk_0x380 = 1;
                    self->unk_0x381 = 1;
                } else if (actor->mName == 'FTGL') {
                    self->unk_0x380 = 1;
                }
                self->unk_0x384 = 1;
                self->mEntries[self->mEntryCount].mName = actor->mName;
                Vec3f_copy(&self->mEntries[self->mEntryCount].mPos, &actor->unk_0x024);
                self->mEntries[self->mEntryCount].mParams = actor->mParams;
                self->mEntries[self->mEntryCount].unk_0x14 = actor->unk_0x16C;
                actor->unk_0x11C = 0;
                self->mEntryCount++;
            }
        }
    }
}
