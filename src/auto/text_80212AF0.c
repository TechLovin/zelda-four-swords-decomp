// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkActor UnkActor;

/* Singleton (lbl_804CCDB8): up to 0x20 ids, then their count */
typedef struct UnkActorList {
    /* 0x00 */ s32 mIds[0x20];
    /* 0x80 */ s32 mCount;
} UnkActorList;

void* fn_801F856C(void);
void* fn_801F666C(void* manager, s32 id);
void fn_80210E90(UnkActor* self, const Vec3f* pos, Vec3f* pull);
u8 fn_80211000(UnkActor* self, const Vec3f* pos);

static inline s32 getCount(const UnkActorList* self) {
    return self->mCount;
}

static inline s32 getId(const UnkActorList* self, s32 index) {
    return self->mIds[index];
}

static inline void Vec3f_Add(Vec3f* self, const Vec3f* other) {
    *(__vec2x32float__*)&self->x = *(__vec2x32float__*)&self->x + *(const __vec2x32float__*)&other->x;
    self->z += other->z;
}

void fn_80212AF0(UnkActorList* self, Vec3f* position) {
    UnkActor* found = NULL;
    s32 count = self->mCount;
    s32 i;

    for (i = 0; i < count; i++) {
        UnkActor* actor = fn_801F666C(fn_801F856C(), self->mIds[i]);

        if (actor != NULL && fn_80211000(actor, position)) {
            found = actor;
            break;
        }
    }
    if (found != NULL) {
        Vec3f pull;

        fn_80210E90(found, position, &pull);
        Vec3f_Add(position, &pull);
    }
}
