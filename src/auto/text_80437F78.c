// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct JPAEmitterManager JPAEmitterManager;
typedef struct UnkCamera UnkCamera;
typedef struct UnkClass_8053AED0 UnkClass_8053AED0;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct GXRenderModeObj {
    /* 0x00 */ u32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

typedef struct UnkStruct_8013C824 {
    /* 0x0 */ u8 unk_0x0[0xC];
    /* 0xC */ JPAEmitterManager* mEmitterManager;
} UnkStruct_8013C824;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0x1C4];
    /* 0x1C4 */ Vec3f unk_0x1C4[4]; // set by fn_80402FBC
    /* 0x1F4 */ u8 unk_0x1F4[0x236 - 0x1F4];
    /* 0x236 */ u8 unk_0x236; // bit per entry of unk_0x1C4 that has been set
} UnkStruct_80529DEC;

typedef struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 unk_0x00[0x30];
    /* 0x30 */ f32 unk_0x30; // scale of the effects
    /* 0x34 */ f32 unk_0x34; // vertical speed
    /* 0x38 */ u8 unk_0x38[0x40C - 0x38];
} UnkStruct_8050DB0C;

typedef struct UnkActor_80437F78 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x230 - 0x18];
    /* 0x230 */ JPABaseEmitter* mEmitters[4];
    /* 0x240 */ u8 mDirections[4]; // 0: y increases, 1: y decreases, 0xFF: not chosen yet
} UnkActor_80437F78;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const u16 lbl_80543C00[4]; /* effect ids */
extern const f32 lbl_80543C0C;
extern const f32 lbl_80543C10;
extern const f32 lbl_80543C14;

void fn_800EC240(JPAEmitterManager* self, JPABaseEmitter* emitter); // JPAEmitterManager::forceDeleteEmitter
UnkStruct_8013C824* fn_8013C824(void);
u8 fn_8013CB44(JPABaseEmitter* emitter, const Vec3f* pos, s32 layer, s32 priority, u8 checkHeight);
JPABaseEmitter* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8030C210(UnkCamera* self, const Vec3f* pos);
void fn_8030C5F0(UnkCamera* self, const Vec3f* pos, u8 arg2, u8 arg3, Vec3f* out);
void fn_8043E7CC(UnkClass_8053AED0* self, const Vec3f* pos);

static inline int JUTVideo_getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline void Vec3f_copy(Vec3f* __restrict dst, const Vec3f* __restrict src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

static inline void Vec3f_set(Vec3f* dst, f32 x, f32 y, f32 z) {
    dst->x = x;
    dst->y = y;
    dst->z = z;
}

static inline Vec3f* getUnk1C4(s32 index) {
    return &lbl_80529DEC.unk_0x1C4[index];
}

static inline void storeUnk1C4(s32 index, const Vec3f* pos) {
    Vec3f value;

    Vec3f_copy(&value, pos);
    lbl_80529DEC.unk_0x1C4[index].x = value.x;
    lbl_80529DEC.unk_0x1C4[index].y = value.y;
    lbl_80529DEC.unk_0x1C4[index].z = value.z;
}

// Same copies as fn_80402FBC.
static inline void setUnk1C4(s32 index, const Vec3f* pos) {
    Vec3f copy;

    Vec3f_copy(&copy, pos);
    storeUnk1C4(index, &copy);
}

static inline void showAtValue(const Vec3f* pos) {
    Vec3f value;

    Vec3f_copy(&value, pos);
    fn_8043E7CC(lbl_8053AED0, &value);
}

static inline void showAt(const Vec3f* pos) {
    Vec3f copy;

    Vec3f_copy(&copy, pos);
    showAtValue(&copy);
}

void fn_80437F78(UnkActor_80437F78* self) {
    s32 i;
    Vec3f* playerPos = fn_8023E724(0);

    self->mPos.x = playerPos->x;
    self->mPos.y = playerPos->y;
    self->mPos.z = playerPos->z;

    for (i = 0; i < 4; i++) {
        if (lbl_80529DEC.unk_0x236 & (u8)(1 << i)) {
            Vec3f pos;
            Vec3f screenPos;

            Vec3f_copy(&pos, getUnk1C4(i));
            fn_8030C5F0(lbl_8053AB10->unk_0x24, getUnk1C4(i), 0, 0, &screenPos);
            if (self->mDirections[i] == 0xFF) {
                if (screenPos.y > lbl_80543C0C * JUTVideo_getEfbHeight(lbl_8053A980)) {
                    self->mDirections[i] = 0;
                    pos.y += lbl_8050DB0C.unk_0x34;
                } else {
                    self->mDirections[i] = 1;
                    pos.y -= lbl_8050DB0C.unk_0x34;
                }
            } else if (screenPos.y > lbl_80543C10 * JUTVideo_getEfbHeight(lbl_8053A980)) {
                self->mDirections[i] = 0;
                pos.y += lbl_8050DB0C.unk_0x34;
            } else if (screenPos.y < lbl_80543C14 * JUTVideo_getEfbHeight(lbl_8053A980)) {
                self->mDirections[i] = 1;
                pos.y -= lbl_8050DB0C.unk_0x34;
            }
            setUnk1C4(i, &pos);
            if (self->mLayer < 8) {
                fn_8030C210(lbl_8053AB10->unk_0x24, getUnk1C4(i));
            }
            if (self->mEmitters[i] == NULL) {
                self->mEmitters[i] = fn_8013CC50(self->mLayer, getUnk1C4(i), lbl_80543C00[i], 1, 1, NULL, NULL, 1,
                                                 lbl_8050DB0C.unk_0x30);
                self->mEmitters[i]->mStatus |= 0x40;
            } else {
                fn_8013CB44(self->mEmitters[i], getUnk1C4(i), 1, 1, 1);
            }
            showAt(getUnk1C4(i));
        } else if (self->mEmitters[i] != NULL) {
            JPAEmitterManager* manager = fn_8013C824()->mEmitterManager;
            fn_800EC240(manager, self->mEmitters[i]);
            self->mEmitters[i] = NULL;
        }
    }
}
