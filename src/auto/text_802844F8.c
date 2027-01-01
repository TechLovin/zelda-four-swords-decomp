// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkRect {
    bool isInside(const Vec3f& pos) const { return pos.x >= left && pos.y >= top && pos.x < right && pos.y < bottom; }

    /* 0x0 */ f32 left;
    /* 0x4 */ f32 top;
    /* 0x8 */ f32 right;
    /* 0xC */ f32 bottom;
} UnkRect; // size 0x10

typedef struct UnkScene {
    /* 0x00 */ u8 unk_0x00[0xCC];
    /* 0xCC */ UnkRect unk_0xCC; // layers 0-7
} UnkScene;

typedef struct UnkPlayer {
    /* 0x0000 */ u8 unk_0x0[0x4];
    /* 0x0004 */ s32 mIndex;
    /* 0x0008 */ Vec3f mPos;
    /* 0x0014 */ u8 unk_0x14[0x3DC - 0x14];
    /* 0x03DC */ s32 mDirection;
    /* 0x03E0 */ u8 unk_0x3E0[0x3F8 - 0x3E0];
    /* 0x03F8 */ u8 mFrameTimer;
    /* 0x03F9 */ u8 mFrame;
    /* 0x03FA */ u8 unk_0x3FA[0x3FD - 0x3FA];
    /* 0x03FD */ u8 unk_0x3FD; // kind of walk, from the state before (see fn_802848F0)
    /* 0x03FE */ u8 unk_0x3FE; // frames in this state
    /* 0x03FF */ u8 unk_0x3FF[0x43F - 0x3FF];
    /* 0x043F */ u8 unk_0x43F;
    /* 0x0440 */ u8 unk_0x440;
    /* 0x0441 */ u8 unk_0x441[0x124D - 0x441];
    /* 0x124D */ u8 unk_0x124D;
} UnkPlayer;

extern "C" {
extern s32 lbl_8053A190; /* player index */
extern const f32 lbl_80540380; /* 3.0f */
extern const f32 lbl_805403B0; /* 2.0f */
extern const f32 lbl_80540408; /* 39.0f */

void fn_80231368(void);
u8 fn_80233EDC(s32 player);
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);
u8 fn_80248A24(UnkPlayer* player);
void fn_8024F0E8(UnkPlayer* player, s32 soundId);
u8 fn_80251AEC(UnkPlayer* player, s32 state); /* requests a state change */
u8 fn_8025F684(UnkPlayer* player);
void fn_8026152C(UnkPlayer* player, u8 isSlow);
void fn_8027E5BC(UnkPlayer* player, f32 speed);
UnkScene* fn_802D6A9C(void);
void fn_802844F8(UnkPlayer* self);
}

static inline u8 UnkRect_containsPoint(const UnkRect* rect, f32 x, f32 y) {
    u8 result = FALSE;

    if (x >= rect->left && y >= rect->top && x < rect->right && y < rect->bottom) {
        result = TRUE;
    }
    return result;
}

static inline u8 UnkRect_contains(const UnkRect* rect, const Vec3f* pos) {
    u8 result = FALSE;

    if (pos->x >= rect->left && pos->y >= rect->top && pos->x < rect->right && pos->y < rect->bottom) {
        result = TRUE;
    }
    return result;
}

void fn_802844F8(UnkPlayer* self) {
    UnkRect rect;
    u8 allInside = TRUE;
    s32 i;

    self->unk_0x3FE++;
    rect = fn_802D6A9C()->unk_0xCC;
    if (self->mDirection == 3 || self->mDirection == 2) {
        rect.top += lbl_80540408;
        rect.bottom -= lbl_80540408;
    } else {
        rect.left += lbl_80540408;
        rect.right -= lbl_80540408;
    }

    if (!UnkRect_containsPoint(&rect, self->mPos.x, self->mPos.y) || self->unk_0x3FE >= 40) {
        if (self->unk_0x3FD == 3) {
            fn_8027E5BC(self, lbl_80540380);
        } else {
            fn_8027E5BC(self, lbl_805403B0);
        }
    }

    for (i = 0; i < 4; i++) {
        if (fn_8023F264(i) && fn_80233EDC(i) && !UnkRect_contains(&rect, fn_8023E724(i))) {
            allInside = FALSE;
            break;
        }
    }

    if (allInside) {
        self->unk_0x124D = 0;
        if (self->unk_0x43F) {
            fn_80248A24(self);
            if (lbl_8053A190 == self->mIndex) {
                fn_80231368();
            }
        } else {
            if (fn_8025F684(self)) {
                fn_80251AEC(self, 0x12);
            } else if (self->unk_0x3FD == 1) {
                fn_80251AEC(self, 0x4A);
            } else if (self->unk_0x3FD == 2) {
                fn_80251AEC(self, 0x4B);
            } else if (self->unk_0x3FD == 3) {
                fn_80251AEC(self, 0xB);
            } else {
                fn_80251AEC(self, 0);
            }
            if (lbl_8053A190 == self->mIndex) {
                fn_80231368();
            }
        }
    }

    if (!self->unk_0x43F) {
        if (fn_8025F684(self)) {
            fn_8026152C(self, FALSE);
        } else if (self->unk_0x3FD == 0) {
            self->mFrameTimer++;
            if (self->mFrameTimer >= 16) {
                self->mFrameTimer = 0;
            }
            self->mFrame = self->mFrameTimer / 2;
        } else if (self->unk_0x3FD == 3) {
            self->mFrameTimer++;
            if (self->mFrameTimer >= 19) {
                self->mFrameTimer = 0;
            }
            if (self->mFrameTimer < 7) {
                self->mFrame = 0;
            } else if (self->mFrameTimer < 12) {
                self->mFrame = 1;
            } else {
                self->mFrame = 2;
            }
        } else {
            self->mFrameTimer++;
            if (self->mFrameTimer >= 24) {
                self->mFrameTimer = 0;
            }
            self->mFrame = self->mFrameTimer / 6;
        }
    }

    if (self->unk_0x440) {
        fn_8024F0E8(self, 0x1000D);
        fn_8024F0E8(self, 0x2003E);
    }
}
