// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct GXRenderModeObj {
    /* 0x00 */ s32 viTVmode;
    /* 0x04 */ u16 fbWidth;
    /* 0x06 */ u16 efbHeight;
} GXRenderModeObj;

typedef struct JUTVideo {
    /* 0x00 */ void* vtable;
    /* 0x04 */ GXRenderModeObj* mRenderObj;
} JUTVideo;

typedef struct UnkCamera UnkCamera;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ UnkCamera* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkClass_8053AED0 {
    /* 0x00 */ u8 unk_0x00[0xDC];
    /* 0xDC */ u8 unk_0xDC; /* flags: one bit per screen position in use */
} UnkClass_8053AED0;

typedef struct UnkStruct_80418B64 {
    /* 0x000 */ u8 unk_0x000[0x218];
    /* 0x218 */ u8 unk_0x218; /* the player is in the lower part of the screen */
} UnkStruct_80418B64;

extern JUTVideo* lbl_8053A980; /* JUTVideo::sManager */
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern const f32 lbl_805439F0;          /* 1.0f / 3.0f */
extern const f32 lbl_805439F4;          /* 2.0f / 3.0f */

s32 fn_8022EA0C(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
void fn_8030C5F0(UnkCamera* self, const Vec3f* pos, u8 arg2, u8 arg3, Vec3f* out);

static inline int getEfbHeight(JUTVideo* video) {
    return video->mRenderObj->efbHeight;
}

static inline BOOL isPositionUsed(const UnkClass_8053AED0* self, s32 bit) {
    if (((self->unk_0xDC >> bit) & 1) == 1) {
        return TRUE;
    }
    return FALSE;
}

static inline s32 getFlag(const UnkClass_8053AED0* self, s32 bit) {
    return (self->unk_0xDC >> bit) & 1;
}

/* the first free position, starting at the top of the screen */
static inline s32 getFreePositionFromTop(const UnkClass_8053AED0* self) {
    if (getFlag(self, 0) == 1) {
        if (getFlag(self, 1) == 1) {
            if (getFlag(self, 2) == 1) {
                if (getFlag(self, 3) == 1) {
                    return 4;
                }
                return 3;
            }
            return 1;
        }
        return 2;
    }
    return 0;
}

/* the first free position, starting at the bottom of the screen */
static inline s32 getFreePositionFromBottom(const UnkClass_8053AED0* self) {
    if (getFlag(self, 2) == 1) {
        if (getFlag(self, 3) == 1) {
            if (getFlag(self, 0) == 1) {
                if (getFlag(self, 1) == 1) {
                    return 4;
                }
                return 2;
            }
            return 0;
        }
        return 3;
    }
    return 1;
}

s32 fn_80418B64(UnkStruct_80418B64* self) {
    Vec3f screenPos;

    fn_8030C5F0(lbl_8053AB10->unk_0x24, fn_8023E724(fn_8022EA0C(0)), 0, 0, &screenPos);

    if (fn_8023DE58(0) >= 8) {
        self->unk_0x218 = 1;
    } else if (screenPos.y < lbl_805439F0 * getEfbHeight(lbl_8053A980)) {
        self->unk_0x218 = 0;
    } else if (screenPos.y > lbl_805439F4 * getEfbHeight(lbl_8053A980)) {
        self->unk_0x218 = 1;
    }

    if (self->unk_0x218) {
        if (isPositionUsed(lbl_8053AED0, 0)) {
            if (isPositionUsed(lbl_8053AED0, 1)) {
                if (isPositionUsed(lbl_8053AED0, 2)) {
                    if (isPositionUsed(lbl_8053AED0, 3)) {
                        return 4;
                    }
                    return 3;
                }
                return 1;
            }
            return 2;
        }
        return 0;
    }

    if (isPositionUsed(lbl_8053AED0, 2)) {
        if (isPositionUsed(lbl_8053AED0, 3)) {
            if (isPositionUsed(lbl_8053AED0, 0)) {
                if (isPositionUsed(lbl_8053AED0, 1)) {
                    return 4;
                }
                return 2;
            }
            return 0;
        }
        return 3;
    }
    return 1;
}
