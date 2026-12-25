/* title.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

static char data_64aadc[60];

char *CreditsScript = 
    "#m:0#s:1Codesigned and Developed by#s:0Factor 5 and LucasArts##:8#s:1#g:2#e:2Project Leader &\n"
    "Programming#s:0Mark Haigh-Hutchinson#s:1LucasArts#s:1#e:1Lead Programmer &\n"
    "Additional Design#s:0Holger Schmidt#s:1Factor 5##:8#c#s:1#g:2#e:2\n"
    "Lead Level Designer#s:0Kevin Schmitt#s:1LucasArts#s:1#e:1Technical Lead,\n"
    "Sound & Microcode Programming#s:0Thomas Engel#s:1Factor 5##:8#c#s:1#g:2#e:2Level Designers#s:0Chri"
    "s Klie\n"
    "Jeffrey Kung\n"
    "John Kathrein\n"
    "Ryan Kaufman#s:1LucasArts#s:1#e:1\n"
    "\n"
    "Enemy AI Design &\n"
    "Effects Programming#s:0Jens Petersam#s:1Factor 5##:8#c#s:1#g:2#e:2Lead Artist#s:0Craig Rundels#s:1"
    "LucasArts#s:1#e:1Front-End & Cutscene Programming#s:0Florian Sauer#s:1Factor 5##:8#c#s:1#g:2#e:23D"
    " Artists#s:0David Bogan\n"
    "Gaurav Mathur\n"
    "Marc Overney\n"
    "Razmig Mavlian\n"
    "Suzanne House#s:1LucasArts#s:1#e:1\n"
    "\n"
    "\n"
    "Level Editor Programming#s:0Dirk Jagalski#s:1Factor 5##:8#c#s:1#g:2#e:2Texture Artists#s:0Buddy Ha"
    "nnon\n"
    "Paul Topolos#s:1LucasArts#s:1#e:13D and 2D Art#s:0Mario Wagner#s:1Factor 5##:8#c#s:1#g:2#e:2Aesthe"
    "tic Advisor#s:0Paul Topolos#s:1LucasArts#s:1#e:1Additional Art#s:0Bastian Hoppe#s:1Factor 5##:8#c#"
    "s:1#g:2#e:2Cutscenes#s:0Marc Overney#s:1LucasArts#s:1\n"
    "Tools Programming#s:0Hwei-Li Tsao#s:1LucasArts#s:1#e:1\n"
    "\n"
    "Original Music\n"
    "Composer & Director#s:0Chris H\374lsbeck#s:1Factor 5##:8#c#s:1#g:2#e:2Production Managers#s:0Brett To"
    "sti\n"
    "Dan Connors#s:1LucasArts#s:1#e:1\n"
    "Sound Design & Voice Editing#s:0Rudolf Stember#s:1Factor 5##:8#c#s:1#g:2#e:2Production Coordinator"
    "#s:0Dino Ago#s:1LucasArts#s:1\n"
    "Technical Liaison#s:0Chris Klie#s:1LucasArts#s:1#e:1\n"
    "Cutscenes#s:0Tobias Richter\n"
    "Rudolf Stember#s:1Factor 5##:8#c#s:1#g:2#e:2Lead Tester#s:0Aaron Young#s:1LucasArts#s:1#e:1Produce"
    "r & President#s:0Julian Eggebrecht#s:1Factor 5##:8#c#s:1#g:2#e:2Assistant Lead Tester#s:0Michael D"
    "illon\n"
    "Corey Navage#s:1LucasArts#s:1#e:1\n"
    "I.S. Department#s:0Ren\351 F. Henke#s:1Factor 5##:8#c#m:1\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "#QUALITY ASSURANCE\n"
    "\n"
    "Testers\tChip Hinnenberg\n"
    "\tDan Mihoerck\n"
    "\tDarren Brown\n"
    "\tDarren Koepp\n"
    "\tErik Ellicock\n"
    "\tJeff Sanders\n"
    "\tJesse Moore\n"
    "\tJohn 'Buzz' Buzolich\n"
    "\tJulio Torres\n"
    "\tLeland Chee\n"
    "\tLeyton Chew\n"
    "\tMarcus Gaines\n"
    "\tScott Tingley\n"
    "\n"
    "International Lead Tester\tDana Fong\n"
    "Quality Assurance Manager\tMark Cartwright\n"
    "Quality Assurance Supervisor\tDan Pettit\n"
    "\n"
    "\n"
    "#VOICE\n"
    "\n"
    "Voice Department Manager\tTamlynn Niglio\n"
    "Voice Producer & Director\tDarragh O' Farrell\n"
    "Voice Editor\tCoya Elliott\n"
    "Assistant Voice Editor\tCindy Wong\n"
    "Voice Production Coordinator\tPeggy Bartlett\n"
    "\n"
    "\n"
    "#VOICE CAST\n"
    "\n"
    "LUKE SKYWALKER\tBob Bergen\n"
    "WEDGE ANTILLES\tRobert Foster\n"
    "KASAN MOOR\tOlivia Hussey\n"
    "HAN SOLO\tNeil Ross\n"
    "DACK RALTER\tRaphael Sbarge\n"
    "CRIX MADINE\tTerry McGovern\n"
    "ROGUE TEN\tPaul Amendt\n"
    "GENERAL RIEEKAN\tNeil Ross\n"
    "WES JANSON\tTerry McGovern\n"
    "\n"
    "OTHER ROGUE MEMBERS\tPaul Amendt\n"
    "\tOlivia Hussey\n"
    "\tRaphael Sbarge\n"
    "\tRobert Foster\n"
    "\tTerry McGovern\n"
    "\n"
    "Voices recorded at\tScreenMusic Studios &\n"
    "\tLucasArts\n"
    "\tEntertainment Company LLC\n"
    "Voice Script\tKevin Schmitt\n"
    "\tRyan Kaufman\n"
    "\n"
    "Star Wars Theme and\n"
    "Incidental Music Composed by\tJohn Williams\n"
    "\n"
    "\n"
    "#PC VERSION\n"
    "\n"
    "#LucasArts\n"
    "\n"
    "Project Leaders\tBrett Tosti\n"
    "\tMark Haigh-Hutchinson\n"
    "\n"
    "Lead Programmer\tAmit Shalev\n"
    "Programmers\tMartin Simpson\n"
    "\tKevin Grandt\n"
    "Additional Programming\tNolan Erck\n"
    "\tMark Haigh-Hutchinson\n"
    "\tAric Wilmunder\n"
    "\tAndre Bremer\n"
    "Insane and Sweet Programming\tVince Lee\n"
    "\n"
    "Artwork\tSuzanne House\n"
    "Texture Artist\tPaul Topolos\n"
    "Additional Art\tCraig Rundels\n"
    "\n"
    "Lead Tester\tMichael Dillon\n"
    "Assistant Lead Tester\tAaron Young\n"
    "\n"
    "Testers\tLeland Chee\n"
    "\tMarcus P. Gaines\n"
    "\tDarren Koepp\n"
    "\tJesse Moore\n"
    "\tJohn Buzolich\n"
    "\tCatherine Haigler\n"
    "\tDerek Flippo\n"
    "\tJulio Torres\n"
    "\n"
    "Burning Goddesses\tWendy 'Cupcake' Kaplan\n"
    "\tKellie 'Twinky' Walker\n"
    "\n"
    "Quality Assurance Manager\tMark Cartwright\n"
    "Quality Assurance Supervisor\tDan Pettit\n"
    "\n"
    "Compatibility\tChip Hinnenberg\n"
    "\tJim Davison\n"
    "\tDarren Brown\n"
    "\tDan Mihoerck\n"
    "\tCharlie Smith\n"
    "\tLynn Taylor\n"
    "\tScott Tingley\n"
    "\tJason Lauborough\n"
    "\tDoyle Gilstrap, Jr.\n"
    "\n"
    "Product Marketing Manager\tJoel Dreskin\n"
    "\n"
    "Manual Writers\tVictor Cross\n"
    "\tMollie Boero\n"
    "\n"
    "Manual Design\tPatty Hill\n"
    "\n"
    "Internet Marketing Specialist\tJason Deadrich\n"
    "\n"
    "Technical Writers\tLynn Taylor\n"
    "\tChip Hinnenberg\n"
    "\n"
    "Product Support Manager\tDan Gossett\n"
    "Product Support Supervisor\tDave Harris\n"
    "\n"
    "\n"
    "International Manager\tCarole Degoulet\n"
    "International Coordinator\tAdam Pasztory\n"
    "International Development Manager\tAric Wilmunder\n"
    "\n"
    "Package Design\tMoore & Price\n"
    "Box Art\tGreg Winters\n"
    "\n"
    "Public Relations\tTom Sarris\n"
    "\tHeather Twist\n"
    "\tJosh Moore\n"
    "\n"
    "Art Department Technical Manager\tJessica Forys\n"
    "Art Department Coordinator\tLisa Henley\n"
    "Art Department Administrator\tAllison Purdy\n"
    "\n"
    "Product Support Manager\tDan Gossett\n"
    "Product Support Supervisor\tDave Harris\n"
    "Hint Line Supervisor\tTabitha Tosti\n"
    "Senior Hint Line Representative\tBob McGehee\n"
    "\n"
    "I.S. Department\tJames Wood\n"
    "\tAdam Feinglass\n"
    "\tDick Blair\n"
    "\tEd Chin\n"
    "\tErik Ellestad\n"
    "\tIan Campbell\n"
    "\tJim Gordon\n"
    "\tJohn Kenny\n"
    "\tKevin Von Aspern\n"
    "\tLaurel Woods\n"
    "\tRandy Severson\n"
    "\tTom Caudle\n"
    "\n"
    "Lucasfilm Licensing\tAllan Kausch\n"
    "\tAthena Portillo\n"
    "\tDan Riha\n"
    "\tHoward Roffman\n"
    "\tStacy Mollema\n"
    "\n"
    "President\tJack Sorensen\n"
    "Director of Development\tSteve Dauterman\n"
    "Director of Sales and Marketing\tMary Bihr\n"
    "\n"
    "Controller\tTom McCarthy\n"
    "Business Affairs\tJeremy Salesin\n"
    "\tJocelyn Lamm\n"
    "Director of Art\tKaren Chelini\n"
    "Manager of Production Operations\tCamela Boswell\n"
    "\n"
    "\n"
    "#Factor 5\n"
    "\n"
    "Lead Programmer\tThomas Engel\n"
    "Programmers\tJens Petersam\n"
    "\tHolger Schmidt\n"
    "\tFlorian Sauer\n"
    "\n"
    "3D Artwork\tMario Wagner\n"
    "2D Artwork\tBastian Hoppe\n"
    "\n"
    "Sound Design\tRudolf Stember\n"
    "\n"
    "Producer\tJulian Eggebrecht\n"
    "\n"
    "\n"
    "#PERSONAL THANKS\n"
    "\n"
    "Andrea Villegas\tSunny Day\n"
    "Moody\tMousse\n"
    "Donald Ago\tTed Bahora\n"
    "Stevie the Cat\tBlair Hinnenberg\n"
    "Melanie & Emma\tDiana & Ronnie\n"
    "Debra & Adrian\tFluey Noila\n"
    "Rachel and Daniel\tEiran, Roni, and Ori\n"
    "Gogo\tThe Special Ones\n"
    "Oceanus\tLil' Nutbrown\n"
    "\n"
    "Achim Moller\tAlexander Ehrath\n"
    "Andreas Escher\tAngie & Leigh\n"
    "Anja, Philipp & Timon\tAnnie\n"
    "Axel Klemenz\tBruno Wagner\n"
    "Christian Severin\tChristoph Winkler\n"
    "Cynthia\tDoc Bobo\n"
    "Donald Ago\tGunda & Anja Wegner\n"
    "Harvey\tHeiko Linck\n"
    "Holger Schwendler\tJack Birk\n"
    "Janosch\tJuliarose Kloepping\n"
    "Kai Muscheid Lohnert\tKalani Streicher\n"
    "Kathrin S. Kramer\tKlaus-Dieter Hartwig\n"
    "Lisa, Gus, Olive\tLutz Osterkorn\n"
    "Maren Hoppe\tMatthias Donauer\n"
    "Max\tMelanie and Emma, Diana and Ronnie\n"
    "Michelle Burgdorf\tMichelle, Lucy, and Oscar\n"
    "Mike & Megan\tMom, Daddy, and Radhika\n"
    "Mossy and Zimbo\tMr. and Mrs. Schmitt\n"
    "Multimediapark Langen\tOksana Rundels\n"
    "Peter & Jacek Maron\tPit\n"
    "Rob, Steve & the Team\tRobin Stember\n"
    "Shon Bros.\tSiope & Stefan Schulze\n"
    "Stefan Tsuparidis\tSteffen Blass\n"
    "Sven Werner\tTeddy and Stevie the Cat\n"
    "Thomas & Holle M\374nster\tWilli B\344cker\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "\n"
    "~#m:0#s:1Very Special Thanks to#s:0GEORGE LUCAS#q##:9";
uchar BlackColor[4] = {0, 0, 0, 255};
uchar OffWhiteColor[4] = {235, 225, 215, 255};
uchar WhiteColor[4] = {255, 255, 255, 255};
uchar GoldColor[4] = {225, 175, 0, 255};
uchar DarkGoldColor[4] = {160, 125, 0, 255};
uchar LightBlueColor[4] = {122, 178, 255, 255};
uchar BlueColor[4] = {20, 74, 165, 255};
uchar GreenColor[4] = {79, 217, 38, 255};
uchar LightRedColor[4] = {255, 110, 110, 255};
uchar AmberColor[4] = {255, 200, 0, 255};
uchar TranslucentBlueColor[4] = {102, 173, 243, 128};
title_bio Bios[6] = {
    {
        .Name = 91,
        .Image = "b_wedge",
        .Width = 128,
        .Height = 224,
        .X = 60,
        .Y = 30,
        .TitleX = -50,
        .Text = 70,
        .Indent = 145,
        .IndentEnd = 170,
        .Speech = {421, 422, 423, 424, 65535}
    },
    {
        .Name = 92,
        .Image = "b_dack",
        .Width = 192,
        .Height = 160,
        .X = 50,
        .Y = 50,
        .TitleX = -25,
        .Text = 66,
        .Indent = 200,
        .IndentEnd = 105,
        .Speech = {390, 391, 392, 65535}
    },
    {
        .Name = 93,
        .Image = "b_hobbie",
        .Width = 192,
        .Height = 160,
        .X = 50,
        .Y = 90,
        .TitleX = -120,
        .Text = 67,
        .Indent = 200,
        .IndentEnd = 155,
        .Speech = {396, 397, 398, 399, 65535}
    },
    {
        .Name = 94,
        .Image = "b_zev",
        .Width = 128,
        .Height = 224,
        .X = 60,
        .Y = 84,
        .TitleX = -50,
        .Text = 71,
        .Indent = 145,
        .IndentEnd = 224,
        .Speech = {425, 426, 427, 65535}
    },
    {
        .Name = 95,
        .Image = "b_janson",
        .Width = 192,
        .Height = 160,
        .X = 50,
        .Y = 75,
        .TitleX = -25,
        .Text = 68,
        .Indent = 200,
        .IndentEnd = 145,
        .Speech = {400, 401, 402, 65535}
    },
    {
        .Name = 96,
        .Image = "b_kasan",
        .Width = 192,
        .Height = 160,
        .X = 50,
        .Y = 55,
        .TitleX = -25,
        .Text = 69,
        .Indent = 200,
        .IndentEnd = 120,
        .Speech = {410, 411, 412, 65535}
    }
};
title_option OptionToggles[7] = {
    {.ClearText = 100, .SetText = 101, .Menu = 3},
    {.ClearText = 102, .SetText = 103, .Bit = 2, .Menu = 3},
    {.ClearText = 104, .SetText = 105, .Bit = 1, .Menu = 3},
    {.ClearText = 106, .SetText = 107, .Bit = 6, .Menu = 3},
    {.ClearText = 108, .SetText = 109, .Bit = 8, .Menu = 3},
    {.ClearText = 110, .SetText = 111, .Global = 1, .Menu = 3},
    {.ClearText = 120, .SetText = 121, .Global = 1, .Bit = 4, .Menu = 6}
};
ushort LanguageTexts[5] = {122, 123, 124, 125, 126};
ushort SpeechSampleList[2] = {603, 65535};
ushort *ControlSetMasks[4] = {control_set_0, control_set_1, control_set_2, control_set_3};
char *LetterChars = "ABCDEFGHIJKLMNOPQRSTUVWXYZ!?&";
hal_light LettersLight = {.type = 2, .dir = {.z = 1.0f}, .color = {1.0f, 0.95f, 0.9f}};
hal_light LogoLights[2] = {
    {.next = &LogoLights[1], .type = 1, .dir = {.z = 1.0f}, .color = {0.25f, 0.25f, 0.25f}},
    {.prev = LogoLights, .type = 1, .dir = {.x = -0.5f, .y = 0.5f, .z = 4.0f}, .color = {1.0f, 1.0f, 1.0f}}
};
short SpeechSamples[4] = {45, 605, 66, 155};
hal_light MedalLights[2] = {
    {.next = &MedalLights[1], .type = 1, .dir = {.z = 1.0f}, .color = {0.5f, 0.5f, 0.5f}},
    {.prev = MedalLights, .type = 1, .dir = {.x = -0.5f, .y = 0.5f, .z = 4.0f}, .color = {2.0f, 1.5f, 1.0f}}
};
ushort TallyModeText[4] = {220, 219, 219, 221};
char *LegalText[2][10] = {
    {
        "STAR WARS%: ROGUE SQUADRON^", "$ LucasArts Entertainment Company LLC.\n",
        "$ Lucasfilm Ltd. & ^ All rights reserved.\n", "Used under authorization.",
        "The LucasArts logo is a registered trademark of Lucasfilm Ltd.,\n", "used under authorization.\n",
        "The Factor 5 logo is a trademark of Factor 5.", "Presented in MOsys     Surround", "FX",
        "Expansion Pak enhanced"
    },
    {
        "STAR WARS^: ROGUE SQUADRON^", "$ LucasArts Entertainment Company LLC.\n",
        "$ Lucasfilm Ltd. & ^ All rights reserved.\n", "Used under authorization.",
        "The LucasArts logo is a trademark of Lucasfilm Ltd.,\n", "used under authorization.\n",
        "The Factor 5 logo is a trademark of Factor 5.", "Presented in MOsys     Surround", "FX",
        "Expansion Pak enhanced"
    }
};
title_song Songs[62] = {
    {.Name = "ROGUE TITLE", .Song = 1},
    {.Name = "LOGOS"},
    {.Name = "STAR WARS TITLE", .Song = 2},
    {.Name = "THE BRIEFING ROOM", .Song = 5},
    {.Name = "THE HANGAR", .Song = 3},
    {.Name = "MAY THE FORCE BE WITH YOU", .Song = 4},
    {.Name = "TATOOINE WASTELANDS", .Song = 6},
    {.Name = "PROBE DROIDS!", .Song = 9},
    {.Name = "LUKE SKYWALKER", .Song = 7},
    {.Name = "SILENCE", .Song = 45},
    {.Name = "TIE FIGHTER ATTACK", .Song = 47},
    {.Name = "BARKHESH CARGO DELIVERY", .Song = 12},
    {.Name = "WHERE IS THE SHIP?", .Song = 13},
    {.Name = "UP AND AWAY", .Song = 14},
    {.Name = "CRIX MADINE", .Song = 15},
    {.Name = "SAVE THE CITY", .Song = 46},
    {.Name = "INTO THE TRAP 1", .Song = 17},
    {.Name = "INTO THE TRAP 2", .Song = 19},
    {.Name = "SHADOWS OVER JADE MOON", .Song = 21},
    {.Name = "HELP ME OUT", .Song = 48},
    {.Name = "KASAN MOOR THEME", .Song = 91},
    {.Name = "WALKER FACTORY", .Song = 24},
    {.Name = "HIT & RUN", .Song = 51},
    {.Name = "ASSAULT RUN", .Song = 26},
    {.Name = "BOMBER MISSION", .Song = 49},
    {.Name = "WEDGE'S RESCUE", .Song = 28},
    {.Name = "SUSPENSE", .Song = 44},
    {.Name = "CITY IN THE CLOUDS", .Song = 30},
    {.Name = "MISSION AHEAD - SEQ", .Song = 81},
    {.Name = "TALORAAN SKY - SEQ", .Song = 82},
    {.Name = "STANDING BY - SEQ", .Song = 83},
    {.Name = "UPCOMING - SEQ", .Song = 84},
    {.Name = "SPEEDER ATTACK - SEQ", .Song = 85},
    {.Name = "THE DARK - SEQ", .Song = 86},
    {.Name = "TATOOINE MORNING - SEQ", .Song = 87},
    {.Name = "THE FUTURE - SEQ", .Song = 88},
    {.Name = "SNOWSPEEDER THEME", .Song = 31},
    {.Name = "AIR / GROUND BATTLE", .Song = 52},
    {.Name = "VOLCANO BATTLE", .Song = 11},
    {.Name = "SAVE THE BACTA", .Song = 34},
    {.Name = "IMPERIAL MARCH", .Song = 95},
    {.Name = "THE WORLD DEVASTATOR", .Song = 76},
    {.Name = "ROGUE THEME - REPRISE", .Song = 36},
    {.Name = "FIGHT FOR THE GALAXY", .Song = 50},
    {.Name = "THE TRENCH RUN", .Song = 41},
    {.Name = "SNOW BATTLE - REMIX", .Song = 43},
    {.Name = "BLAST IT!", .Song = 52},
    {.Name = "STAR WARS - JINGLE", .Song = 53},
    {.Name = "GAME OVER - JINGLE", .Song = 54},
    {.Name = "THE LOST LIFE - JINGLE", .Song = 55},
    {.Name = "ALL CLEAR - JINGLE", .Song = 56},
    {.Name = "BAD NEWS - JINGLE", .Song = 57},
    {.Name = "PRISONER SAVED - JINGLE", .Song = 58},
    {.Name = "ROGUE - JINGLE", .Song = 59},
    {.Name = "A NEW THREAT 1", .Song = 89},
    {.Name = "A NEW THREAT 2", .Song = 60},
    {.Name = "MISSION SUCCESSFUL", .Song = 80},
    {.Name = "BEGGAR'S CANYON RACE", .Song = 37},
    {.Name = "SANDCRAWLER SHORTCUT", .Song = 39},
    {.Name = "FINALE / CELEBRATION", .Song = 93},
    {.Name = "CREDITS", .Song = 94},
    {.Name = data_64aadc}
};
title_song_group SongGroups[94] = {
    {.Song = 92, .Group = 31},
    {.Song = 97, .Group = 35},
    {.Song = 53, .Group = 29},
    {.Song = 48, .Group = 24},
    {.Song = 46, .Group = 23},
    {.Song = 45, .Group = 22},
    {.Song = 44, .Group = 21},
    {.Song = 33, .Group = 15},
    {.Song = 32, .Group = 15},
    {.Song = 25, .Group = 10},
    {.Song = 24, .Group = 10},
    {.Song = 22, .Group = 9},
    {.Song = 21, .Group = 9},
    {.Song = 14, .Group = 6},
    {.Song = 13, .Group = 6},
    {.Song = 12, .Group = 5},
    {.Song = 11, .Group = 5},
    {.Song = 7, .Group = 4},
    {.Song = 6, .Group = 4},
    {.Song = 5, .Group = 3},
    {.Song = 4, .Group = 3},
    {.Song = 3, .Group = 3},
    {.Song = 2, .Group = 2},
    {0},
    {.Song = 35, .Group = 16},
    {.Song = 34, .Group = 16},
    {.Song = 18, .Group = 8},
    {.Song = 17, .Group = 8},
    {.Song = 16, .Group = 7},
    {.Song = 15, .Group = 7},
    {.Song = 55, .Group = 29},
    {.Song = 54, .Group = 29},
    {.Song = 47, .Group = 23},
    {.Song = 36, .Group = 17},
    {.Song = 29, .Group = 12},
    {.Song = 28, .Group = 12},
    {.Song = 20, .Group = 8},
    {.Song = 19, .Group = 8},
    {.Song = 10, .Group = 4},
    {.Song = 9, .Group = 4},
    {.Song = 8, .Group = 4},
    {.Song = 76, .Group = 30},
    {.Song = 67, .Group = 30},
    {.Song = 66, .Group = 30},
    {.Song = 64, .Group = 30},
    {.Song = 63, .Group = 30},
    {.Song = 62, .Group = 30},
    {.Song = 90, .Group = 30},
    {.Song = 89, .Group = 30},
    {.Song = 88, .Group = 30},
    {.Song = 87, .Group = 30},
    {.Song = 86, .Group = 30},
    {.Song = 85, .Group = 30},
    {.Song = 84, .Group = 30},
    {.Song = 83, .Group = 30},
    {.Song = 82, .Group = 30},
    {.Song = 81, .Group = 30},
    {.Song = 80, .Group = 30},
    {.Song = 79, .Group = 30},
    {.Song = 78, .Group = 30},
    {.Song = 77, .Group = 30},
    {.Song = 75, .Group = 30},
    {.Song = 74, .Group = 30},
    {.Song = 73, .Group = 30},
    {.Song = 72, .Group = 30},
    {.Song = 71, .Group = 30},
    {.Song = 70, .Group = 30},
    {.Song = 69, .Group = 30},
    {.Song = 68, .Group = 30},
    {.Song = 65, .Group = 30},
    {.Song = 61, .Group = 30},
    {.Song = 91, .Group = 30},
    {.Song = 93, .Group = 32},
    {.Song = 96, .Group = 34},
    {.Song = 95, .Group = 33},
    {.Song = 94, .Group = 32},
    {.Song = 30, .Group = 13},
    {.Song = 37, .Group = 18},
    {.Song = 39, .Group = 18},
    {.Song = 1, .Group = 1},
    {.Song = 51, .Group = 27},
    {.Song = 50, .Group = 26},
    {.Song = 52, .Group = 28},
    {.Song = 49, .Group = 25},
    {.Song = 26, .Group = 11},
    {.Song = 27, .Group = 11},
    {.Song = 31, .Group = 14},
    {.Song = 41, .Group = 19},
    {.Song = 43, .Group = 20},
    {.Song = 56, .Group = 29},
    {.Song = 57, .Group = 29},
    {.Song = 58, .Group = 29},
    {.Song = 59, .Group = 29},
    {.Song = 60, .Group = 29}
};
title_show_craft ShowCrafts[18] = {
    {.Path = "pl_crafts/snowspeeder", .Name = "snowspeeder", .Scale = 1.5f},
    {.Path = "pl_crafts/vwing", .Name = "vwing", .Scale = 1.2f},
    {.Path = "imp_stuff/wskimmer", .Name = "waveskimmer", .Scale = 0.3f, .Y = 1.5f},
    {.Path = "pl_crafts/falcon", .Name = "falcon", .Scale = 0.5f},
    {.Path = "reb_stuff/r_combat", .Name = "r_combat", .Scale = 0.6f, .Y = 1.0f},
    {.Path = "pl_crafts/t16", .Name = "t16", .Scale = 0.6f},
    {.Path = "reb_stuff/r_transp", .Name = "reb_transport", .Scale = 0.5f, .Y = 1.0f},
    {.Path = "pl_crafts/awing", .Name = "awing", .Scale = 1.3f},
    {.Path = "imp_stuff/raptor", .Name = "raptor", .Scale = 1.2f},
    {.Path = "imp_stuff/tie_d", .Name = "tie_d", .Scale = 1.0f},
    {.Path = "pl_crafts/xwing", .Name = "xwing", .Scale = 1.0f},
    {.Path = "imp_stuff/assboat", .Name = "assault_boat", .Scale = 1.2f, .Y = 1.0f},
    {.Path = "imp_stuff/tieinter", .Name = "tie_inter", .Scale = 1.0f},
    {.Path = "imp_stuff/prbdroid", .Name = "probe_droid", .Scale = 1.2f},
    {.Path = "pl_crafts/ywing", .Name = "ywing", .Scale = 0.9f},
    {.Path = "imp_stuff/shuttle", .Name = "imp_shuttle", .Scale = 1.2f},
    {.Path = "gnrc_stuff/cloudcar", .Name = "v_tcc_hi", .Scale = 0.7f},
    {.Path = "imp_stuff/tiefighter", .Name = "tie_fighter", .Scale = 1.0f}
};
char PasscodeText[9] = "12345678";
char SongNameText[30] = "MAY THE FORCE BE WITH YOU!!!!";
title_slider *Slider;
char EraseHeading[96];
float FLOAT_006492e0;
short SHORT_006492e4;
title_menu MenuData;
layer_pool *LayerPool;
title_letters *LetterRing;
uchar BioSwitching;
fonts_glow *BioGlow;
layer_pool *BackPool;
layer *FadeLayer;
object_inst *RebelLogo[3];
object_inst *Medal;
hal_vec3 RefNormals[64];
layer_pool *FrontPool;
hal_node *SlotLogoNodes;
ushort RefTags[64];
hal_node *ShowLists[4];
layer *TallyShadowLayer;
DRAW_MSG ShowDrawMsg;
backdrop *TallyShadow;
backdrop *Logo;
float LettersFade;
float SlotSpinDir;
sbyte BioIndex;
layer LogoShadowLayer;
float EraseFade;
hal_mesh *MedalFaces[3];
uchar CreditsDone;
uchar KeepBackground;
uchar SongSel;
uchar SongPlaying;
short SHORT_0064985c;
float HiScoreFade;
uchar SpeechOff;
float SlotTextAlpha;
char SlotTurn;
char HiScoreText[2048];
sbyte BioSel;
backdrop *Background;
hob_snode *RebelRefFaceNode;
uint SongSeq;
SND_REVERB CreditsReverb;
title_menu SavedMenu;
object_inst *ControllerModel;
hal_view View;
SND_REVERB ShowroomReverb;
hal_node ShowNode;
backdrop *SkywalkerHead;
title_slot Slot[3];
backdrop *Hilite;
float HiScoreFadeDir;
speech_queue *VoiceQueue;
uchar EraseAsked;
uchar SlotRelabelled;
object_inst *PasscodeModel;
uchar EraseState;
ushort RefMat;
float ScreenTime;
backdrop *BioImage;
SND_REVERB MenuReverb;
char MenuHeading[32];
float SlotSpin;
sbyte CurSlot;
hal_mesh ShowMesh;
layer *TallyHeading;
title_hiscores HiScoreState;
backdrop *NextBackground;
float NameFade;
float EraseSlotFade;
bool SelectReset;
bool Erased;
bool EraseExit;
uchar EraseSlotStep;
