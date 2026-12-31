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

static inline s32 getFlag(u8 flags, s32 bit) {
    return (flags >> bit) & 1;
}

static inline BOOL isFlagSet(u8 flags, s32 bit) {
    if (((flags >> bit) & 1) == 1) {
        return TRUE;
    }
    return FALSE;
}

s32 fn_80418B64(UnkStruct_80418B64* self) {
    Vec3f screenPos;
    u8 flags;

    fn_8030C5F0(lbl_8053AB10->unk_0x24, fn_8023E724(fn_8022EA0C(0)), 0, 0, &screenPos);

    if (fn_8023DE58(0) >= 8) {
        self->unk_0x218 = 1;
    } else if (screenPos.y < lbl_805439F0 * getEfbHeight(lbl_8053A980)) {
        self->unk_0x218 = 0;
    } else if (screenPos.y > lbl_805439F4 * getEfbHeight(lbl_8053A980)) {
        self->unk_0x218 = 1;
    }

    if (self->unk_0x218) {
        flags = lbl_8053AED0->unk_0xDC;
        if (getFlag(flags, 0) == 1) {
            if (getFlag(flags, 1) == 1) {
                if (getFlag(flags, 2) == 1) {
                    if (getFlag(flags, 3) == 1) {
                        return 4;
                    } else {
                        return 3;
                    }
                } else {
                    return 1;
                }
            } else {
                return 2;
            }
        } else {
            return 0;
        }
    } else {
        flags = lbl_8053AED0->unk_0xDC;
        if (getFlag(flags, 2) == 1) {
            if (getFlag(flags, 3) == 1) {
                if (getFlag(flags, 0) == 1) {
                    if (getFlag(flags, 1) == 1) {
                        return 4;
                    } else {
                        return 2;
                    }
                } else {
                    return 0;
                }
            } else {
                return 3;
            }
        } else {
            return 1;
        }
    }
}
