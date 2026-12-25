/* SongMgr.c's globals, with the values they have in the original program file. */

#include "rs3d_decls.h"

songmgr_song_info sm_Songs[50] = {
    {.Group = 4, .Song = 6, .Volume = 120},
    {.Group = 4, .Song = 7, .Volume = 120},
    {.Group = 4, .Song = 8, .Volume = 120},
    {.Group = 4, .Song = 9, .Volume = 120},
    {.Group = 4, .Song = 10, .Volume = 120},
    {.Group = 5, .Song = 11, .Volume = 118},
    {.Group = 5, .Song = 12, .Volume = 118},
    {.Group = 6, .Song = 13, .Volume = 120},
    {.Group = 6, .Song = 14, .Volume = 120},
    {.Group = 7, .Song = 15, .Volume = 124},
    {.Group = 7, .Song = 16, .Volume = 120},
    {.Group = 8, .Song = 17, .Volume = 120},
    {.Group = 8, .Song = 18, .Volume = 120},
    {.Group = 8, .Song = 19, .Volume = 120},
    {.Group = 8, .Song = 20, .Volume = 120},
    {.Group = 9, .Song = 21, .Volume = 120},
    {.Group = 9, .Song = 22, .Volume = 120},
    {.Group = 10, .Song = 24, .Volume = 120},
    {.Group = 10, .Song = 25, .Volume = 120},
    {.Group = 11, .Song = 26, .Volume = 120},
    {.Group = 11, .Song = 27, .Volume = 120},
    {.Group = 12, .Song = 28, .Volume = 120},
    {.Group = 12, .Song = 29, .Volume = 120},
    {.Group = 13, .Song = 30, .Volume = 115},
    {.Group = 14, .Song = 31, .Volume = 120},
    {.Group = 15, .Song = 32, .Volume = 120},
    {.Group = 15, .Song = 33, .Volume = 120},
    {.Group = 16, .Song = 34, .Volume = 120},
    {.Group = 16, .Song = 35, .Volume = 120},
    {.Group = 17, .Song = 36, .Volume = 120},
    {.Group = 18, .Song = 37, .Volume = 120},
    {.Group = 18, .Song = 38, .Volume = 120},
    {.Group = 18, .Song = 39, .Volume = 120},
    {.Group = 18, .Song = 40, .Volume = 120},
    {.Group = 19, .Song = 41, .Volume = 120},
    {.Group = 19, .Song = 42, .Volume = 120},
    {.Group = 20, .Song = 43, .Volume = 120},
    {.Group = 21, .Song = 44, .Volume = 120},
    {.Group = 22, .Song = 45, .Volume = 120},
    {.Group = 23, .Song = 46, .Volume = 120},
    {.Group = 23, .Song = 47, .Volume = 110},
    {.Group = 24, .Song = 48, .Volume = 120},
    {.Group = 25, .Song = 49, .Volume = 120},
    {.Group = 26, .Song = 50, .Volume = 120},
    {.Group = 27, .Song = 51, .Volume = 120},
    {.Group = 28, .Song = 52, .Volume = 120},
    {.Group = 31, .Song = 92, .Volume = 120},
    {.Group = 33, .Song = 95, .Volume = 120},
    {.Group = 34, .Song = 96, .Volume = 120},
    {.Group = 65535, .Song = 65535, .Volume = 255}
};
uchar sm_LevelSongIds[24] = {6, 12, 13, 15, 6, 21, 24, 26, 28, 15, 30, 31, 17, 32, 34, 15, 37, 41, 31};
ushort sm_JingleSongIds[8] = {53, 54, 55, 89, 60, 58, 57, 59};
bool sm_Fading;
char sm_NumPausedSongs;
bool sm_ChoiceChanged;
bool sm_Started;
songmgr_song sm_NewLevelSong;
songmgr_box_info sm_BoxInfo;
float sm_Timer;
uchar sm_CounterIndex;
songmgr_song sm_CurrentSong;
bool sm_ChangePending;
songmgr_song sm_NextSong;
uchar sm_FlagValue;
int sm_LoopTarget;
uchar sm_FlagIndex;
bool sm_JingleRequest;
bool sm_ConditionActive;
songmgr_song sm_LevelSong;
bool sm_JingleStarting;
bool sm_ChoiceActive;
songmgr_paused sm_PausedSongs[8];
bool sm_NewLevelSongPending;
int sm_CounterLimit;
bool sm_CountingLoops;
byte BYTE_0064bea4;
bool sm_ChoiceWasActive;
byte BYTE_0064beac;
songmgr_song sm_BaseSong;
bool sm_JingleEnded;
bool sm_JinglePlaying;
byte BYTE_0064bedc;
songmgr_song sm_JingleSong;
float sm_TimerLimit;
songmgr_box_info sm_DefaultBoxInfo;
int sm_StartLoop;
bool sm_Playing;
songmgr_stack_entry sm_Stack[8];
uchar sm_StackPtr;
bool sm_FadingOut;
songmgr_song sm_ChosenSong;
bool sm_BoxRequest;
songmgr_song sm_BoxSong;
bool sm_TimerActive;
