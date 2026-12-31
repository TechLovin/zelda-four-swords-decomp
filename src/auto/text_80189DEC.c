// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"
typedef struct {
    u8 unk_0x0[0x131DF];
    u8 unk_0x131DF[1];
} UnkStruct_802D6A9C;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

#pragma exceptions on

typedef struct JPAEmitterManager JPAEmitterManager;

typedef struct JPABaseEmitter {
    /* 0x00 */ u8 unk_0x00[0xF4];
    /* 0xF4 */ u32 mStatus;
} JPABaseEmitter;

typedef struct UnkStruct_8053AB10_0x28 {
    /* 0x00 */ u8 unk_0x00[0xC];
    /* 0x0C */ JPAEmitterManager* unk_0x0C;
} UnkStruct_8053AB10_0x28;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x82];
    /* 0x82 */ u8 unk_0x82;
    /* 0x83 */ u8 unk_0x83[0x31];
    /* 0xB4 */ u32 mRandomSeed;
} UnkStruct_8053AAF8;

extern UnkStruct_8053AAF8* lbl_8053AAF8;
extern const f32 lbl_8053DFF4;

static inline u32 UnkStruct_8053AAF8_getRandom(UnkStruct_8053AAF8* self) {
    self->mRandomSeed = self->mRandomSeed * 0x19660D + 0x3C6EF35F;
    return self->mRandomSeed;
}

static inline f32 bitsToFloat(u32 bits) {
    return *(f32*)&bits;
}

/* random number in [0, 1) */
static inline f32 UnkStruct_8053AAF8_getRandomF(UnkStruct_8053AAF8* self) {
    return bitsToFloat((UnkStruct_8053AAF8_getRandom(self) >> 9) | 0x3F800000) - lbl_8053DFF4;
}

typedef struct UnkActor_80189F74 {
    /* 0x000 */ void* vtable;
    /* 0x004 */ s32 mLayer;
    /* 0x008 */ u8 unk_0x8[0x4];
    /* 0x00C */ Vec3f mPos;
    /* 0x018 */ u8 unk_0x18[0x24];
    /* 0x03C */ Vec3f unk_0x3C;
    /* 0x048 */ u8 unk_0x48[0x18];
    /* 0x060 */ f32 unk_0x60;
    /* 0x064 */ f32 unk_0x64;
    /* 0x068 */ f32 unk_0x68;
    /* 0x06C */ f32 unk_0x6C;
    /* 0x070 */ u8 unk_0x70[0x10];
    /* 0x080 */ f32 unk_0x80;
    /* 0x084 */ f32 unk_0x84;
    /* 0x088 */ f32 unk_0x88;
    /* 0x08C */ f32 unk_0x8C;
    /* 0x090 */ u32 unk_0x90;
    /* 0x094 */ u16 unk_0x94;
    /* 0x096 */ u8 unk_0x96[0x72];
    /* 0x108 */ s32 unk_0x108;
    /* 0x10C */ u8 unk_0x10C[0x8];
    /* 0x114 */ s32 unk_0x114;
    /* 0x118 */ s32 unk_0x118;
    /* 0x11C */ u8 unk_0x11C[0x7A];
    /* 0x196 */ u8 unk_0x196;
    /* 0x197 */ u8 unk_0x197[0x99];
    /* 0x230 */ s32 unk_0x230;
    /* 0x234 */ s32 unk_0x234[6];
    /* 0x24C */ s32 unk_0x24C[8];
    /* 0x26C */ s32 unk_0x26C;
    /* 0x270 */ s32 unk_0x270;
    /* 0x274 */ s32 unk_0x274;
    /* 0x278 */ s32 unk_0x278;
    /* 0x27C */ s32 unk_0x27C;
    /* 0x280 */ f32 unk_0x280;
    /* 0x284 */ f32 unk_0x284;
    /* 0x288 */ f32 unk_0x288;
    /* 0x28C */ f32 unk_0x28C;
    /* 0x290 */ f32 unk_0x290;
    /* 0x294 */ f32 unk_0x294[3];
    /* 0x2A0 */ f32 unk_0x2A0[3];
    /* 0x2AC */ f32 unk_0x2AC;
    /* 0x2B0 */ Vec3f unk_0x2B0;
    /* 0x2BC */ Vec3f unk_0x2BC;
    /* 0x2C8 */ Vec3f unk_0x2C8;
    /* 0x2D4 */ Vec3f unk_0x2D4;
    /* 0x2E0 */ Vec3f unk_0x2E0;
    /* 0x2EC */ s16 unk_0x2EC;
    /* 0x2EE */ u8 unk_0x2EE;
    /* 0x2EF */ u8 unk_0x2EF;
    /* 0x2F0 */ u8 unk_0x2F0;
    /* 0x2F4 */ JPABaseEmitter* unk_0x2F4[4];
    /* 0x304 */ JPABaseEmitter* unk_0x304[4];
    /* 0x314 */ JPABaseEmitter* unk_0x314;
} UnkActor_80189F74;

static inline s32 UnkActor_getLayer(UnkActor_80189F74* self) {
    return self->mLayer;
}

UnkStruct_8053AB10_0x28* fn_8013C824(void);
UnkStruct_802D6A9C* fn_801F856C(void);
void fn_801F6884(UnkStruct_802D6A9C* self);

extern u8 lbl_804A1A98[];
extern const f32 lbl_8053E024;
void fn_801EE434(JPABaseEmitter* emitter);
void* fn_802D6A9C(void);
void fn_802D7440(void* self, s32 arg1);
void fn_8022ADCC(void);
void* fn_801F666C(UnkStruct_802D6A9C* self, s32 id);
void* dtor_801F593C(void* self, s16 flag);
void dtor_80084580(void* ptr);
extern s32 lbl_8053AB78;
extern const f32 lbl_8053E050;
u8 fn_8022DCD8(s32 player);
s32 fn_8022EA0C(s32 player);
u8 fn_80230188(s32 player);
u8 fn_80236B50(s32 player);
s32 fn_8023DE58(s32 player);
u8 fn_8023F264(s32 player);
#pragma use_lmw_stmw on
/* picks another player on the actor's layer, starting from a random one */
static inline BOOL UnkActor_selectOtherPlayer(UnkActor_80189F74* self, s32 current) {
    s32 player = lbl_8053E050 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);
    s32 i;

    for (i = 0; i < 4; i++) {
        if (player != current && fn_8023F264(player) && UnkActor_getLayer(self) == fn_8023DE58(player) &&
            player == fn_8022EA0C(player) && !fn_80230188(player) && !fn_80236B50(player) && !fn_8022DCD8(player)) {
            self->unk_0x94 = player;
            if (lbl_8053AB78 == 1) {
                self->unk_0x27C = self->unk_0x94;
            }
            return TRUE;
        }
        player++;
        player &= 3;
    }
    return FALSE;
}

u16 fn_80189DEC(UnkActor_80189F74* self) {
    s32 current = fn_8022EA0C(self->unk_0x94);

    if (current < 0) {
        current = 0;
    }
    if (!fn_8023F264(current) || UnkActor_getLayer(self) != fn_8023DE58(current) || fn_80230188(current) ||
        fn_80236B50(current) || lbl_8053AB78 == 1) {
        s32 i = 0;
        s32 player = lbl_8053E050 * UnkStruct_8053AAF8_getRandomF(lbl_8053AAF8);

        do {
            if (player != current && fn_8023F264(player) && UnkActor_getLayer(self) == fn_8023DE58(player) &&
                player == fn_8022EA0C(player) && !fn_80230188(player) && !fn_80236B50(player) &&
                !fn_8022DCD8(player)) {
                self->unk_0x94 = player;
                if (lbl_8053AB78 == 1) {
                    self->unk_0x27C = self->unk_0x94;
                }
                return self->unk_0x94;
            }
            i++;
            player++;
            player &= 3;
        } while (i < 4);
    }
    self->unk_0x94 = current;
    return self->unk_0x94;
}
UnkActor_80189F74* fn_80189F74(UnkActor_80189F74* self, s16 flag) {
    s32 id;
    s32 i;

    if (self != NULL) {
        self->vtable = lbl_804A1A98;
        for (i = 0; i < 4; i++) {
            fn_801EE434(self->unk_0x2F4[i]);
            fn_801EE434(self->unk_0x304[i]);
        }
        fn_801EE434(self->unk_0x314);
        if (self->unk_0x90 == 0) {
            fn_802D7440(fn_802D6A9C(), 1);
            fn_8022ADCC();
        }
        if (self->unk_0x90 == 10) {
            id = self->unk_0x274;
            if (id >= 0) {
                UnkActor_80189F74* actor = fn_801F666C(fn_801F856C(), id);

                if (actor != NULL) {
                    actor->unk_0x28C = lbl_8053E024;
                    self->unk_0x274 = -1;
                }
            }
        }
        dtor_801F593C(self, 0);
        if (flag > 0) {
            dtor_80084580(self);
        }
    }
    return self;
}

void fn_8018A588(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x108) = arg1;
}

u16 fn_8018A590(void *arg0) {
    return M2C_FIELD(arg0, u16 *, 0x94);
}

void fn_8018A598(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0x11C) = arg1;
}

void fn_8018A5A0(void *arg0, s32 arg1) {
    M2C_FIELD(arg0, s32 *, 0x98) = arg1;
}

void fn_8018A5A8(void *arg0, s16 arg1) {
    M2C_FIELD(arg0, s16 *, 0x94) = arg1;
}

u8 fn_8018A5B0(void *arg0) {
    return M2C_FIELD(arg0, u8 *, 0x11C);
}

void fn_8018A5B8(Vec3f* vec, f32 x, f32 y, f32 z) {
    vec->x = x;
    vec->y = y;
    vec->z = z;
}

void fn_8018A5C8(void *arg0, s8 arg1) {
    M2C_FIELD(arg0, s8 *, 0xBB) = arg1;
}

void fn_8018A5D0(JPABaseEmitter* self) {
    self->mStatus &= ~4;
}

void fn_8018A5E0(JPABaseEmitter* self) {
    self->mStatus |= 4;
}

JPAEmitterManager* fn_8018A5F0(void) {
    return fn_8013C824()->unk_0x0C;
}

BOOL fn_8018A614(s32 arg0) {
    return (lbl_8053AAF8->unk_0x82 & (u8)(1 << arg0)) != 0;
}

void fn_8018A63C(void) {
    fn_801F6884(fn_801F856C());
}

UnkStruct_802D6A9C* fn_801F856C(void);
void fn_801F68E0(UnkStruct_802D6A9C* self);
void fn_8018A660(void) {
    fn_801F68E0(fn_801F856C());
}

