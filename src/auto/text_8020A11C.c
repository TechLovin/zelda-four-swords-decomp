// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f; // size 0x8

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

typedef struct UnkStruct_801EAB0C {
    /* 0x00 */ u8 unk_0x00[4]; /* per-player cooldown */
} UnkStruct_801EAB0C;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x70 - 0x8];
    /* 0x070 */ UnkRect unk_0x070;
    /* 0x080 */ u8 unk_0x080[0x1DC - 0x80];
    /* 0x1DC */ UnkStruct_801EAB0C unk_0x1DC;
} UnkActor;

extern const f32 lbl_8053F964; /* 0.0f */
extern const f32 lbl_8053F96C; /* 0.1f */

void fn_801CB538(u32 layer, const Vec3f* pos, s32 arg2, s32 arg3);
u8 fn_801CC538(s32 index, const Vec2f* pos, Vec3f* outDelta, s32* outId);
u8 fn_801CC640(s32 playerIndex, s32* outId, Vec3f* pos);
u8 fn_801CC820(s32 playerIndex, Vec3f* pos);
u8 fn_801EAC20(UnkStruct_801EAB0C* arg0, s32 index);
u8 fn_801EAC54(UnkStruct_801EAB0C* arg0, s32 id);
void fn_801F317C(UnkActor* actor, UnkRect* rect);
/* these return the index of the player whose hit box touches rect, or < 0 */
s32 fn_8023AA18(const UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AC74(UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AD54(UnkRect* rect, s32 layer, Vec2f* outPos);
s32 fn_8023AE34(UnkRect* rect, s32 layer, Vec2f* outPos);

static inline void Vec3f_set(Vec3f* v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

u8 fn_8020A11C(UnkActor* self) {
    UnkRect rect;
    Vec3f effectPos;
    Vec2f hitPos;
    s32 id;
    s32 index;
    u8 isHit;
    u8 isPlayerHit;
    u8 result;

    if (self->unk_0x070.right - self->unk_0x070.left <= lbl_8053F964 ||
        self->unk_0x070.bottom - self->unk_0x070.top <= lbl_8053F964) {
        return FALSE;
    }
    id = -1;
    isHit = FALSE;
    isPlayerHit = FALSE;
    fn_801F317C(self, &rect);
    index = fn_8023AE34(&rect, self->mLayer, &hitPos);
    if (index >= 0) {
        isHit = fn_801CC820(index, NULL);
    } else {
        index = fn_8023AA18(&rect, self->mLayer, &hitPos);
        if (index >= 0) {
            isPlayerHit = TRUE;
        } else {
            index = fn_8023AC74(&rect, self->mLayer, &hitPos);
            if (index >= 0) {
                fn_801CC538(index, &hitPos, NULL, &id);
            } else {
                index = fn_8023AD54(&rect, self->mLayer, &hitPos);
                if (index >= 0) {
                    fn_801CC640(index, &id, NULL);
                }
            }
        }
    }
    result = FALSE;
    if (index >= 0) {
        if (isPlayerHit) {
            if (fn_801EAC20(&self->unk_0x1DC, index)) {
                result = TRUE;
            }
        } else if (isHit || (id >= 0 && fn_801EAC54(&self->unk_0x1DC, id))) {
            result = TRUE;
        }
        if (result) {
            Vec3f_set(&effectPos, hitPos.x, hitPos.y, lbl_8053F96C);
            fn_801CB538(self->mLayer, &effectPos, 0, 0);
        }
    }
    return result;
}
