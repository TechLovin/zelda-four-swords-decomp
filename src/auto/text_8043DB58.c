// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x24];
    /* 0x24 */ void* unk_0x24;
} UnkStruct_8053AB10;

typedef struct UnkClass_8053AED0 {
    /* 0x000 */ u8 unk_0x000[0xDC];
    /* 0x0DC */ u8 unk_0xDC;
    /* 0x0DD */ u8 unk_0xDD;
    /* 0x0DE */ u8 unk_0x0DE[0x2];
    /* 0x0E0 */ s32 unk_0xE0;
    /* 0x0E4 */ s32 unk_0xE4;
    /* 0x0E8 */ u8 unk_0x0E8[0x16D];
    /* 0x255 */ u8 unk_0x255;
    /* 0x256 */ u8 unk_0x256[0x3A];
    /* 0x290 */ void* unk_0x290;
    /* 0x294 */ void* unk_0x294;
    /* 0x298 */ void* unk_0x298;
    /* 0x29C */ void* unk_0x29C;
    /* 0x2A0 */ void* unk_0x2A0;
    /* 0x2A4 */ void* unk_0x2A4;
    /* 0x2A8 */ void* unk_0x2A8;
    /* 0x2AC */ void* unk_0x2AC;
    /* 0x2B0 */ void* unk_0x2B0;
    /* 0x2B4 */ void* unk_0x2B4;
} UnkClass_8053AED0;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern void* lbl_8053AEF0;

void fn_8030C5F0(void* self, const Vec3f* pos, u8 arg2, u8 arg3, Vec3f* out);
void fn_8041FC2C(void* self);
void fn_804263A8(void* self);
void fn_80443688(void* self);
void fn_80445D24(void* self);
void fn_80446DB0(void* self);
void fn_804479A0(void* self);
void fn_80448334(void* self);
void fn_804490B8(void* self);
void fn_8044A06C(void* self);
void fn_8044AFD8(void* self);
void fn_8043DF8C(UnkClass_8053AED0* self, f32 x, f32 y);
void fn_8043E7CC(UnkClass_8053AED0* self, const Vec3f* pos);
void fn_80440928(f32 x, f32 y);

u8 fn_8043DF24(f32 centerX, f32 centerY, f32 x, f32 y, f32 margin) {
    f32 left = centerX - 94.0f - margin;
    f32 top = centerY - 61.5f - margin;
    f32 right = margin + (94.0f + centerX);
    f32 bottom = margin + (61.5f + centerY);

    if (x >= left && x <= right && y >= top && y <= bottom) {
        return 0;
    }
    return 1;
}

void fn_8043E7CC(UnkClass_8053AED0* self, const Vec3f* pos) {
    Vec3f screenPos;

    fn_8030C5F0(lbl_8053AB10->unk_0x24, pos, 0, 0, &screenPos);
    fn_80440928(screenPos.x, screenPos.y);
}

void fn_8043EDE8(UnkClass_8053AED0* self, s32 arg1) {
    self->unk_0xE0 = arg1;
    self->unk_0xE4 = 30;
}

void fn_8043EDF8(UnkClass_8053AED0* self) {
    self->unk_0xDD = 0;
    self->unk_0xDC = 0;
    self->unk_0x255 = 0;
    if (lbl_8053AAF8->unk_0x7F != 0) {
        fn_8041FC2C(self->unk_0x290);
        if (self->unk_0x2B0 != NULL) {
            fn_8044A06C(self->unk_0x2B0);
        }
        if (self->unk_0x29C != NULL) {
            fn_80445D24(self->unk_0x29C);
        }
        if (self->unk_0x2A8 != NULL) {
            fn_80448334(self->unk_0x2A8);
        }
        if (self->unk_0x2B4 != NULL) {
            fn_8044AFD8(self->unk_0x2B4);
        }
        if (self->unk_0x2AC != NULL) {
            fn_804490B8(self->unk_0x2AC);
        }
        if (self->unk_0x2A4 != NULL) {
            fn_804479A0(self->unk_0x2A4);
        }
        if (self->unk_0x2A0 != NULL) {
            fn_80446DB0(self->unk_0x2A0);
        }
    } else {
        fn_804263A8(self->unk_0x294);
    }
    if (self->unk_0x298 != NULL) {
        fn_80443688(lbl_8053AEF0);
    }
}

void fn_804408F0(const Vec3f* pos) {
    Vec3f copy;

    Vec3f_copy(&copy, pos);
    fn_8043E7CC(lbl_8053AED0, &copy);
}

void fn_80440928(f32 x, f32 y) {
    fn_8043DF8C(lbl_8053AED0, x, y);
}
