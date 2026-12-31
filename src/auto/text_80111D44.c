// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_80111D44 {
    /* 0x000 */ u8 unk_0x000[0xC];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x234 - 0x18];
    /* 0x234 */ s32 unk_0x234; /* index of a 'DMMD' actor */
    /* 0x238 */ u8 unk_0x238[0x27C - 0x238];
    /* 0x27C */ Vec3f unk_0x27C;    /* position of the 'DMGL' actor */
    /* 0x288 */ Vec3f unk_0x288[6]; /* positions of the 'DMMD' actors */
    /* 0x2D0 */ Vec3f unk_0x2D0;    /* own position */
} UnkActor_80111D44;

typedef struct UnkClass_8011921C {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ UnkActor_80111D44** mBegin;
    /* 0x14 */ UnkActor_80111D44** mEnd;
} UnkClass_8011921C;

UnkClass_8011921C* fn_8011921C(void); /* returns a lazily constructed singleton */
/* first actor with that id from `first` on, mEnd if none */
UnkActor_80111D44** fn_8011871C(UnkClass_8011921C* self, UnkActor_80111D44** first, u32 id);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

void fn_80111D44(UnkActor_80111D44* self) {
    UnkClass_8011921C* manager = fn_8011921C();
    UnkActor_80111D44** it = fn_8011871C(manager, manager->mBegin, 'DMGL');

    if (it != fn_8011921C()->mEnd) {
        Vec3f_copy(&self->unk_0x27C, &(*it)->mPos);
    }

    it = fn_8011921C()->mBegin;
    do {
        it = fn_8011871C(fn_8011921C(), it, 'DMMD');
        if (it == fn_8011921C()->mEnd) {
            break;
        }
        if ((*it)->unk_0x234 < 6) {
            Vec3f_copy(&self->unk_0x288[(*it)->unk_0x234], &(*it)->mPos);
            ++it;
        }
    } while (it != fn_8011921C()->mEnd);

    Vec3f_copy(&self->unk_0x2D0, &self->mPos);
}
