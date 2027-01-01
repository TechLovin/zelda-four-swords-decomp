// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec2f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
} Vec2f;

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct Rect {
    /* 0x0 */ f32 x1;
    /* 0x4 */ f32 y1;
    /* 0x8 */ f32 x2;
    /* 0xC */ f32 y2;
} Rect;

typedef struct UnkActor {
    /* 0x000 */ u8 unk_0x000[0x4];
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x008[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x018[0x60 - 0x18];
    /* 0x060 */ Rect unk_0x060; /* relative to mPos */
    /* 0x070 */ u8 unk_0x070[0x10];
    /* 0x080 */ Rect unk_0x080; /* relative to mPos */
    /* 0x090 */ u8 unk_0x090[0x198 - 0x90];
    /* 0x198 */ s32 mId;
    /* 0x19C */ u8 unk_0x19C[0x258 - 0x19C];
    /* 0x258 */ s32 unk_0x258;
    /* 0x25C */ u8 unk_0x25C[0x10];
    /* 0x26C */ Vec2f unk_0x26C;
} UnkActor;

extern const f32 lbl_8053E840;
extern const f32 lbl_8053E844;
extern const f32 lbl_8053E84C;
extern const f32 lbl_8053E864;
extern const f32 lbl_8053E868;
extern const f32 lbl_8053E86C;
extern const f32 lbl_8053E870;
extern const f32 lbl_8053E874;
extern const f32 lbl_8053E878;
extern const f32 lbl_8053E87C;
extern const f32 lbl_8053E880;
extern const f32 lbl_8053E884;

void fn_8013CC50(s32 layer, const Vec3f* pos, s32 id, s32 arg3, s32 arg4, s32 arg5, s32 arg6, s32 arg7, f32 scale);
void fn_801EEC98(UnkActor* self, s32 id, u16* angle, s32* direction, f32* distance, s32* outPlayer, s32 player, s32 arg7);
void fn_801F0E34(UnkActor* actor, u32 soundId, s32 arg2);
u8 fn_801F2618(UnkActor* actor, Vec3f* normal, s32 arg2);
s32 fn_801F285C(UnkActor* self, f32* outPos, s32* arg2, s32 arg3, s32 player);
u8 fn_801F2B7C(UnkActor* self, s32 arg1, s32 arg2, s32 arg3);
u8 fn_801F305C(UnkActor* self);
u8 fn_80237948(s32 index, f32* pos);

static inline void Rect_set(Rect* self, f32 x1, f32 y1, f32 x2, f32 y2) {
    self->x1 = x1;
    self->y1 = y1;
    self->x2 = x2;
    self->y2 = y2;
}

static inline void setRectA(UnkActor* self, f32 x1, f32 y1, f32 x2, f32 y2) {
    f32 x = self->unk_0x26C.x;
    f32 y = self->unk_0x26C.y;

    Rect_set(&self->unk_0x060, x1 + x, y1 + y, x2 + x, y2 + y);
}

static inline void setRectB(UnkActor* self, f32 x1, f32 y1, f32 x2, f32 y2) {
    Rect_set(&self->unk_0x060, x1 + self->unk_0x26C.x, y1 + self->unk_0x26C.y, x2 + self->unk_0x26C.x,
             y2 + self->unk_0x26C.y);
}

static inline void setRectC(UnkActor* self, f32 x1, f32 y1, f32 x2, f32 y2) {
    f32 left = x1 + self->unk_0x26C.x;
    f32 top = y1 + self->unk_0x26C.y;
    f32 right = x2 + self->unk_0x26C.x;
    f32 bottom = y2 + self->unk_0x26C.y;

    self->unk_0x060.x1 = left;
    self->unk_0x060.y1 = top;
    self->unk_0x060.x2 = right;
    self->unk_0x060.y2 = bottom;
}

static inline void setRectD(UnkActor* self, f32 x1, f32 y1, f32 x2, f32 y2) {
    f32 x = self->unk_0x26C.x;
    f32 y = self->unk_0x26C.y;

    x1 += x;
    y1 += y;
    x2 += x;
    y2 += y;
    Rect_set(&self->unk_0x060, x1, y1, x2, y2);
}

static inline void Vec2f_set(Vec2f* self, f32 x, f32 y) {
    self->x = x;
    self->y = y;
}

static inline void setRectE(UnkActor* self, f32 x1, f32 y1, f32 x2, f32 y2) {
    f32 x = self->unk_0x26C.x;
    f32 y = self->unk_0x26C.y;

    Vec2f_set((Vec2f*)&self->unk_0x060.x1, x1 + x, y1 + y);
    Vec2f_set((Vec2f*)&self->unk_0x060.x2, x2 + x, y2 + y);
}

static inline void setRectF(UnkActor* self, f32 x1, f32 y1, f32 x2, f32 y2) {
    f32 x = self->unk_0x26C.x;
    f32 y = self->unk_0x26C.y;
    f32 left = x1 + x;
    f32 top = y1 + y;
    f32 right = x2 + x;
    f32 bottom = y2 + y;

    self->unk_0x060.x1 = left;
    self->unk_0x060.y1 = top;
    self->unk_0x060.x2 = right;
    self->unk_0x060.y2 = bottom;
}

static inline void setRectG(UnkActor* self, f32 x1, f32 y1, f32 x2, f32 y2) {
    f32 bottom;
    f32 right;
    f32 top;
    f32 left;
    f32 y = self->unk_0x26C.y;
    f32 x = self->unk_0x26C.x;

    left = x1 + x;
    top = y1 + y;
    right = x2 + x;
    bottom = y2 + y;
    self->unk_0x060.x1 = left;
    self->unk_0x060.y1 = top;
    self->unk_0x060.x2 = right;
    self->unk_0x060.y2 = bottom;
}

/* rect around unk_0x26C */
static inline void setRect(UnkActor* self, f32 x1, f32 y1, f32 x2, f32 y2) {
    f32 x = self->unk_0x26C.x;
    f32 y = self->unk_0x26C.y;

    self->unk_0x060.x1 = x1 + x;
    self->unk_0x060.y1 = y1 + y;
    self->unk_0x060.x2 = x2 + x;
    self->unk_0x060.y2 = y2 + y;
}

void fn_801AF1EC(UnkActor* self) {
    s32 direction = -1;
    s32 player = -1;
    s32 i;
    s32 state;
    f32 x1;
    f32 y1;
    f32 x2;
    f32 y2;
    f32 x;
    f32 y;

    for (i = 0; i < 4; i++) {
        if (player < 0) {
            player = fn_801F285C(self, NULL, NULL, 1, i);
        }
    }

    state = self->unk_0x258;
    switch (state) {
    case 0:
    case 4:
        if (state == 0) {
            setRectA(self, lbl_8053E868, lbl_8053E86C, lbl_8053E84C, lbl_8053E864);
        } else {
            setRectB(self, lbl_8053E86C, lbl_8053E874, lbl_8053E864, lbl_8053E870);
        }
        self->unk_0x080 = self->unk_0x060;
        fn_801F2B7C(self, -100, -1, 1);
        break;
    case 2:
        setRectC(self, lbl_8053E87C, lbl_8053E87C, lbl_8053E878, lbl_8053E878);
        if (player >= 0) {
            fn_801EEC98(self, self->mId, NULL, &direction, NULL, NULL, player, 2);
            if (direction >= 0 && (direction & 2) && fn_801F305C(self)) {
                fn_801F2618(self, NULL, 0);
                return;
            }
        }
        /* fallthrough */
    case 1:
        setRectD(self, lbl_8053E884, lbl_8053E86C, lbl_8053E880, lbl_8053E864);
        self->unk_0x080 = self->unk_0x060;
        fn_801F2B7C(self, -100, -1, 1);
        break;
    case 6:
        setRectB(self, lbl_8053E87C, lbl_8053E87C, lbl_8053E878, lbl_8053E878);
        if (player >= 0) {
            fn_801EEC98(self, self->mId, NULL, &direction, NULL, NULL, player, 2);
            if (direction >= 0 && !(direction & 2) && fn_801F305C(self)) {
                fn_801F2618(self, NULL, 0);
                return;
            }
        }
        /* fallthrough */
    case 5:
        Rect_setAround(&self->unk_0x060, self->unk_0x26C.x, self->unk_0x26C.y, lbl_8053E86C, lbl_8053E884,
                       lbl_8053E864, lbl_8053E880);
        self->unk_0x080 = self->unk_0x060;
        fn_801F2B7C(self, -100, -1, 1);
        break;
    }

    x1 = self->unk_0x060.x1;
    y1 = self->unk_0x060.y1;
    x2 = self->unk_0x060.x2;
    y2 = self->unk_0x060.y2;
    x = self->mPos.x;
    y = self->mPos.y;
    for (i = 0; i < 4; i++) {
        s32 hit = fn_801F285C(self, NULL, NULL, 0, i);

        if (hit >= 0) {
            Vec2f center;

            x1 += x;
            y1 += y;
            x2 += x;
            y2 += y;
            center.x = lbl_8053E844 * (x1 - x2) + x2;
            center.y = lbl_8053E844 * (y1 - y2) + y2;
            if (fn_80237948(hit, &center.x)) {
                fn_8013CC50(self->mLayer, &self->mPos, 0x117, 0, 1, 0, 0, 1, lbl_8053E840);
                fn_8013CC50(self->mLayer, &self->mPos, 0x118, 0, 1, 0, 0, 1, lbl_8053E840);
                fn_801F0E34(self, 0x400D1, 0);
            }
        }
    }
}
