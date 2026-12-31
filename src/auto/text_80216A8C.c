/* Functions from 0x80216A8C to 0x80217150, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkAnim {
    /* 0x00 */ s32 mAnim;
    /* 0x04 */ s32 mPrevAnim;
    /* 0x08 */ s32 mFrame;
    /* 0x0C */ s8 mDirection;
    /* 0x0D */ u8 mIndex;
    /* 0x10 */ s32 mTimer;
    /* 0x14 */ u32 mFlags;
} UnkAnim; // size: 0x18

typedef struct UnkActor {
    /* 0x000 */ u8 pad_0x000[0x340];
    /* 0x340 */ UnkAnim unk_0x340;
} UnkActor;

typedef struct UnkRect {
    /* 0x00 */ f32 mLeft;
    /* 0x04 */ f32 mTop;
    /* 0x08 */ f32 mRight;
    /* 0x0C */ f32 mBottom;
} UnkRect; // size: 0x10

typedef struct UnkActorRect {
    /* 0x00 */ UnkActor* mActor;
    /* 0x04 */ UnkRect mRect;
    /* 0x14 */ s32 mDirection;
} UnkActorRect; // size: 0x18

extern const f32 lbl_8053FC00; /* 0.0f */
extern const f32 lbl_8053FC08; /* 1.0f */
extern const f32 lbl_8053FC0C; /* -1.0f */
extern const f32 lbl_8053FC10; /* -8.0f */
extern const f32 lbl_8053FC14; /* 8.0f */
extern const f32 lbl_8053FC18; /* 16.0f */
extern const f32 lbl_8053FC1C; /* -16.0f */
extern const f32 lbl_8053FC20; /* 13.0f */
extern const f32 lbl_8053FC24; /* -13.0f */

static inline void setRect(UnkRect* rect, f32 left, f32 top, f32 right, f32 bottom) {
    rect->mLeft = left;
    rect->mTop = top;
    rect->mRight = right;
    rect->mBottom = bottom;
}

static inline void moveRect(UnkRect* rect, f32 x, f32 y) {
    rect->mLeft += x;
    rect->mTop += y;
    rect->mRight += x;
    rect->mBottom += y;
}

/* An empty rect: left > right, top > bottom. */
static inline void clearRect(UnkRect* rect) {
    setRect(rect, lbl_8053FC08, lbl_8053FC08, lbl_8053FC0C, lbl_8053FC0C);
}

/* A 16x16 rect, moved by (x, y) from the actor. */
static inline void setActorRect(UnkActorRect* self, f32 x, f32 y, s32 direction) {
    setRect(&self->mRect, lbl_8053FC10, lbl_8053FC10, lbl_8053FC14, lbl_8053FC14);
    moveRect(&self->mRect, x, y);
    self->mDirection = direction;
}

void fn_80216A8C(UnkActorRect* self) {
    UnkAnim* anim;

    clearRect(&self->mRect);
    anim = &self->mActor->unk_0x340;
    if (anim->mAnim == 2) {
        if (anim->mIndex >= 3) {
            switch (anim->mDirection) {
                case 0:
                    setActorRect(self, lbl_8053FC18, lbl_8053FC00, 0);
                    break;
                case 1:
                    setActorRect(self, lbl_8053FC1C, lbl_8053FC00, 1);
                    break;
                case 2:
                    setActorRect(self, lbl_8053FC00, lbl_8053FC18, 2);
                    break;
                case 3:
                    setActorRect(self, lbl_8053FC00, lbl_8053FC1C, 3);
                    break;
            }
        }
    } else if (anim->mAnim == 3) {
        if (anim->mIndex >= 1) {
            switch (anim->mDirection) {
                case 0:
                    setActorRect(self, lbl_8053FC18, lbl_8053FC00, 0);
                    break;
                case 1:
                    setActorRect(self, lbl_8053FC1C, lbl_8053FC00, 1);
                    break;
                case 2:
                    setActorRect(self, lbl_8053FC00, lbl_8053FC18, 2);
                    break;
                case 3:
                    setActorRect(self, lbl_8053FC00, lbl_8053FC1C, 3);
                    break;
            }
        }
    } else if (anim->mAnim == 6) {
        if (anim->mIndex >= 2) {
            switch (anim->mFrame) {
                case 0x90:
                case 0x9B:
                case 0xA1:
                    setActorRect(self, lbl_8053FC18, lbl_8053FC00, 0);
                    break;
                case 0x91:
                case 0x9C:
                case 0xA2:
                    setActorRect(self, lbl_8053FC20, lbl_8053FC20, 2);
                    break;
                case 0x92:
                case 0x9D:
                case 0xA3:
                    setActorRect(self, lbl_8053FC00, lbl_8053FC18, 2);
                    break;
                case 0x93:
                case 0x9E:
                case 0xA4:
                    setActorRect(self, lbl_8053FC24, lbl_8053FC20, 1);
                    break;
                case 0x94:
                case 0x97:
                case 0xA5:
                    setActorRect(self, lbl_8053FC1C, lbl_8053FC00, 1);
                    break;
                case 0x95:
                case 0x98:
                case 0xA6:
                    setActorRect(self, lbl_8053FC24, lbl_8053FC24, 3);
                    break;
                case 0x96:
                case 0x99:
                case 0x9F:
                    setActorRect(self, lbl_8053FC00, lbl_8053FC1C, 3);
                    break;
                case 0x8F:
                case 0x9A:
                case 0xA0:
                    setActorRect(self, lbl_8053FC20, lbl_8053FC24, 0);
                    break;
            }
        }
    }
}

void fn_80217128(UnkActorRect* self) {
    self->mActor = NULL;
    self->mDirection = 0;
    clearRect(&self->mRect);
}
