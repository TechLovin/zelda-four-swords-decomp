/* Functions from 0x8022ADB0 to 0x8022AF78, found by decomp-toolkit. */
#include "common.h"

typedef struct UnkPlayer UnkPlayer;

typedef struct UnkPlayerManager {
    /* 0x00 */ s32 unk_0x0;
    /* 0x04 */ UnkPlayer* unk_0x4[4];
    /* 0x14 */ u8 unk_0x14[0x58];
    /* 0x6C */ u8 unk_0x6C;
    /* 0x6D */ u8 unk_0x6D;
    /* 0x6E */ u8 unk_0x6E;
    /* 0x6F */ u8 unk_0x6F;
    /* 0x70 */ u8 unk_0x70;
    /* 0x71 */ u8 unk_0x71;
    /* 0x72 */ u8 unk_0x72;
    /* 0x73 */ u8 unk_0x73;
} UnkPlayerManager;

extern UnkPlayerManager* lbl_8053AC90;

static inline u8 getUnk6C(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6C;
}

static inline u8 getUnk6D(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6D;
}

static inline u8 getUnk6E(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6E;
}

static inline u8 getUnk6F(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x6F;
}

static inline u8 getUnk70(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x70;
}

static inline u8 getUnk71(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x71;
}

static inline u8 getUnk72(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x72;
}

u8 fn_8022ADB0(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x73;
}

void fn_8022ADCC(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x73 = 0;
    }
}

void fn_8022ADE4(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x73 = 1;
    }
}

BOOL fn_8022ADFC(void) {
    if (lbl_8053AC90 == NULL) {
        return FALSE;
    }
    if (getUnk6C()) {
        return TRUE;
    }
    if (getUnk6D()) {
        return TRUE;
    }
    if (getUnk6E()) {
        return TRUE;
    }
    if (getUnk6F()) {
        return TRUE;
    }
    if (getUnk70()) {
        return TRUE;
    }
    if (getUnk71()) {
        return TRUE;
    }
    if (getUnk72()) {
        return TRUE;
    }
    return FALSE;
}

u8 fn_8022AF10(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x72;
}

void fn_8022AF2C(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x72 = 0;
    }
}

void fn_8022AF44(void) {
    if (lbl_8053AC90 != NULL) {
        lbl_8053AC90->unk_0x72 = 1;
    }
}

u8 fn_8022AF5C(void) {
    if (lbl_8053AC90 == NULL) {
        return 0;
    }
    return lbl_8053AC90->unk_0x71;
}

