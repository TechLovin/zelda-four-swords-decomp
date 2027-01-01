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
            self->unk_0x060.x1 = lbl_8053E868 + self->unk_0x26C.x;
            self->unk_0x060.y1 = lbl_8053E86C + self->unk_0x26C.y;
            self->unk_0x060.x2 = lbl_8053E84C + self->unk_0x26C.x;
            self->unk_0x060.y2 = lbl_8053E864 + self->unk_0x26C.y;
        } else {
            self->unk_0x060.x1 = lbl_8053E86C + self->unk_0x26C.x;
            self->unk_0x060.y1 = lbl_8053E874 + self->unk_0x26C.y;
            self->unk_0x060.x2 = lbl_8053E864 + self->unk_0x26C.x;
            self->unk_0x060.y2 = lbl_8053E870 + self->unk_0x26C.y;
        }
        self->unk_0x080 = self->unk_0x060;
        fn_801F2B7C(self, -100, -1, 1);
        break;
    case 2:
        self->unk_0x060.x1 = lbl_8053E87C + self->unk_0x26C.x;
        self->unk_0x060.y1 = lbl_8053E87C + self->unk_0x26C.y;
        self->unk_0x060.x2 = lbl_8053E878 + self->unk_0x26C.x;
        self->unk_0x060.y2 = lbl_8053E878 + self->unk_0x26C.y;
        if (player >= 0) {
            fn_801EEC98(self, self->mId, NULL, &direction, NULL, NULL, player, 2);
            if (direction >= 0 && (direction & 2) && fn_801F305C(self)) {
                fn_801F2618(self, NULL, 0);
                return;
            }
        }
        /* fallthrough */
    case 1:
        self->unk_0x060.x1 = lbl_8053E884 + self->unk_0x26C.x;
        self->unk_0x060.y1 = lbl_8053E86C + self->unk_0x26C.y;
        self->unk_0x060.x2 = lbl_8053E880 + self->unk_0x26C.x;
        self->unk_0x060.y2 = lbl_8053E864 + self->unk_0x26C.y;
        self->unk_0x080 = self->unk_0x060;
        fn_801F2B7C(self, -100, -1, 1);
        break;
    case 6:
        self->unk_0x060.x1 = lbl_8053E87C + self->unk_0x26C.x;
        self->unk_0x060.y1 = lbl_8053E87C + self->unk_0x26C.y;
        self->unk_0x060.x2 = lbl_8053E878 + self->unk_0x26C.x;
        self->unk_0x060.y2 = lbl_8053E878 + self->unk_0x26C.y;
        if (player >= 0) {
            fn_801EEC98(self, self->mId, NULL, &direction, NULL, NULL, player, 2);
            if (direction >= 0 && !(direction & 2) && fn_801F305C(self)) {
                fn_801F2618(self, NULL, 0);
                return;
            }
        }
        /* fallthrough */
    case 5:
        self->unk_0x060.x1 = lbl_8053E86C + self->unk_0x26C.x;
        self->unk_0x060.y1 = lbl_8053E884 + self->unk_0x26C.y;
        self->unk_0x060.x2 = lbl_8053E864 + self->unk_0x26C.x;
        self->unk_0x060.y2 = lbl_8053E880 + self->unk_0x26C.y;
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
