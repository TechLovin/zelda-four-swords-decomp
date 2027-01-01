// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Rect {
    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} Rect;

/* same object as in text_80212800.c (constructor); member names are inferred */
typedef struct UnkActor_80212288 {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0xC - 0x8];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x54 - 0x18];
    /* 0x054 */ Vec3f mScale;
    /* 0x060 */ Rect unk_0x60;
    /* 0x070 */ Rect unk_0x70;
    /* 0x080 */ Rect unk_0x80;
    /* 0x090 */ u32 mParams; /* spawn parameters */
    /* 0x094 */ u8 unk_0x094[0x98 - 0x94];
    /* 0x098 */ s32 unk_0x98;
    /* 0x09C */ u8 unk_0x09C[0xB0 - 0x9C];
    /* 0x0B0 */ s32 unk_0xB0;
    /* 0x0B4 */ u8 unk_0x0B4[0x108 - 0xB4];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x194 - 0x10C];
    /* 0x194 */ u8 unk_0x194;
    /* 0x195 */ u8 unk_0x195[0x198 - 0x195];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x230 - 0x19C];
    /* 0x230 */ u32 mFlags;
    /* 0x234 */ u8 unk_0x234[0x244 - 0x234];
    /* 0x244 */ s32 unk_0x244;
    /* 0x248 */ s32 mState;
    /* 0x24C */ s32 unk_0x24C;
    /* 0x250 */ s32 unk_0x250;
    /* 0x254 */ f32 unk_0x254;
    /* 0x258 */ f32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x2A8 - 0x25C];
    /* 0x2A8 */ s32 mSize; /* 0-2 */
    /* 0x2AC */ s32 mType; /* 0-4 */
    /* 0x2B0 */ s32 unk_0x2B0;
    /* 0x2B4 */ s32 unk_0x2B4;
    /* 0x2B8 */ s32 mSwitch;
    /* 0x2BC */ u8 unk_0x2BC;
    /* 0x2BD */ u8 unk_0x2BD[0x388 - 0x2BD];
    /* 0x388 */ s32 mChildId;
    /* 0x38C */ s32 unk_0x38C;
    /* 0x390 */ f32 mSmallScale;
    /* 0x394 */ f32 mLargeScale;
    /* 0x398 */ f32 unk_0x398;
    /* 0x39C */ f32 unk_0x39C;
    /* 0x3A0 */ f32 unk_0x3A0;
    /* 0x3A4 */ f32 unk_0x3A4;
    /* 0x3A8 */ f32 unk_0x3A8;
} UnkActor_80212288;

typedef struct UnkEntry_801902C0 {
    /* 0x00 */ Vec3f mPos;
    /* 0x0C */ f32 mScale;
    /* 0x10 */ f32 unk_0x10;
    /* 0x14 */ f32 unk_0x14;
    /* 0x18 */ u8 unk_0x18[0x24 - 0x18];
} UnkEntry_801902C0; /* size 0x24 */

/* same object as in text_8019169C.c */
typedef struct UnkStruct_801902C0 {
    /* 0x000 */ u8 unk_0x000[0x340];
    /* 0x340 */ UnkEntry_801902C0 mEntries[10];
    /* 0x4A8 */ s32 mEntryCount;
} UnkStruct_801902C0;

typedef struct UnkList {
    /* 0x00 */ s32 mEntries[32];
    /* 0x80 */ s32 mCount;
} UnkList;

extern const f32 lbl_8053FAF8; /* 0.0f */
extern const f32 lbl_8053FB00; /* 16.0f */
extern const f32 lbl_8053FB04; /* 2.0f */
extern const f32 lbl_8053FB10; /* 3.0f */
extern const f32 lbl_8053FB14; /* 1.0f */
extern const f32 lbl_8053FB24; /* 5.0f */
extern const f32 lbl_8053FB28; /* 6.0f */
extern const f32 lbl_8053FB2C; /* 8.0f */
extern const f32 lbl_8053FB30; /* 0.75f */
extern const f32 lbl_8053FB34; /* 0.4f */
extern const f32 lbl_8053FB38; /* 2.2f */
extern const f32 lbl_8053FB3C; /* 0.7f */
extern const f32 lbl_8053FB40; /* -1.0f */
extern const f32 lbl_8053FB44; /* 0.1f */

UnkStruct_801902C0* fn_801902C0(void);
void fn_801D0ED0(UnkActor_80212288* self);
void* fn_801F666C(void* manager, s32 id);
void* fn_801F856C(void); /* actor manager */
s32 fn_801F9484(void* manager, s32 type, s32 layer, const Vec3f* pos, s32 params, s32 arg5, s32 arg6);
UnkList* fn_80212AC0(void);
void fn_80212BFC(UnkList* self, s32 value);
void fn_80212ECC(void* self);
void fn_80212F5C(void* self);
void* fn_802D6A9C(void);
void fn_802D8050(void* self, s32 index, u8 set, u8 value);

static inline void Vec3f_set(Vec3f* self, f32 x, f32 y, f32 z) {
    self->x = x;
    self->y = y;
    self->z = z;
}

static inline void Rect_set(Rect* self, f32 left, f32 top, f32 right, f32 bottom) {
    self->left = left;
    self->top = top;
    self->right = right;
    self->bottom = bottom;
}

static inline void Rect_copy(Rect* self, const Rect* other) {
    self->left = other->left;
    self->top = other->top;
    self->right = other->right;
    self->bottom = other->bottom;
}

static inline s32 clamp(s32 value, s32 min, s32 max) {
    if (value > max) {
        value = max;
    } else if (value < min) {
        value = min;
    }
    return value;
}

static inline void clampMin(f32* value, f32 min) {
    if (*value < min) {
        *value = min;
    }
}

static inline void setSwitch(s32 index) {
    if (index != 0) {
        fn_802D8050(fn_802D6A9C(), index, TRUE, 0xFF);
    }
}

static inline void closeChild(s32 id) {
    if (id >= 0) {
        void* child = fn_801F666C(fn_801F856C(), id);

        if (child != NULL) {
            fn_80212ECC(child);
        }
    }
}

static inline u8 isVisible(const UnkActor_80212288* self) {
    u8 result = FALSE;

    if (self->mState != 0 && lbl_8053FAF8 != self->mScale.x && lbl_8053FAF8 != self->unk_0x398) {
        result = TRUE;
    }
    return result;
}

static inline void UnkStruct_801902C0_add(UnkStruct_801902C0* self, const Vec3f* pos, f32 scale, f32 arg2, f32 arg3) {
    if (self->mEntryCount < 10) {
        UnkEntry_801902C0* entry = &self->mEntries[self->mEntryCount];

        entry->mPos.x = pos->x;
        entry->mPos.y = pos->y;
        entry->mPos.z = pos->z;
        entry->mScale = scale;
        entry->unk_0x10 = arg2;
        entry->unk_0x14 = arg3;
        self->mEntryCount++;
    }
}

void fn_80212288(UnkActor_80212288* self) {
    fn_801D0ED0(self);

    self->mSize = clamp(self->mParams & 7, 0, 2);
    switch (self->mSize) {
        case 0:
            self->mSmallScale = lbl_8053FB14;
            self->mLargeScale = lbl_8053FB04;
            break;
        case 1:
            self->mSmallScale = lbl_8053FB10;
            self->mLargeScale = lbl_8053FB24;
            break;
        case 2:
            self->mSmallScale = lbl_8053FB28;
            self->mLargeScale = lbl_8053FB2C;
            break;
    }
    if ((self->mParams >> 3) & 1) {
        self->mFlags |= 0x4000;
    }
    if ((self->mParams >> 4) & 1) {
        self->mFlags |= 0x2000;
    }
    self->unk_0x2BC = (self->mParams >> 5) & 7;
    self->mType = clamp((self->mParams >> 8) & 0xF, 0, 4);
    switch ((self->mParams >> 12) & 3) {
        case 0:
            self->unk_0x3A4 = lbl_8053FB30;
            self->unk_0x3A8 = lbl_8053FB34;
            break;
        case 1:
            self->unk_0x3A4 = lbl_8053FB38;
            self->unk_0x3A8 = lbl_8053FB3C;
            break;
        default:
            self->unk_0x3A4 = lbl_8053FB10;
            self->unk_0x3A8 = lbl_8053FB14;
            break;
    }
    if ((self->mParams >> 25) & 1) {
        self->mFlags |= 0x10000;
    }
    if ((self->mParams >> 26) & 1) {
        self->mFlags |= 0x8000;
    }
    self->mSwitch = (self->mParams >> 15) & 0x1F;
    self->unk_0x2B4 = (self->mParams >> 20) & 0x1F;
    self->unk_0x2B0 = (self->mParams >> 27) & 0x1F;

    Rect_set(&self->unk_0x60, lbl_8053FB14, lbl_8053FB14, lbl_8053FB40, lbl_8053FB40);
    Rect_copy(&self->unk_0x70, &self->unk_0x60);
    Rect_set(&self->unk_0x80, lbl_8053FB14, lbl_8053FB14, lbl_8053FB40, lbl_8053FB40);
    self->unk_0xB0 = 0;
    self->unk_0x98 = 2;
    self->mFlags |= 0x380;
    self->unk_0x108 = 1000;
    self->unk_0x244 = self->unk_0x108;
    self->unk_0x194 = 1;

    if (self->mType == 0) {
        if (self->mFlags & 0x4000) {
            self->mState = 5;
            Vec3f_set(&self->mScale, self->mLargeScale, self->mLargeScale, self->mLargeScale);
        } else {
            self->mState = 3;
            Vec3f_set(&self->mScale, self->mSmallScale, self->mSmallScale, self->mSmallScale);
        }
        setSwitch(self->mSwitch);
        self->unk_0x398 = lbl_8053FB14;
    } else {
        self->mState = 0;
        Vec3f_set(&self->mScale, lbl_8053FAF8, lbl_8053FAF8, lbl_8053FAF8);
    }
    self->unk_0x24C = 0;
    self->unk_0x250 = -1;
    self->unk_0x254 = lbl_8053FAF8;
    self->unk_0x258 = lbl_8053FAF8;

    if (self->mFlags & 0x2000) {
        void* child;

        self->mChildId = fn_801F9484(fn_801F856C(), 'ARIJ', self->mLayer, &self->mPos, self->mId, -1, -1);
        child = fn_801F666C(fn_801F856C(), self->mChildId);
        if (child != NULL) {
            switch (self->mType) {
                case 0:
                    closeChild(self->mChildId);
                    break;
                case 3:
                    fn_80212F5C(child);
                    break;
            }
        }
    }

    if (self->mType == 4) {
        if (self->mFlags & 0x4000) {
            self->unk_0x39C = lbl_8053FB00 * self->mLargeScale;
        } else {
            self->unk_0x39C = lbl_8053FB00 * self->mSmallScale;
        }
        self->unk_0x39C -= lbl_8053FB00;
        if (self->unk_0x39C < lbl_8053FB44) {
            self->unk_0x39C = lbl_8053FB44;
        }
        self->unk_0x3A0 = lbl_8053FB00 * self->mLargeScale + lbl_8053FB00;
    } else {
        self->unk_0x39C = lbl_8053FB00 * self->mLargeScale;
        self->unk_0x3A0 = lbl_8053FAF8;
    }

    fn_80212BFC(fn_80212AC0(), self->mId);
    if (isVisible(self)) {
        UnkStruct_801902C0_add(fn_801902C0(), &self->mPos, self->mScale.x, self->unk_0x398, self->unk_0x3A8);
    }
}
