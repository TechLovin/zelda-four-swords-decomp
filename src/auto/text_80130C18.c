// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct UnkActor_80130C18 {
    /* 0x000 */ u8 pad_0x0[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 pad_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 pad_0x18[0x198 - 0x18];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 pad_0x19C[0x234 - 0x19C];
    /* 0x234 */ s32 unk_0x234; /* id of the 'OPGA' actor whose 0x238 isn't 1 */
    /* 0x238 */ s32 unk_0x238; /* id of the 'OPGA' actor whose 0x238 is 1 */
} UnkActor_80130C18;

extern const f32 lbl_8053CC90; /* 24.0f */

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F7884(void* manager, u32 name, s32 layer);  /* first actor id with that name, -1 if none */
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */

static inline UnkActor_80130C18* getActor(s32 id) {
    return fn_801F666C(fn_801F856C(), id);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

#pragma push
#pragma optimization_level 1
void fn_80130C18(UnkActor_80130C18* self) {
    UnkActor_80130C18* target;
    s32 id = fn_801F7884(fn_801F856C(), 'OPGA', self->mLayer);

    while (id != -1) {
        UnkActor_80130C18* actor = getActor(id);
        if (actor != NULL) {
            if (actor->unk_0x238 == 1) {
                self->unk_0x238 = actor->mId;
            } else {
                self->unk_0x234 = actor->mId;
            }
            id = fn_801F78F4(fn_801F856C(), 'OPGA', id);
        }
    }

    target = getActor(self->unk_0x238);
    Vec3f_copy(&self->mPos, &target->mPos);
    self->mPos.y += lbl_8053CC90;
}
