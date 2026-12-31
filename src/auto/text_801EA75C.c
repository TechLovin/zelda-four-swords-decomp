// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f_801EA75C {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f_801EA75C;

typedef struct Vec3f_801EA75C {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f_801EA75C;

typedef struct UnkActor_801EA75C {
    /* 0x00 */ u8 pad_0x00[0x94];
    /* 0x94 */ u16 unk_0x94;
} UnkActor_801EA75C;

typedef struct UnkEntry_801EA75C {
    /* 0x0 */ UnkActor_801EA75C* actor;
    /* 0x4 */ u8 type;
    /* 0x8 */ s32 unk_0x8;
} UnkEntry_801EA75C;

typedef struct UnkList_801EA75C {
    /* 0x00 */ UnkEntry_801EA75C entries[8];
    /* 0x60 */ s32 count;
} UnkList_801EA75C;

extern const f32 lbl_8053F660;

void fn_801E8EB4(UnkActor_801EA75C* actor, s32 arg1, s32 layer, const Vec2f_801EA75C* pos);
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f_801EA75C* pos, s32 params, s32 arg5, s32 arg6);

static inline void Vec3f_set(Vec3f_801EA75C* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

void fn_801EA75C(UnkList_801EA75C* self, u8 type, u8 arg2, s32 arg3, s32 layer, const Vec2f_801EA75C* pos) {
    s32 i;

    for (i = 0; i < self->count; i++) {
        if (type == self->entries[i].type) {
            break;
        }
    }

    if (i < self->count) {
        if (self->entries[i].actor != NULL) {
            if (arg2 != 0) {
                self->entries[i].actor->unk_0x94 = arg2;
            }
            fn_801E8EB4(self->entries[i].actor, arg3, layer, pos);
        }
    } else {
        Vec3f_801EA75C actorPos;
        s32 id;
        f32 x;
        f32 y;

        y = pos->y;
        x = pos->x;
        self->entries[self->count].type = type;
        Vec3f_set(&actorPos, x, y, lbl_8053F660);
        id = fn_801F9484(fn_801F856C(), 'FSOB', layer, &actorPos, type, -1, -1);
        if (id >= 0) {
            self->entries[self->count].actor = fn_801F666C(fn_801F856C(), id);
            if (self->entries[self->count].actor != NULL) {
                if (arg2 != 0) {
                    self->entries[i].actor->unk_0x94 = arg2;
                }
                fn_801E8EB4(self->entries[self->count].actor, arg3, layer, pos);
                self->count++;
            }
        }
    }
}
