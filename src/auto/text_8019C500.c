// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma use_lmw_stmw on

typedef struct Vec3f {
    /* 0x0 */ f32 x;
    /* 0x4 */ f32 y;
    /* 0x8 */ f32 z;
} Vec3f;

typedef struct UnkStruct_8019C500 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 unk_0x004;
    /* 0x008 */ u8 unk_0x008[0x8];
    /* 0x010 */ f32 unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x7C];
    /* 0x090 */ s32 unk_0x090;
    /* 0x094 */ u8 unk_0x094[0x210];
    /* 0x2A4 */ Vec3f unk_0x2A4[4];
    /* 0x2D4 */ u8 unk_0x2D4[0x30];
    /* 0x304 */ void* unk_0x304[13];
} UnkStruct_8019C500;

extern u8 lbl_804A2944[]; /* vtable */
extern void* lbl_8053AAF8;
extern u8 lbl_8053AB98;
extern u8 lbl_8053ABA8;
extern const f32 lbl_8053E3EC; /* 32.0f */

void dtor_80084580(void* ptr);
void dtor_801F593C(void* self, s16 shouldDelete);
void fn_8013670C(void* self, s32 arg1);
void fn_801EE434(void* arg0);
void fn_80230498(s32 index, Vec3f* pos, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
s32 fn_8023DE58(s32 index);
u8 fn_8023F264(s32 index);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);

static inline s32 UnkStruct_8019C500_GetUnk4(UnkStruct_8019C500* self) {
    return self->unk_0x004;
}

void fn_8019C500(UnkStruct_8019C500* self, s32 arg1) {
    s32 i;

    for (i = 0; i < 4; i++) {
        if (fn_8023F264(i)) {
            s32 id = self->unk_0x004;

            if (id == fn_8023DE58(i)) {
                Vec3f pos;

                pos.x = self->unk_0x2A4[i].x;
                pos.y = self->unk_0x2A4[i].y;
                pos.z = self->unk_0x2A4[i].z;
                if (arg1 == 0) {
                    pos.y = lbl_8053E3EC + self->unk_0x010;
                }
                fn_80230498(i, &pos, 0x3F, 0xFF, -0x80, -0x80, 1);
            }
        }
    }
}

UnkStruct_8019C500* fn_8019C7EC(UnkStruct_8019C500* self, s16 shouldDelete) {
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A2944;
        for (i = 0; i < 13; i++) {
            fn_801EE434(self->unk_0x304[i]);
        }
        if (self->unk_0x090 == 0) {
            fn_802D7440(fn_802D6A9C(), 1);
            lbl_8053AB98 = 0;
            lbl_8053ABA8 = 0;
        }
        dtor_801F593C(self, 0);
        if (shouldDelete > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8019CD9C(s32 arg0) {
    fn_8013670C(lbl_8053AAF8, arg0);
}
