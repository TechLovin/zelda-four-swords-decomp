// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).
#include "common.h"

#pragma exceptions on
#pragma cplusplus on

class J2DGrafContext;

/* Class, slot and member names follow JSystem (inferred) */
class J2DPane {
public:
    /* 0x08 */ virtual ~J2DPane();
    /* 0x0C */ virtual void unk_0x0C();
    /* 0x10 */ virtual void move(f32 x, f32 y);
    /* 0x14 */ virtual void add(f32 x, f32 y);
    /* 0x18 */ virtual void resize(f32 width, f32 height);
    /* 0x1C */ virtual void unk_0x1C();
    /* 0x20 */ virtual void unk_0x20();
    /* 0x24 */ virtual void setAlpha(u8 alpha);
    /* 0x28 */ virtual void unk_0x28();
    /* 0x2C */ virtual void unk_0x2C();
    /* 0x30 */ virtual void unk_0x30();
    /* 0x34 */ virtual void unk_0x34();
    /* 0x38 */ virtual void unk_0x38();
    /* 0x3C */ virtual J2DPane* search(u64 tag);

    /* 0x004 */ u8 unk_0x004[0x118 - 0x4];
};

class J2DTextBox : public J2DPane {
public:
    f32 getLineSpacing() const { return mLineSpacing; }

    /* 0x118 */ f32 mLineSpacing;
};

struct UnkStruct_8053AB10 {
    /* 0x00 */ u8 unk_0x00[0x10];
    /* 0x10 */ J2DGrafContext* unk_0x10;
};

struct UnkStruct_8050DB0C {
    /* 0x00 */ u8 unk_0x00[0x3C];
    /* 0x3C */ f32 unk_0x3C; /* y offset of the text */
    /* 0x40 */ u8 unk_0x40[0x4C - 0x40];
    /* 0x4C */ s16 unk_0x4C; /* frames between two characters */
};

/* same object as in text_803A28A8.c */
struct UnkActorState {
    /* 0x00 */ u8 unk_0x00[0x4C];
    /* 0x4C */ s32 unk_0x4C; /* frames until the next character */
};

/* same object as UnkActor in text_803A28A8.c */
struct UnkStruct_80394690 {
    /* 0x000 */ u8 unk_0x000[0x8];
    /* 0x008 */ void* mControl;
    /* 0x00C */ u8 unk_0x00C[0x10 - 0xC];
    /* 0x010 */ UnkActorState* unk_0x010;
    /* 0x014 */ u8 unk_0x014[0x2C - 0x14];
    /* 0x02C */ J2DPane* mScreen;
    /* 0x030 */ u8 unk_0x030[0x9C - 0x30];
    /* 0x09C */ f32 unk_0x09C;
    /* 0x0A0 */ u8 unk_0x0A0[0xD8 - 0xA0];
    /* 0x0D8 */ f32 unk_0x0D8;
    /* 0x0DC */ u8 unk_0x0DC[0xE0 - 0xDC];
    /* 0x0E0 */ f32 unk_0x0E0; /* offset of the shadow */
    /* 0x0E4 */ f32 unk_0x0E4;
    /* 0x0E8 */ u8 unk_0x0E8[0x154 - 0xE8];
    /* 0x154 */ u32 unk_0x154; /* text color */
    /* 0x158 */ u32 unk_0x158; /* shadow color */
    /* 0x15C */ u8 unk_0x15C[0x164 - 0x15C];
    /* 0x164 */ s32 mLineNum;
    /* 0x168 */ u8 unk_0x168[0x170 - 0x168];
    /* 0x170 */ s32 unk_0x170; /* length of the text shown so far */
    /* 0x174 */ u8 unk_0x174[0x1AA - 0x174];
    /* 0x1AA */ u8 unk_0x1AA;
    /* 0x1AB */ char unk_0x1AB[0x100];         /* text */
    /* 0x2AB */ char unk_0x2AB[0x100];         /* text of the shadow */
    /* 0x3AB */ char unk_0x3AB[0x3B0 - 0x3AB]; /* character fading in */
    /* 0x3B0 */ u8 unk_0x3B0;
};

extern "C" {
extern UnkStruct_8053AB10* lbl_8053AB10;
extern UnkStruct_8050DB0C lbl_8050DB0C;
extern const char lbl_80475DC8[]; /* "\x1BCC[%08x]\x1BGM[0]" */
extern const f32 lbl_805431DC;    /* 0.0f */
extern const f32 lbl_805431E0;    /* 60.0f */
extern const f32 lbl_805431E4;    /* 0.5f */
extern const f32 lbl_805431E8;    /* 3.0f */
extern const f32 lbl_805431EC;    /* 255.0f */

u32 strlen(const char* str);
int fn_8006B414(char* str, u32 size, const char* format, ...); /* snprintf */
char* fn_8006D950(char* dst, const char* src);                 /* strcat */
char* fn_8006D9C0(char* dst, const char* src);                 /* strcpy */
void fn_80078C94(void* self);
char* fn_8009F0D0(J2DPane* self); /* J2DTextBox::getStringPtr */
void fn_8009D340(J2DPane* self, f32 x, f32 y, const J2DGrafContext* grafContext);
void fn_8013B490(UnkStruct_8053AB10* self);
}

static inline u32 setColorAlpha(u32 color, u8 alpha) {
    return (color & 0xFFFFFF00) | alpha;
}

/* adds the next character to the text and its shadow, fading in until it's due */
static inline void addFadingCharacter(UnkStruct_80394690* self, char* text, char* shadowText, s32 timer,
                                      s16 interval) {
    char colorTag[30];

    text[self->unk_0x170] = '\0';
    shadowText[self->unk_0x170] = '\0';

    if (timer > interval) {
        timer = 0;
    }
    u8 alpha = lbl_805431EC * (interval - timer) / interval;

    fn_8006B414(colorTag, sizeof(colorTag), lbl_80475DC8, setColorAlpha(self->unk_0x154, alpha));
    fn_8006D950(text, colorTag);
    fn_8006D950(text, self->unk_0x3AB);
    fn_8006B414(colorTag, sizeof(colorTag), lbl_80475DC8, setColorAlpha(self->unk_0x158, alpha));
    fn_8006D950(shadowText, colorTag);
    fn_8006D950(shadowText, self->unk_0x3AB);
}
#pragma cplusplus reset

#pragma cplusplus on
extern "C" void fn_80394690(UnkStruct_80394690* self) {
    if (self->unk_0x3B0) {
        fn_80078C94(self->mControl);
        self->unk_0x3B0 = 0;
    }

    f32 offsetY = lbl_805431E4 * ((lbl_805431E8 - self->mLineNum) *
                                  ((J2DTextBox*)self->mScreen->search('Tm01'))->getLineSpacing()) +
                  lbl_805431E0;

    if (self->unk_0x1AA == 0) {
        char text[0x100];
        char shadowText[0x100];

        fn_8006D9C0(text, self->unk_0x1AB);
        fn_8006D9C0(shadowText, self->unk_0x2AB);
        if (strlen(self->unk_0x3AB) != 0) {
            char colorTag[30];
            s32 wait = self->unk_0x010->unk_0x4C;
            s16 interval = lbl_8050DB0C.unk_0x4C;
            s32 timer;

            text[self->unk_0x170] = '\0';
            shadowText[self->unk_0x170] = '\0';

            if (wait > interval) {
                timer = 0;
            } else {
                timer = wait;
            }
            s32 fade = lbl_805431EC * (interval - timer) / interval;
            u8 alpha = fade;

            fn_8006B414(colorTag, sizeof(colorTag), lbl_80475DC8, (self->unk_0x154 & 0xFFFFFF00) | alpha);
            fn_8006D950(text, colorTag);
            fn_8006D950(text, self->unk_0x3AB);
            fn_8006B414(colorTag, sizeof(colorTag), lbl_80475DC8, (self->unk_0x158 & 0xFFFFFF00) | alpha);
            fn_8006D950(shadowText, colorTag);
            fn_8006D950(shadowText, self->unk_0x3AB);
        }

        fn_8006D9C0(fn_8009F0D0(self->mScreen->search('Tm01')), text);
        fn_8006D9C0(fn_8009F0D0(self->mScreen->search('Tm02')), shadowText);
        self->mScreen->search('Tm01')->move(self->unk_0x0D8, lbl_8050DB0C.unk_0x3C + (self->unk_0x09C + offsetY));
        self->mScreen->search('Tm02')->move(self->unk_0x0D8 + self->unk_0x0E0,
                                            self->unk_0x0E4 + (lbl_8050DB0C.unk_0x3C + (self->unk_0x09C + offsetY)));
        fn_8013B490(lbl_8053AB10);
        fn_8009D340(self->mScreen, lbl_805431DC, lbl_805431DC, lbl_8053AB10->unk_0x10);
    }
}
#pragma cplusplus reset
