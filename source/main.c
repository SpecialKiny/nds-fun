#include <nds.h>
#include <stdio.h>

static PrintConsole topScreen;
static PrintConsole bottomScreen;

typedef struct {
    const char *name, *rank, *type, *description;
    int hp, atk, def, spd;
} Monster;

static const Monster archive[] = {
    {"LUMISLIME", "F", "LIGHT", "A tiny slime that glows softly in the dark.", 18, 8, 10, 14},
    {"IRONBEAK", "E", "MACHINE", "A little metal bird with a surprisingly strong beak.", 32, 19, 24, 9},
    {"MOSSMAW", "D", "NATURE", "A patient beast covered in thick moss.", 46, 22, 30, 12},
    {"WISPKNIGHT", "C", "SPIRIT", "A wandering spirit carrying an ancient blade.", 39, 31, 18, 27},
    {"RUIN GOLEM", "B", "STONE", "A guardian awakened beneath a forgotten fortress.", 78, 42, 55, 8},
    {"NIGHT WYRM", "A", "DRAGON", "A swift dragon that hunts beneath moonless skies.", 91, 64, 43, 38},
    {"VOID EMPEROR", "S", "DARK", "A mysterious ruler surrounded by silent stars.", 120, 78, 68, 51},
    {"STAR TITAN", "X", "COSMIC", "An enormous being said to sleep between worlds.", 150, 88, 92, 24}
};
#define MONSTER_COUNT (sizeof(archive) / sizeof(archive[0]))
static int selected = 0;

static void drawScreens(void) {
    const Monster *m = &archive[selected];
    consoleSelect(&topScreen);
    consoleClear();
    iprintf("\x1b[1;5HMONSTER ARCHIVE");
    iprintf("\x1b[3;3H%s", m->name);
    iprintf("\x1b[5;3HRANK: %s", m->rank);
    iprintf("\x1b[6;3HTYPE: %s", m->type);
    iprintf("\x1b[8;3HHP  %3d", m->hp);
    iprintf("\x1b[9;3HATK %3d", m->atk);
    iprintf("\x1b[10;3HDEF %3d", m->def);
    iprintf("\x1b[11;3HSPD %3d", m->spd);
    iprintf("\x1b[14;2H%s", m->description);

    consoleSelect(&bottomScreen);
    consoleClear();
    iprintf("\x1b[1;4HFIELD INDEX");
    iprintf("\x1b[3;2H%02d / %02d", selected + 1, (int)MONSTER_COUNT);
    for (int i = 0; i < (int)MONSTER_COUNT; i++)
        iprintf("\x1b[%d;3H%s %s", 5 + i, i == selected ? ">" : " ", archive[i].name);
    iprintf("\x1b[15;2HUP/DOWN: browse");
    iprintf("\x1b[16;2HSTART: help");
}

static void showHelp(void) {
    consoleSelect(&bottomScreen);
    consoleClear();
    iprintf("\x1b[2;4HMONSTER ARCHIVE");
    iprintf("\x1b[5;2HA tiny bestiary for");
    iprintf("\x1b[6;2HNintendo DS.");
    iprintf("\x1b[9;2HUP / DOWN  Browse");
    iprintf("\x1b[11;2HA / B       Next / Back");
    iprintf("\x1b[13;2HSTART       Return");
    iprintf("\x1b[17;2HPress START to return.");
}

int main(void) {
    videoSetMode(MODE_0_2D);
    videoSetModeSub(MODE_0_2D);
    vramSetBankA(VRAM_A_MAIN_BG);
    vramSetBankC(VRAM_C_SUB_BG);
    consoleInit(&topScreen, 0, BgType_Text4bpp, BgSize_T_256x256, 31, 0, true, true);
    consoleInit(&bottomScreen, 1, BgType_Text4bpp, BgSize_T_256x256, 30, 0, false, true);

    bool help = false;
    drawScreens();
    while (1) {
        scanKeys();
        u32 keys = keysDown();
        if (keys & KEY_START) {
            help = !help;
            if (help) showHelp(); else drawScreens();
        }
        if (!help) {
            if ((keys & KEY_DOWN) || (keys & KEY_A)) {
                selected = (selected + 1) % (int)MONSTER_COUNT;
                drawScreens();
            }
            if ((keys & KEY_UP) || (keys & KEY_B)) {
                selected = (selected + (int)MONSTER_COUNT - 1) % (int)MONSTER_COUNT;
                drawScreens();
            }
        }
        swiWaitForVBlank();
    }
    return 0;
}
