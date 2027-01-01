// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size: 0xC

/* a 'LIMT' actor */
typedef struct UnkLimt {
    /* 0x000 */ u8 unk_0x000[0x11D];
    /* 0x11D */ u8 unk_0x11D; /* visible? */
    /* 0x11E */ u8 unk_0x11E[0x24C - 0x11E];
    /* 0x24C */ s32 unk_0x24C; /* 0 to 4 */
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
} UnkLimt; // size unknown here

/* same object as in text_80121ABC.c and text_80124278.c */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x108 - 0x18];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x198 - 0x10C];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x24C - 0x19C];
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ u8 unk_0x250[0x332 - 0x250];
    /* 0x332 */ u8 unk_0x332;
    /* 0x333 */ u8 unk_0x333; /* unk_0x354 is counting */
    /* 0x334 */ u8 unk_0x334;
    /* 0x335 */ u8 unk_0x335;
    /* 0x336 */ u8 unk_0x336[0x354 - 0x336];
    /* 0x354 */ s32 unk_0x354;
    /* 0x358 */ u8 unk_0x358[0x360 - 0x358];
    /* 0x360 */ s32 count;
    /* 0x364 */ s32 ids[1]; // ids of the 'LIMT' actors, real length unknown
} UnkActor;

#pragma cplusplus on

extern "C" {
void* fn_801F856C(void); /* actor manager */
void* fn_801F666C(void* manager, s32 id);
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
void fn_801217EC(UnkActor* self, bool arg1);
}

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    dst->z = z;
    *(__vec2x32float__*)&dst->x = xy;
}

static inline UnkLimt* getLimt(s32 id) {
    return (UnkLimt*)fn_801F666C(fn_801F856C(), id);
}

static inline void createLimt(UnkActor* self, s32 index) {
    if (self->unk_0x332 != 0 && index < self->count && index >= 0) {
        s32 id;
        Vec3f pos;

        Vec3f_copy(&pos, &self->mPos);
        pos.x -= 8.0f * index + 16.0f;
        self->ids[index] = fn_801F9484(fn_801F856C(), 'LIMT', self->mLayer, &pos, 0, -1, -1);
        id = self->ids[index];
        if (id >= 0) {
            UnkLimt* limt = getLimt(id);
            if (limt != NULL) {
                limt->unk_0x11D = FALSE;
            }
        }
    }
}

static inline void createMissingLimts(UnkActor* self) {
    if (self->unk_0x332 != 0) {
        for (s32 i = 0; i < self->count; i++) {
            if (self->ids[i] < 0) {
                createLimt(self, i);
            }
        }
    }
}

static inline s32 clampAmount(s32 amount) {
    if (amount < 0) {
        amount = 0;
    }
    if (amount >= 4) {
        amount = 4;
    }
    return amount;
}

static inline void setLimtAmount(UnkActor* self, UnkLimt* limt, s32 amount) {
    limt->unk_0x250 = self->mId;
    limt->unk_0x254 = -28.0f;
    limt->unk_0x24C = amount;
}

static inline void UnkLimt_set(UnkLimt* limt, s32 amount, s32 id, f32 offset) {
    limt->unk_0x250 = id;
    limt->unk_0x254 = offset;
    limt->unk_0x24C = amount;
}

void fn_801217EC(UnkActor* self, bool arg1) {
    if (self->unk_0x332 != 0) {
        createMissingLimts(self);
        for (s32 i = 0; i < self->count; i++) {
            UnkLimt* limt = getLimt(self->ids[i]);
            if (limt == NULL) {
                self->ids[i] = -1;
                continue;
            }
            if (self->unk_0x333 != 0 || arg1 || self->unk_0x335 != 0) {
                limt->unk_0x11D = TRUE;
            } else {
                limt->unk_0x11D = FALSE;
            }
            if (arg1) {
                if (self->unk_0x24C < 8) {
                    UnkLimt_set(limt, clampAmount(self->unk_0x108 + 2 - i * 4), self->mId, -28.0f);
                } else if (self->unk_0x24C < 12) {
                    UnkLimt_set(limt, self->unk_0x108, self->mId, -28.0f);
                } else {
                    limt->unk_0x11D = FALSE;
                }
            } else if (self->unk_0x335 != 0) {
                UnkLimt_set(limt, clampAmount(self->unk_0x108 - i * 4), self->mId, -28.0f);
            } else if (self->unk_0x333 != 0) {
                if (self->unk_0x354 < 45) {
                    UnkLimt_set(limt, clampAmount(self->unk_0x108 + 2 - i * 4), self->mId, -28.0f);
                } else {
                    UnkLimt_set(limt, clampAmount(self->unk_0x108 - i * 4), self->mId, -28.0f);
                }
            }
        }
    }
}
