// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct UnkObject {
    /* 0x000 */ u8 unk_0x0[0x4];
    /* 0x004 */ s32 unk_0x4;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec2f mPosition;
    /* 0x014 */ f32 unk_0x14;
    /* 0x018 */ u8 unk_0x18[0x11C - 0x18];
    /* 0x11C */ u8 unk_0x11C;
    /* 0x11D */ u8 unk_0x11D[0x7B];
    /* 0x198 */ s32 unk_0x198;
} UnkObject;

extern f32 lbl_80539D40[]; /* __float_max */
extern const f32 lbl_8053F820;

extern u8 fn_801CC9B0(UnkObject* object);

static inline f32 square(f32 x) {
    return x * x;
}

static inline f32 distanceSquared(const Vec2f* a, const Vec2f* b) {
    return square(a->x - b->x) + square(a->y - b->y);
}

static inline BOOL isInRange(const Vec2f* a, const Vec2f* b, f32 radius) {
    return distanceSquared(a, b) <= square(radius);
}

#pragma cplusplus on
class UnkObjectManager {
public:
    s32 getCount() const { return mCount; }
    UnkObject* get(s32 index) const { return mObjects[index]; }

    /* 0x0000 */ u8 unk_0x0[0x8];
    /* 0x0008 */ UnkObject* mObjects[0x400];
    /* 0x1008 */ s32 mCount;
};
#pragma cplusplus reset

#pragma exceptions on
#pragma use_lmw_stmw on
#pragma cplusplus on
extern "C" s32 fn_801F732C(UnkObjectManager* self, s32 arg1, const Vec2f* center, const Vec2f* pos, s32 excludeId,
                           f32 radius) {
    f32 minDistance = lbl_80539D40[0];
    f32 radiusSquared = square(radius);
    s32 id = -1;

    for (s32 i = 0, count = self->getCount(); i < count; i++) {
        UnkObject* object = self->get(i);

        if (object != 0 && object->unk_0x11C != 0 && arg1 == object->unk_0x4 && excludeId != object->unk_0x198 &&
            object->unk_0x14 <= lbl_8053F820 && fn_801CC9B0(object)) {
            f32 x = self->get(i)->mPosition.x;

            if (square(x - center->x) + square(self->get(i)->mPosition.y - center->y) <= radiusSquared) {
                f32 distance = square(x - pos->x) + square(self->get(i)->mPosition.y - pos->y);
                if (distance < minDistance) {
                    minDistance = distance;
                    id = self->get(i)->unk_0x198;
                }
            }
        }
    }
    return id;
}
#pragma cplusplus reset
