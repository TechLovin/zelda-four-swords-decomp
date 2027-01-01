// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

/* JMessage's class and member names follow text_80067A8C.c (inferred from JSystem) */
struct TResource;
class TReference;

/* texts to return to */
struct TStack_ {
    /* 0x00 */ u32 mSize;
    /* 0x04 */ const char* mTexts[4];
}; // size 0x14

class TProcessor {
public:
    /* 0x08 */ virtual void unkVirtual_0x08();
    /* 0x0C */ virtual void unkVirtual_0x0C();
    /* 0x10 */ virtual void unkVirtual_0x10(const void* entry, const char* text);
    /* 0x14 */ virtual void unkVirtual_0x14();
    /* 0x18 */ virtual void do_character(int character);
    /* 0x1C */ virtual bool do_tag(u32 tag, const void* data, u32 size);
    /* 0x20 */ virtual bool do_systemTagCode(u16 code, const void* data, u32 size);
    /* 0x24 */ virtual void do_select_begin(u32 num);
    /* 0x28 */ virtual void unkVirtual_0x28();
    /* 0x2C */ virtual void unkVirtual_0x2C();
    /* 0x30 */ virtual void do_reset(const char* text);
    /* 0x34 */ virtual void unkVirtual_0x34();
    /* 0x38 */ virtual void unkVirtual_0x38(const void* entry, const char* text);

    TResource* getResourceCache() const { return mResourceCache; }
    void clearStack() { mStack.mSize = 0; }

    /* 0x04 */ const TReference* mReference;
    /* 0x08 */ TResource* mResourceCache;
    /* 0x0C */ const char* mCurrent;
    /* 0x10 */ TStack_ mStack;
    /* 0x24 */ bool (*mOnEnd)(TProcessor* self);
    /* 0x28 */ const char* (*mSelectNext)(TProcessor* self);
    /* 0x2C */ const char* mSelectBase;
    /* 0x30 */ const void* mSelectOffset;
    /* 0x34 */ u32 mSelectRest;
}; // size 0x38

struct UnkStruct_8053AD78 {
    s32 getMinutes() const { return unk_0x44 / 3600; }

    /* at least 1 */
    s32 getSeconds() const {
        s32 seconds = unk_0x44 / 60 % 60;
        if (seconds == 0) {
            seconds = 1;
        }
        return seconds;
    }

    /* 0x00 */ u8 unk_0x00[0x44];
    /* 0x44 */ s32 unk_0x44; /* time in frames */
};

extern "C" {
extern UnkStruct_8053AD78* lbl_8053AD78;

bool fn_80077E68(TProcessor* self);                         /* end of string: pops mStack */
const char* fn_8007891C(TProcessor* self, const char* end); /* TRenderingProcessor: process */
}

/* starts a message: its resource, its entry and its text */
static inline void TProcessor_setBegin(TProcessor* self, TResource* resource, const void* entry, const char* text) {
    self->mResourceCache = resource;
    self->mCurrent = text;
    self->clearStack();
    self->mOnEnd = fn_80077E68;
    self->do_reset(text);
    self->unkVirtual_0x38(entry, text);
    self->unkVirtual_0x10(entry, text);
}

struct UnkPane {
    /* 0x0 */ u8 unk_0x0[0x8];
    /* 0x8 */ u8 unk_0x8;
};

struct UnkActor_8039FB28 {
    void resetFlags() {
        unk_0x3AD = 0;
        unk_0x3AC = 0;
        unk_0x3AB = 0;
    }

    void showPanes() {
        unk_0x68->unk_0x8 = 255;
        unk_0x6C->unk_0x8 = 255;
        unk_0x70->unk_0x8 = 255;
        unk_0x74->unk_0x8 = 255;
        unk_0x78->unk_0x8 = 255;
        unk_0x7C->unk_0x8 = 255;
        unk_0x80->unk_0x8 = 255;
        unk_0x84->unk_0x8 = 255;
        unk_0x88->unk_0x8 = 255;
        unk_0x8C->unk_0x8 = 255;
        unk_0x90->unk_0x8 = 255;
        unk_0x94->unk_0x8 = 255;
    }

    /* 0x000 */ u8 unk_0x000[0x68];
    /* 0x068 */ UnkPane* unk_0x68;
    /* 0x06C */ UnkPane* unk_0x6C;
    /* 0x070 */ UnkPane* unk_0x70;
    /* 0x074 */ UnkPane* unk_0x74;
    /* 0x078 */ UnkPane* unk_0x78;
    /* 0x07C */ UnkPane* unk_0x7C;
    /* 0x080 */ UnkPane* unk_0x80;
    /* 0x084 */ UnkPane* unk_0x84;
    /* 0x088 */ UnkPane* unk_0x88;
    /* 0x08C */ UnkPane* unk_0x8C;
    /* 0x090 */ UnkPane* unk_0x90;
    /* 0x094 */ UnkPane* unk_0x94;
    /* 0x098 */ u8 unk_0x098[0x154 - 0x98];
    /* 0x154 */ s32 unk_0x154;
    /* 0x158 */ u8 unk_0x158[0x15C - 0x158];
    /* 0x15C */ s32 mPage;
    /* 0x160 */ u8 unk_0x160[0x164 - 0x160];
    /* 0x164 */ s32 mLineNum;
    /* 0x168 */ u8 unk_0x168[0x170 - 0x168];
    /* 0x170 */ s32 unk_0x170;
    /* 0x174 */ u8 unk_0x174[0x178 - 0x174];
    /* 0x178 */ s32 unk_0x178;
    /* 0x17C */ s32 unk_0x17C;
    /* 0x180 */ u8 unk_0x180[0x190 - 0x180];
    /* 0x190 */ s16 unk_0x190;
    /* 0x192 */ s16 unk_0x192;
    /* 0x194 */ u8 unk_0x194[0x19E - 0x194];
    /* 0x19E */ u8 unk_0x19E;
    /* 0x19F */ u8 unk_0x19F[0x1AA - 0x19F];
    /* 0x1AA */ u8 unk_0x1AA;
    /* 0x1AB */ u8 unk_0x1AB[0x3AB - 0x1AB];
    /* 0x3AB */ u8 unk_0x3AB;
    /* 0x3AC */ u8 unk_0x3AC;
    /* 0x3AD */ u8 unk_0x3AD;
    /* 0x3AE */ u8 unk_0x3AE[0x3B2 - 0x3AE];
    /* 0x3B2 */ u8 unk_0x3B2;
    /* 0x3B3 */ u8 unk_0x3B3;
    /* 0x3B4 */ u8 unk_0x3B4;
};

/* goes through the text first and finds its lines and pages (role inferred) */
class UnkMeasureProcessor : public TProcessor {
public:
    void set_0x1EA(s16 arg0, s16 arg1) {
        unk_0x1EA = arg0;
        unk_0x1EC = arg1;
    }

    void set_0x1E0(s32 arg0, s32 arg1) {
        unk_0x1E0 = arg0;
        unk_0x1E4 = arg1;
    }

    void setParams(s16 arg0, s16 arg1, s32 arg2, s32 arg3) {
        set_0x1EA(arg0, arg1);
        set_0x1E0(arg2, arg3);
    }

    void setTime(s32 minutes, s32 seconds) {
        mMinutes = minutes;
        mSeconds = seconds;
    }

    /* 0x038 */ s32 unk_0x38;
    /* 0x03C */ u8 unk_0x3C[0x1D8 - 0x3C];
    /* 0x1D8 */ s32 mMinutes;
    /* 0x1DC */ s32 mSeconds;
    /* 0x1E0 */ s32 unk_0x1E0;
    /* 0x1E4 */ s32 unk_0x1E4;
    /* 0x1E8 */ u8 unk_0x1E8[0x1EA - 0x1E8];
    /* 0x1EA */ s16 unk_0x1EA;
    /* 0x1EC */ s16 unk_0x1EC;
    /* 0x1EE */ u8 unk_0x1EE[0x202 - 0x1EE];
    /* 0x202 */ s8 mPageLines[0x257 - 0x202]; /* first line of each page; size unknown */
    /* 0x257 */ s8 unk_0x257[0x284 - 0x257];  /* per page; size unknown */
};

class UnkStruct_8039FB28 : public TProcessor {
public:
    void pushCode(s32 code) { unk_0x2C0[unk_0x2D0++] = code; }

    /* 0x038 */ UnkMeasureProcessor mMeasure;
    /* 0x2BC */ s32 unk_0x2BC;
    /* 0x2C0 */ s8* unk_0x2C0;
    /* 0x2C4 */ s8* unk_0x2C4;
    /* 0x2C8 */ u8 unk_0x2C8[0x2CC - 0x2C8];
    /* 0x2CC */ s32 unk_0x2CC;
    /* 0x2D0 */ s32 unk_0x2D0;
    /* 0x2D4 */ u8 unk_0x2D4;
    /* 0x2D5 */ u8 unk_0x2D5;
    /* 0x2D6 */ bool unk_0x2D6;
    /* 0x2D7 */ u8 unk_0x2D7;
    /* 0x2D8 */ UnkActor_8039FB28* unk_0x2D8;
};
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_8039FB6C(UnkStruct_8039FB28* self, const void* entry, const char* text) {
    self->unk_0x2D8->resetFlags();
    self->unk_0x2C0[0] = 0;
    self->unk_0x2C4[0] = 0;
    self->unk_0x2CC = 0;
    self->unk_0x2D0 = 0;
    self->unk_0x2D4 = 0;
    self->unk_0x2D5 = 0;
    self->unk_0x2D8->unk_0x3B2 = 0;
    self->unk_0x2D8->unk_0x3B3 = 0;
    self->unk_0x2D8->unk_0x3B4 = 0;
    self->unk_0x2D8->unk_0x154 = -1;
    self->unk_0x2D6 = true;

    self->mMeasure.unk_0x38 = self->unk_0x2BC;
    s32 unk_0x17C = self->unk_0x2D8->unk_0x17C;
    s32 unk_0x178 = self->unk_0x2D8->unk_0x178;
    s16 unk_0x192 = self->unk_0x2D8->unk_0x192;
    s16 unk_0x190 = self->unk_0x2D8->unk_0x190;
    self->mMeasure.setParams(unk_0x190, unk_0x192, unk_0x178, unk_0x17C);
    self->mMeasure.setTime(lbl_8053AD78->getMinutes(), lbl_8053AD78->getSeconds());
    TProcessor_setBegin(&self->mMeasure, self->getResourceCache(), entry, text);
    fn_8007891C(&self->mMeasure, 0);

    self->unk_0x2D8->mLineNum = self->mMeasure.mPageLines[self->unk_0x2D8->mPage + 1] -
                                self->mMeasure.mPageLines[self->unk_0x2D8->mPage];
    self->unk_0x2D8->unk_0x170 = 0;
    if (self->mMeasure.unk_0x257[self->unk_0x2D8->mPage] != 0) {
        self->unk_0x2D8->unk_0x19E = 0;
    }

    if (self->unk_0x2D8->unk_0x1AA == 0) {
        self->unk_0x2D8->showPanes();
    } else {
        self->pushCode(-1);
        self->pushCode(-1);
        if (self->unk_0x2D8->mLineNum < 3) {
            self->pushCode(-1);
            self->pushCode(self->unk_0x2D8->mLineNum + 0xC0);
        }
    }
}
#pragma cplusplus reset
