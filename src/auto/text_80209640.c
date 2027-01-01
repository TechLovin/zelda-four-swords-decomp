/* Functions from 0x80209640 to 0x802099F0, found by decomp-toolkit. */
#include "common.h"

#pragma cplusplus on
struct Vec2f {
    void set(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }
    void set(const Vec2f& other) {
        x = other.x;
        y = other.y;
    }
    void add(const Vec2f& other) {
        x += other.x;
        y += other.y;
    }
    void sub(const Vec2f& other) {
        x -= other.x;
        y -= other.y;
    }
    void scale(f32 factor) {
        x *= factor;
        y *= factor;
    }

    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
};

struct SinCosEntry {
    /* 0x0 */ f32 sin;
    /* 0x4 */ f32 cos;
};

/* Point going round an oval: two straight lines joined by two half circles */
struct UnkStruct_80209640 {
    /* 0x00 */ s32 mState; /* 0, 2: straight line, 1, 3: half circle, 4: leaving */
    /* 0x04 */ Vec2f mPos;
    /* 0x0C */ s32 unk_0x0C; /* direction of the first line, 0: towards mRight */
    /* 0x10 */ s16 mAngle;
    /* 0x12 */ s16 mAngleSpeed;
    /* 0x14 */ Vec2f mLeft;  /* center of the left half circle */
    /* 0x1C */ Vec2f mRight; /* center of the right half circle */
};

extern "C" {
extern SinCosEntry lbl_8052EBC0[]; /* JMath sin/cos table, 2048 entries */
extern const f32 lbl_8053F91C;     /* 1.2f, speed on the lines */
extern const f32 lbl_8053F938;     /* 125.0f, radius of the half circles */
}

static inline f32 sinShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].sin;
}

static inline f32 cosShort(s16 angle) {
    return lbl_8052EBC0[(u16)angle >> 5].cos;
}

/* Moves along a line, returns true at its end */
static inline bool moveStraight(UnkStruct_80209640* self, u8 toRight) {
    bool done = false;

    if (toRight) {
        self->mPos.x += lbl_8053F91C;
        if (self->mPos.x >= self->mRight.x) {
            self->mPos.x = self->mRight.x;
            done = true;
        }
    } else {
        self->mPos.x -= lbl_8053F91C;
        if (self->mPos.x <= self->mLeft.x) {
            self->mPos.x = self->mLeft.x;
            done = true;
        }
    }
    return done;
}

/* Moves along a half circle, returns true at its end */
static inline bool moveAround(UnkStruct_80209640* self, bool aroundRight) {
    bool done = false;
    Vec2f offset;

    self->mAngle += self->mAngleSpeed;
    if (aroundRight) {
        if (self->mAngle <= 0) {
            if (self->mAngleSpeed > 0) {
                self->mAngle = -0x8000;
            } else {
                self->mAngle = 0;
            }
            done = true;
        }
    } else {
        if (self->mAngle >= 0) {
            if (self->mAngleSpeed > 0) {
                self->mAngle = 0;
            } else {
                self->mAngle = -0x8000;
            }
            done = true;
        }
    }

    offset.x = sinShort(self->mAngle);
    offset.y = cosShort(self->mAngle);
    offset.scale(lbl_8053F938);
    if (aroundRight) {
        self->mPos.set(self->mRight);
    } else {
        self->mPos.set(self->mLeft);
    }
    self->mPos.add(offset);
    return done;
}

static inline bool isFirstLineToRight(UnkStruct_80209640* self) {
    return self->unk_0x0C == 0 ? true : false;
}

static inline u8 isSecondLineToRight(UnkStruct_80209640* self) {
    return self->unk_0x0C != 0;
}

static inline u8 isSecondLineToRightSet(UnkStruct_80209640* self) {
    u8 toRight = isSecondLineToRight(self);
    return toRight != false;
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80209640(UnkStruct_80209640* self, Vec2f* delta) {
    Vec2f old;
    bool toRight;

    old.set(self->mPos);

    switch (self->mState) {
        case 0:
            if (moveStraight(self, isFirstLineToRight(self))) {
                self->mState = 1;
            }
            break;
        case 1:
            if (moveAround(self, self->unk_0x0C == 0)) {
                self->mState = 2;
            }
            break;
        case 2:
            toRight = self->unk_0x0C != 0;
            if (moveStraight(self, toRight)) {
                self->mState = 3;
            }
            break;
        case 3:
            if (moveAround(self, self->unk_0x0C != 0)) {
                self->mState = 4;
            }
            break;
        case 4:
            if (self->unk_0x0C == 0) {
                self->mPos.x += lbl_8053F91C;
            } else {
                self->mPos.x -= lbl_8053F91C;
            }
            break;
    }

    if (delta != NULL) {
        delta->set(self->mPos);
        delta->sub(old);
    }
}
#pragma cplusplus reset
