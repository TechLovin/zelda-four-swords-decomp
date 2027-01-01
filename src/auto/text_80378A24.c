// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; /* size 0xC */

typedef struct UnkRect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; /* size 0x10 */

typedef struct UnkEntry_8020D60C {
    /* 0x00 */ u8 unk_0x00[0x18];
} UnkEntry_8020D60C;

typedef struct UnkList_8020D60C {
    /* 0x000 */ s32 mCount;
    /* 0x004 */ UnkEntry_8020D60C mEntries[80];
} UnkList_8020D60C; /* size 0x784 */

typedef struct UnkStruct_804CB8B0 {
    /* 0x000 */ u8 unk_0x0; /* index of the current list */
    /* 0x001 */ u8 unk_0x1; /* index of the other list */
    /* 0x004 */ UnkList_8020D60C mLists[2];
} UnkStruct_804CB8B0; /* size 0xF0C */

/* the object fn_8019169C resets */
typedef struct UnkStruct_801902C0 {
    /* 0x000 */ u8 unk_0x000[0x7D0];
    /* 0x7D0 */ Vec3f unk_0x7D0;
    /* 0x7DC */ s32 unk_0x7DC;
    /* 0x7E0 */ void* unk_0x7E0;
    /* 0x7E4 */ u8 unk_0x7E4[0x7EC - 0x7E4];
    /* 0x7EC */ u8 unk_0x7EC;
} UnkStruct_801902C0;

typedef struct UnkEffect UnkEffect;

/* ice block that melts once four fires burn around it; destroyed by fn_80378D18 */
typedef struct UnkActor {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ UnkRect unk_0x060;
    /* 0x070 */ u8 unk_0x070[0x198 - 0x70];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ UnkEffect* mEffect;
    /* 0x234 */ s32 mState;
    /* 0x238 */ f32 mHeight;
    /* 0x23C */ f32 mWidth;
    /* 0x240 */ u8 unk_0x240[0x244 - 0x240];
    /* 0x244 */ s32 mFadeTimer; /* fn_8037845C's timer, state and frame */
    /* 0x248 */ s32 mFadeState;
    /* 0x24C */ s32 mFadeFrame;
    /* 0x250 */ u8 unk_0x250;
    /* 0x251 */ u8 unk_0x251;
} UnkActor;

extern const f32 lbl_80542FD8; /* 1.0f */
extern const f32 lbl_80542FDC; /* 16.0f */
extern const f32 lbl_80542FE0;
extern const f32 lbl_80542FE4;
extern const f32 lbl_80542FE8;
extern const f32 lbl_80542FEC; /* 0.002f */
extern const f32 lbl_80542FF0;
extern const f64 lbl_80542FF8; /* 0.005 */
extern const f32 lbl_80543000; /* 0.01f */
extern const f32 lbl_80543004; /* 100.0f */

UnkEffect* fn_8013CC50(s32 layer, const Vec3f* pos, u16 id, s32 arg3, s32 arg4, void* arg5, void* arg6, u8 arg7, f32 scale);
UnkStruct_801902C0* fn_801902C0(void);
void fn_801EE434(UnkEffect* effect);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
UnkStruct_804CB8B0* fn_8020D58C(void);
void fn_8020D7D0(UnkList_8020D60C* self, s32 id);
s32 fn_80230498(s32 index, const Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
u8 fn_8023077C(void);
void fn_80239914(UnkRect* rect, s32 layer, s32 id);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8037845C(UnkActor* self);
s32 fn_80378680(UnkActor* self);
u8 fn_80378880(UnkActor* self); /* whether all four fires burn */

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void UnkActor_deleteEffect(UnkActor* self) {
    if (self->mEffect != NULL) {
        fn_801EE434(self->mEffect);
        self->mEffect = NULL;
    }
}

static inline void UnkActor_startFade(UnkActor* self) {
    s32 i;

    self->mFadeTimer = 50;
    self->mFadeState = 4;
    self->mFadeFrame = 0;
    for (i = 0; i < 4; i++) {
        fn_80230498(i, fn_8023E724(i), 0xE8, 0xFF, -0x80, -0x80, 1);
    }
}

static inline void UnkStruct_801902C0_show(UnkStruct_801902C0* self, const Vec3f* pos, s32 frame) {
    if (self->unk_0x7E0 != NULL && !self->unk_0x7EC) {
        self->unk_0x7D0.x = pos->x;
        self->unk_0x7D0.y = pos->y;
        self->unk_0x7D0.z = pos->z;
        self->unk_0x7DC = frame;
        self->unk_0x7EC = TRUE;
    }
}

void fn_80378A24(UnkActor* self) {
    UnkRect rect;
    UnkStruct_804CB8B0* manager;
    s32 id;
    s32 frame;

    if (fn_8037845C(self) == TRUE) {
        return;
    }

    rect.left = self->unk_0x060.left;
    rect.top = self->unk_0x060.top;
    rect.right = self->unk_0x060.right;
    rect.bottom = self->unk_0x060.bottom;
    rect.left += self->mPos.x;
    rect.top += self->mPos.y;
    rect.right += self->mPos.x;
    rect.bottom += self->mPos.y;
    fn_80239914(&rect, self->mLayer, self->mId);

    id = self->mId;
    manager = fn_8020D58C();
    fn_8020D7D0(&manager->mLists[manager->unk_0x0], id);
    fn_80378680(self);

    switch (self->mState) {
        case 0:
            self->unk_0x060.left = lbl_80542FE0;
            self->unk_0x060.top = lbl_80542FE4;
            self->unk_0x060.right = lbl_80542FE8;
            self->unk_0x060.bottom = lbl_80542FDC;
            if (fn_80378880(self) == TRUE) {
                if (self->mEffect == NULL) {
                    self->mEffect =
                        fn_8013CC50(self->mLayer, &self->mPos, 0x456, 0, 1, NULL, NULL, 1, lbl_80542FD8);
                }
                self->mHeight -= lbl_80542FEC;
                if (self->mHeight < lbl_80542FF0) {
                    self->mState = 1;
                }
                fn_801F0E34(self, 0x50087, 0);
            } else {
                UnkActor_deleteEffect(self);
            }
            break;
        case 1:
            fn_801F0E34(self, 0x50087, 0);
            self->mWidth -= lbl_80542FF8;
            if (self->mWidth < 0.01f) {
                self->mWidth = 0.01f;
            }
            self->mHeight -= lbl_80542FEC;
            if (self->mHeight < lbl_80542FEC) {
                self->mHeight = 0.01f;
                if (fn_8023077C()) {
                    s32 i = 0;

                    self->mFadeTimer = 50;
                    self->mFadeState = 4;
                    self->mFadeFrame = 0;
                    for (; i < 4; i++) {
                        fn_80230498(i, fn_8023E724(i), 0xE8, 0xFF, -0x80, -0x80, 1);
                    }
                }
                UnkActor_deleteEffect(self);
            }
            break;
    }

    Vec3f_set(&self->mScale, self->mWidth, lbl_80542FD8, self->mHeight);
    frame = 100 - (s32)(lbl_80543004 * self->mHeight);
    UnkStruct_801902C0_show(fn_801902C0(), &self->mPos, frame);
    self->unk_0x251 = TRUE;
}
