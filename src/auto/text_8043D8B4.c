// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f; // size 0xC

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x7E];
    /* 0x7E */ u8 unk_0x7E;
    /* 0x7F */ u8 unk_0x7F;
    /* 0x80 */ u8 unk_0x80[0x82 - 0x80];
    /* 0x82 */ u8 unk_0x82; /* one bit per player */
    /* 0x83 */ u8 unk_0x83[0x85 - 0x83];
    /* 0x85 */ u8 unk_0x85;
} UnkStruct_8053AAF8;

typedef struct UnkStruct_80529DEC {
    /* 0x000 */ u8 unk_0x000[0xC8];
    /* 0x0C8 */ s32 unk_0x0C8[4];
    /* 0x0D8 */ u8 unk_0x0D8[0xF8 - 0xD8];
    /* 0x0F8 */ s32 unk_0x0F8[4];
} UnkStruct_80529DEC;

/* Same object as in text_8043DB58.c */
typedef struct UnkClass_8053AED0 {
    /* 0x000 */ u8 unk_0x000[0xDC];
    /* 0x0DC */ u8 unk_0xDC; /* flags: one bit per screen position in use */
    /* 0x0DD */ u8 unk_0x0DD[0x255 - 0xDD];
    /* 0x255 */ u8 unk_0x255;
    /* 0x256 */ u8 unk_0x256;
    /* 0x257 */ u8 unk_0x257;
    /* 0x258 */ u8 unk_0x258[0x290 - 0x258];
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
    /* 0x2B8 */ void* unk_0x2B8;
    /* 0x2BC */ void* unk_0x2BC;
} UnkClass_8053AED0;

extern UnkStruct_80529DEC lbl_80529DEC;
extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern UnkClass_8053AED0* lbl_8053AED0; /* global instance */
extern void* lbl_8053AEF0;

s32 fn_8022EA0C(s32 player);
s32 fn_802373EC(s32 player);
s32 fn_80237810(s32 player);
s32 fn_8023DE58(s32 player);    /* the player's layer */
Vec3f* fn_8023E724(s32 player); /* the player's position */
u8 fn_8023F264(s32 player);
u8 fn_8037E4BC(void);
void fn_8041EDB0(void* self);
void fn_804257E4(void* self);
void fn_804408F0(const Vec3f* pos);
void fn_80443638(void* self);
void fn_804455E0(void* self);
void fn_804465B8(void* self);
void fn_80447618(void* self);
void fn_80447FAC(void* self);
void fn_80448940(void* self);
void fn_8044998C(void* self);
void fn_8044A828(void* self);
void fn_8044C038(void* self);
void fn_8045560C(void* self);

static inline void Vec3f_copy(Vec3f* dst, const Vec3f* src) {
    __vec2x32float__ xy = *(const __vec2x32float__*)&src->x;
    f32 z = src->z;

    *(__vec2x32float__*)&dst->x = xy;
    dst->z = z;
}
