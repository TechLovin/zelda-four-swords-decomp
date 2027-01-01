// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on

typedef enum UnkMode {
    UNK_MODE_7 = 7,
    UNK_MODE_8 = 8,
    UNK_MODE_9 = 9,
    UNK_MODE_A = 0xA,
    UNK_MODE_B = 0xB,
    UNK_MODE_C = 0xC,
    UNK_MODE_16 = 0x16
} UnkMode;

typedef struct UnkStruct_8053AAF8 {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ UnkMode unk_0x4C;
    /* 0x50 */ u8 unk_0x50[0x2F];
    /* 0x7F */ u8 unk_0x7F;
} UnkStruct_8053AAF8;

typedef struct UnkRect_8013C394 {
    /* 0x00 */ u32 x0;
    /* 0x04 */ u32 y0;
    /* 0x08 */ u32 x1;
    /* 0x0C */ u32 y1;
} UnkRect_8013C394;

#pragma cplusplus on
/* JGeometry::TVec2<f32> */
struct TVec2 {
    void set(f32 newX, f32 newY) {
        x = newX;
        y = newY;
    }

    /* 0x00 */ f32 x;
    /* 0x04 */ f32 y;
};

/* JGeometry::TBox2<f32> */
struct TBox2 {
    TBox2(f32 x0, f32 y0, f32 x1, f32 y1) {
        i.set(x0, y0);
        f.set(x1, y1);
    }

    /* 0x00 */ TVec2 i;
    /* 0x08 */ TVec2 f;
};

/* names from JSystem, inferred */
class J2DGrafContext {
public:
    /* 0x08 */ virtual ~J2DGrafContext();
    /* 0x0C */ virtual void place(const TBox2& bounds);
};

typedef struct UnkStruct_8013BBE0 {
    /* 0x00 */ u8 unk_0x00[0x14];
    /* 0x14 */ J2DGrafContext* unk_0x14;
    /* 0x18 */ u8 unk_0x18[0x8];
    /* 0x20 */ void* unk_0x20;
    /* 0x24 */ void* unk_0x24;
    /* 0x28 */ void* unk_0x28;
    /* 0x2C */ void* unk_0x2C;
    /* 0x30 */ void* unk_0x30;
    /* 0x34 */ u8 unk_0x34[0x4];
    /* 0x38 */ u8 unk_0x38;
    /* 0x39 */ bool unk_0x39;
} UnkStruct_8013BBE0;

extern "C" {
extern UnkStruct_8053AAF8* lbl_8053AAF8;

void fn_80094424(J2DGrafContext* self, const TBox2* bounds); /* J2DGrafContext::scissor */
UnkRect_8013C394* fn_8013C394(void);
void fn_8013DC44(void* self);
void fn_80159330(void* self);
void fn_8016005C(void* self);
u8 fn_80239D38(void);
void fn_802FF568(void* self);
void fn_8030E154(void* self);
}

static inline u8 checkModeC(UnkStruct_8053AAF8* self) {
    return self->unk_0x4C == UNK_MODE_C;
}

static inline u8 isModeC(UnkStruct_8053AAF8* self) {
    u8 modeC = checkModeC(self);
    return modeC != FALSE;
}

static inline bool isRemapMode7F(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B)
               ? true
               : false;
}

static inline bool isRemapMode(UnkStruct_8053AAF8* self) {
    return (self->unk_0x4C == UNK_MODE_7 || self->unk_0x4C == UNK_MODE_8 || self->unk_0x4C == UNK_MODE_9 ||
            self->unk_0x4C == UNK_MODE_16 || self->unk_0x4C == UNK_MODE_A || self->unk_0x4C == UNK_MODE_B ||
            self->unk_0x4C == UNK_MODE_C)
               ? true
               : false;
}

static inline bool isRemapped(void) {
    if (lbl_8053AAF8->unk_0x7F) {
        return isRemapMode7F(lbl_8053AAF8);
    }
    return isRemapMode(lbl_8053AAF8);
}

static inline u8 isModeBOrPlayersReady(void) {
    u8 ready = TRUE;

    if (lbl_8053AAF8->unk_0x4C != UNK_MODE_B && !fn_80239D38()) {
        ready = FALSE;
    }
    return ready;
}

static inline bool isFullAndReady(UnkStruct_8013BBE0* self) {
    bool enabled = false;

    if (self->unk_0x38 >= 0xFF && isModeBOrPlayersReady()) {
        enabled = true;
    }
    return enabled;
}

extern "C" void fn_8013BBE0(UnkStruct_8013BBE0* self) {
    if (lbl_8053AAF8->unk_0x4C != UNK_MODE_9) {
        fn_8030E154(self->unk_0x24);
        fn_802FF568(self->unk_0x20);
        fn_8013DC44(self->unk_0x28);
        fn_80159330(self->unk_0x2C);
        fn_8016005C(self->unk_0x30);

        UnkRect_8013C394* rect = fn_8013C394();
        TBox2 bounds(rect->x0, rect->y0, rect->x1, rect->y1);
        self->unk_0x14->place(bounds);
        fn_80094424(self->unk_0x14, &bounds);

        if (!lbl_8053AAF8->unk_0x7F || isModeC(lbl_8053AAF8)) {
            self->unk_0x39 = false;
        } else if (!isRemapped()) {
            self->unk_0x39 = true;
        } else {
            bool enabled = false;

            if (self->unk_0x38 >= 0xFF && isModeBOrPlayersReady()) {
                enabled = true;
            }
            self->unk_0x39 = enabled;
        }
    }
}
#pragma cplusplus reset
