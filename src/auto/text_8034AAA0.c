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

typedef struct UnkActor_8034AAA0 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0xC4 - 0x18];
    /* 0x0C4 */ u8 unk_0x0C4;
    /* 0x0C5 */ u8 unk_0x0C5[0x24C - 0xC5];
    /* 0x24C */ s32 unk_0x24C; /* number of 'NIWA' actors to bring */
    /* 0x250 */ u8 unk_0x250[0x25C - 0x250];
    /* 0x25C */ s32 unk_0x25C; /* 'NIWA': index into unk_0x274; here: the next lbl_80472158 entry */
    /* 0x260 */ u8 unk_0x260[0x274 - 0x260];
    /* 0x274 */ s32 unk_0x274[4]; /* 'NIWA' actors in the area, by their unk_0x25C */
    /* 0x284 */ u8 unk_0x284[0x28C - 0x284];
    /* 0x28C */ u8 unk_0x28C[3]; /* lbl_80472158 entry announced */
    /* 0x28F */ u8 unk_0x28F[0x2A8 - 0x28F];
    /* 0x2A8 */ u8 unk_0x2A8; /* 'NIWA': in the area */
} UnkActor_8034AAA0;

typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern void* lbl_8053AF80;
extern const s32 lbl_80472158[3]; /* numbers of missing actors to announce: 10, 5, 1 */
extern const f32 lbl_80542528; /* 24.0f */
extern const f32 lbl_8054252C;
extern const f32 lbl_80542530;
extern const f32 lbl_80542534;

void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F78F4(void* manager, u32 name, s32 prevId); /* next actor id with that name, -1 if none */
s32 fn_8043D67C(UnkClass_8053AED0* self, u32 messageIndex, s32 player, s32 arg3);
void fn_80458508(void* arg0, s32 arg1);

static inline void UnkRect_set(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->left = left;
    rect->top = top;
    rect->right = right;
    rect->bottom = bottom;
}

static inline void UnkRect_move(UnkRect* rect, f32 x, f32 y) {
    rect->left += x;
    rect->top += y;
    rect->right += x;
    rect->bottom += y;
}

static inline u8 UnkRect_contains(const UnkRect* rect, f32 x, f32 y) {
    u8 result = FALSE;

    if (x >= rect->left && y >= rect->top && x < rect->right && y < rect->bottom) {
        result = TRUE;
    }
    return result;
}

static inline u8 UnkRect_containsPos(const UnkRect* rect, const Vec3f* pos) {
    u8 result = FALSE;

    if (pos->x >= rect->left && pos->y >= rect->top && pos->x < rect->right && pos->y < rect->bottom) {
        result = TRUE;
    }
    return result;
}

/* steps id to the next actor with that name, FALSE if there is none */
static inline BOOL nextActorId(u32 name, s32* id) {
    s32 nextId = fn_801F78F4(fn_801F856C(), name, *id);
    *id = nextId;
    return nextId >= 0;
}

s32 fn_8034AAA0(UnkActor_8034AAA0* self) {
    UnkRect rect;
    UnkRect area;
    f32 x;
    f32 y;
    s32 id = -1;
    s32 count = 0;
    s32 missing;

    UnkRect_set(&area, lbl_80542528, lbl_8054252C, lbl_80542530, lbl_80542534);
    rect = area;
    x = self->mPos.x;
    y = self->mPos.y;
    UnkRect_move(&rect, x, y);
    self->unk_0x274[0] = 0;
    self->unk_0x274[1] = 0;
    self->unk_0x274[2] = 0;
    self->unk_0x274[3] = 0;

    while (TRUE) {
        UnkActor_8034AAA0* actor;

        if (!nextActorId('NIWA', &id)) {
            break;
        }
        actor = fn_801F666C(fn_801F856C(), id);
        if (actor != NULL && self->mLayer == actor->mLayer && actor->mPos.z < lbl_8054252C &&
            UnkRect_containsPos(&rect, &actor->mPos) == TRUE && !actor->unk_0x0C4) {
            count++;
            actor->unk_0x2A8 = 1;
            self->unk_0x274[actor->unk_0x25C]++;
        }
    }

    missing = lbl_80472158[self->unk_0x25C];
    if (missing >= self->unk_0x24C - count && !self->unk_0x28C[self->unk_0x25C]) {
        fn_8043D67C(lbl_8053AED0, 0x42A, 0, missing);
        self->unk_0x28C[self->unk_0x25C] = 1;
        if (self->unk_0x25C == 2) {
            fn_80458508(lbl_8053AF80, 1);
        }
        if (self->unk_0x25C < 2) {
            self->unk_0x25C++;
        }
    }
    return count;
}
