#include "rs3d_decls.h"

/* game: the LecShare module "game", through which the Fett front end and its scripts reach the game. Its
   interface starts, pauses and quits the game, reads and stores the settings and the players' data, and
   gives the settings' defaults. The module also starts the front end and enters the program's outermost
   loop (ApplicationRun), shows the line that explains the highlighted screen object, and has the natives by
   which a script leaves for the credits, the biographies or the high scores. */

/* what GetGameData and SetGameData read and store: their kind */
#ifndef GAME_DATA_CONTROL
#define GAME_DATA_CONTROL 0
#endif
#ifndef GAME_DATA_CONTROL_AXIS
#define GAME_DATA_CONTROL_AXIS 1
#endif
#ifndef GAME_DATA_CONTROL_MISC
#define GAME_DATA_CONTROL_MISC 2
#endif
#ifndef GAME_DATA_VIDEO
#define GAME_DATA_VIDEO 3
#endif
#ifndef GAME_DATA_AUDIO
#define GAME_DATA_AUDIO 4
#endif
#ifndef GAME_DATA_GENERAL
#define GAME_DATA_GENERAL 5
#endif
#ifndef GAME_DATA_PLAYER
#define GAME_DATA_PLAYER 6
#endif
#ifndef GAME_DATA_SAVE_PLAYER
#define GAME_DATA_SAVE_PLAYER 7
#endif
#ifndef LOAD_DATA
#define LOAD_DATA 8
#endif
#ifndef GAME_DATA_GET_DEFAULT
#define GAME_DATA_GET_DEFAULT 9
#endif

/* the devices of the control settings; the keyboard's three rows follow */
#ifndef JOYSTICK
#define JOYSTICK 0
#endif
#ifndef MOUSE
#define MOUSE 1
#endif

/* entries of a device's PlayerSettings.ControlMisc */
#ifndef MISC_ENABLED
#define MISC_ENABLED 0
#endif
#ifndef FORCE_FEEDBACK_ENABLED
#define FORCE_FEEDBACK_ENABLED 5
#endif

/* the lowest and the highest of the four buttons that stand for a joystick's POV hat */
#ifndef CONTROLLER_POV_UP
#define CONTROLLER_POV_UP 0x1000
#endif
#ifndef CONTROLLER_POV_LEFT
#define CONTROLLER_POV_LEFT 0x8000
#endif

/* GAME_DATA_GENERAL: the number of general settings, and the index that stands for the cheats */
#ifndef GENERAL_MAX
#define GENERAL_MAX 5
#endif
#ifndef PASSCODE
#define PASSCODE 6
#endif

/* FettStartScreen */
#ifndef FETT_SCREEN_OPTIONS
#define FETT_SCREEN_OPTIONS 3
#endif

/* Next_N64: the screen of main_frontend_Run that follows the Fett front end */
#ifndef FRONTEND_SCREEN_CREDITS
#define FRONTEND_SCREEN_CREDITS 9
#endif
#ifndef FRONTEND_SCREEN_SHOWROOM
#define FRONTEND_SCREEN_SHOWROOM 11
#endif
#ifndef FRONTEND_SCREEN_HISCORES
#define FRONTEND_SCREEN_HISCORES 12
#endif
#ifndef FRONTEND_SCREEN_BIOS
#define FRONTEND_SCREEN_BIOS 13
#endif

/* game_state.Cheats[0] */
#ifndef CHEAT_CONCERT_HALL
#define CHEAT_CONCERT_HALL 0x80000
#endif
#ifndef CHEAT_AT_THE_MOVIES
#define CHEAT_AT_THE_MOVIES 0x100000
#endif

/* obj_ObjectSetVal's property for a text object's text */
#ifndef TEXT_SETVAL_source_text
#define TEXT_SETVAL_source_text 2
#endif

/* game_state.Level: the last level before the bonus levels */
#ifndef LEVEL_CALAMARI
#define LEVEL_CALAMARI 15
#endif

/* Keeps the service table and the configuration string, and registers the module's own interface and
   the game's under their names. Returns 0, also where a registration fails. */
int __cdecl game_module_initialize(LecShare_ServiceTable *lecshare, char *config)
{
    game_lecshare = lecshare;
    game_module_config = config;
    game_lecshare->Register("LECMODULE=game", &game_lecmodule_interface);
    game_lecshare->Register("GAME=game", &game_interface);
    return 0;
}

/* Takes the two registrations of game_module_initialize back. */
void __cdecl game_module_terminate(void)
{
    game_lecshare->Unregister("GAME=game");
    game_lecshare->Unregister("LECMODULE=game");
}

/* The module's Startup: clears the flags by which the Fett front end leaves, stays or quits. Returns 0. */
int __cdecl game_module_startup(void)
{
    LeaveFett = false;
    GamePaused = false;
    FettQuitRequested = 0;
    return 0;
}

/* The module's Shutdown: does nothing. */
void __cdecl game_module_shutdown(void)
{
}

/* Has the Fett front end leave, and makes the current player's saved game the current game, by way of the
   save slot with the player's index. Whether there is a current player is not tested. Returns 0. */
int __cdecl game_start_game(void)
{
    GamePaused = false;
    LeaveFett = true;
    load_save_GetSavedGame((uchar)CurrentPlayer);
    load_save_LoadGame((uchar)CurrentPlayer);
    return 0;
}

/* Turns GamePaused over and sets LeaveFett. FettMain_FruteLoop leaves only while GamePaused is not set:
   the call that sets it keeps the front end running, with FETT_SCREEN_OPTIONS as its start screen, and
   the one that clears it lets the front end leave. Returns 0. */
int __cdecl game_pause_game(void)
{
    GamePaused = !GamePaused;
    LeaveFett = true;
    if (GamePaused) {
        FettStartScreen = FETT_SCREEN_OPTIONS;
    }
    return 0;
}

/* GetSavedGames of the game interface: does nothing and returns 0. */
int __cdecl game_get_saved_games(void *p1)
{
    (void)p1;
    return 0;
}

/* SetSavedGame of the game interface: does nothing and returns 0. */
int __cdecl game_set_saved_game(int p1, int p2, int p3)
{
    (void)p1;
    (void)p2;
    (void)p3;
    return 0;
}

/* GetHighScores of the game interface: does nothing and returns 0. */
int __cdecl game_get_high_scores(void *p1)
{
    (void)p1;
    return 0;
}

/* SetHighScore of the game interface: does nothing and returns 0. */
int __cdecl game_set_high_score(int p1, int p2, int p3, int p4)
{
    (void)p1;
    (void)p2;
    (void)p3;
    (void)p4;
    return 0;
}

/* as 0 or 1 */
#define IN_RANGE(v, lo, hi) ((v) >= (lo) && (v) <= (hi) ? 1 : 0)

#pragma warning(push)
#pragma warning(disable: 4701)
/* Reads one setting into the int at dst, by kind:
   GAME_DATA_CONTROL, GAME_DATA_CONTROL_AXIS, GAME_DATA_CONTROL_MISC: entry p3 of device p2;
   GAME_DATA_VIDEO, GAME_DATA_AUDIO, GAME_DATA_GENERAL: setting p2;
   GAME_DATA_GENERAL with PASSCODE as p2: makes the settings' cheats the game's, and leaves dst alone;
   GAME_DATA_PLAYER: what GetPlayerData gives for the item p2, the player p3 and the field p4, which
   need not be an int;
   LOAD_DATA: calls LoadPlayers, and leaves dst alone;
   GAME_DATA_GET_DEFAULT: the default of the setting that p2, as the kind, p3 and p4 name. A control's
   is 0 where its device has no defaults, where the joystick lacks the button or the axis or the mouse the
   button, for MISC_ENABLED where there is no joystick or no mouse, and for FORCE_FEEDBACK_ENABLED where the
   joystick has none. With GAME_DATA_GENERAL and PASSCODE it turns the game's
   cheats off instead, and leaves dst alone.
   Any other kind does nothing. No index is checked but the general settings'. Always returns 0. */
int __cdecl game_get_game_data(int kind, int p2, int p3, int p4, void *dst)
{
    PlayerSettings *settings = &CurrentSettings;
    int type;
    int index;
    int entry;
    int field;
    int button_index;
    uchar button_count;
    uchar present;

    if (kind == GAME_DATA_GET_DEFAULT) {
        type = p2;
        index = p3;
        entry = p4;
        switch (type) {
        case GAME_DATA_CONTROL:
            if (ControlDefaults[index] == NULL || ControlDefaults[index][entry] == 0) {
                *(int *)dst = 0;
            } else if (index == JOYSTICK || index == MOUSE) {
                button_count = 0;
                button_index = controller_GetButtonIndex(ControlDefaults[index][entry]);
                *(int *)dst = 0;
                if (index == MOUSE) {
                    button_count = input_info.mouse.buttons;
                } else if (index == JOYSTICK) {
                    if (input_info.joy[current_joystick].povs != 0
                        && IN_RANGE(ControlDefaults[index][entry], CONTROLLER_POV_UP, CONTROLLER_POV_LEFT)) {
                        *(int *)dst = ControlDefaults[index][entry];
                    } else {
                        button_count = input_info.joy[current_joystick].buttons;
                    }
                }
                if (button_index < button_count && *(int *)dst == 0) {
                    *(int *)dst = ControlDefaults[index][entry];
                }
            } else {
                *(int *)dst = ControlDefaults[index][entry];
            }
            break;

        case GAME_DATA_CONTROL_AXIS:
            if (ControlAxisDefaults[index] == NULL) {
                *(int *)dst = 0;
            } else {
                if (index == JOYSTICK) {
                    /* the axes are numbered from 1, and bit 0 of axes is the first one's.
                       note: for a default of 0, no axis, the shift is by -1, which the processor takes as
                       31: the low byte is 0, and so is the result */
                    present = (uchar)((1 << (ControlAxisDefaults[index][entry] - 1))
                                      & input_info.joy[current_joystick].axes);
                } else {
                    present = 1;
                }
                if (present != 0) {
                    *(int *)dst = ControlAxisDefaults[index][entry];
                } else {
                    *(int *)dst = 0;
                }
            }
            break;

        case GAME_DATA_CONTROL_MISC:
            if (ControlMiscDefaults[index] == NULL) {
                *(int *)dst = 0;
            } else {
                /* note: present stays unset for the joystick's entries other than MISC_ENABLED and
                   FORCE_FEEDBACK_ENABLED and for the mouse's other than MISC_ENABLED: whether they get their
                   default or 0 depends on what the stack holds there. In the original's program that is not 0 */
                present = 1; /* not in the original */
                switch (index) {
                case JOYSTICK:
                    switch (entry) {
                    case MISC_ENABLED:
                        present = input_info.joy[current_joystick].present;
                        break;
                    case FORCE_FEEDBACK_ENABLED:
                        present = input_info.joy[current_joystick].ff;
                        break;
                    }
                    break;
                case MOUSE:
                    switch (entry) {
                    case MISC_ENABLED:
                        present = input_info.mouse.present;
                        break;
                    }
                    break;
                default:
                    present = 1;
                    break;
                }
                if (present != 0) {
                    *(int *)dst = ControlMiscDefaults[index][entry];
                } else {
                    *(int *)dst = 0;
                }
            }
            break;

        case GAME_DATA_GENERAL:
            if (index < GENERAL_MAX) {
                *(int *)dst = GeneralDefaults[index];
            } else {
                switch (index) {
                case PASSCODE:
                    current_game.Cheats[0] = 0;
                    current_game.Cheats[1] = 0;
                    break;
                }
            }
            break;

        case GAME_DATA_VIDEO:
            *(int *)dst = VideoDefaults[index];
            break;

        case GAME_DATA_AUDIO:
            *(int *)dst = AudioDefaults[index];
            break;
        }
    } else {
        type = kind;
        index = p2;
        entry = p3;
        field = p4;
        switch (type) {
        case GAME_DATA_CONTROL:
            *(int *)dst = settings->Control[index][entry];
            break;

        case GAME_DATA_CONTROL_AXIS:
            *(int *)dst = settings->ControlAxis[index][entry];
            break;

        case GAME_DATA_CONTROL_MISC:
            *(int *)dst = settings->ControlMisc[index][entry];
            break;

        case GAME_DATA_GENERAL:
            if (index < GENERAL_MAX) {
                *(int *)dst = settings->General[index];
            } else {
                switch (index) {
                case PASSCODE:
                    current_game.Cheats[0] = settings->Cheats[0];
                    current_game.Cheats[1] = settings->Cheats[1];
                    break;
                }
            }
            break;

        case GAME_DATA_AUDIO:
            *(int *)dst = settings->Audio[index];
            break;

        case GAME_DATA_VIDEO:
            *(int *)dst = settings->Video[index];
            break;

        case GAME_DATA_PLAYER:
            GetPlayerData(index, entry, field, dst);
            break;

        case LOAD_DATA:
            LoadPlayers();
            break;
        }
    }
    return 0;
}
#pragma warning(pop)

/* Stores one setting, by kind, and then has ApplySettingsToGame put the settings into effect, whatever the
   kind (it does nothing without a current player):
   GAME_DATA_CONTROL, GAME_DATA_CONTROL_AXIS, GAME_DATA_CONTROL_MISC: value becomes entry p3 of device p2;
   GAME_DATA_VIDEO, GAME_DATA_AUDIO, GAME_DATA_GENERAL: value becomes setting p2;
   GAME_DATA_GENERAL with PASSCODE as p2: makes the game's cheats the settings', without value;
   GAME_DATA_PLAYER: SetPlayerData with the item p2, the player p3 and the field p4; for the items that
   take a text or a saved game, value is its address;
   GAME_DATA_SAVE_PLAYER: writes the current player to his file, if he counts as not saved.
   Any kind but the last two, one that stores nothing too, first makes the current player count as not saved;
   GAME_DATA_PLAYER leaves that to SetPlayerData. No index is checked but the general settings'. Always returns 0. */
int __cdecl game_set_game_data(int kind, int p2, int p3, int p4, int value)
{
    PlayerSettings *settings;

    if (kind != GAME_DATA_PLAYER && kind != GAME_DATA_SAVE_PLAYER) {
        PlayerSaved = false;
    }
    settings = &CurrentSettings;
    switch (kind) {
    case GAME_DATA_CONTROL:
        settings->Control[p2][p3] = (ushort)value;
        break;

    case GAME_DATA_CONTROL_AXIS:
        settings->ControlAxis[p2][p3] = (ushort)value;
        break;

    case GAME_DATA_CONTROL_MISC:
        settings->ControlMisc[p2][p3] = (ushort)value;
        break;

    case GAME_DATA_GENERAL:
        if (p2 < GENERAL_MAX) {
            settings->General[p2] = value;
        } else {
            switch (p2) {
            case PASSCODE:
                settings->Cheats[0] = current_game.Cheats[0];
                settings->Cheats[1] = current_game.Cheats[1];
                break;
            }
        }
        break;

    case GAME_DATA_AUDIO:
        settings->Audio[p2] = value;
        break;

    case GAME_DATA_VIDEO:
        settings->Video[p2] = value;
        break;

    case GAME_DATA_PLAYER:
        SetPlayerData(p2, p3, p4, (char *)value);
        break;

    case GAME_DATA_SAVE_PLAYER:
        SaveCurrentPlayer();
        break;
    }
    ApplySettingsToGame();
    return 0;
}

/* Runs the program: sets up the settings and the player profiles, then the Fett front end with the
   program's arguments, and enters the game's outermost loop, which does not come back. */
int __cdecl ApplicationRun(int argc, char **argv)
{
    rogue_memory_LogUsage("ApplicationRun, start");
    InitFettDefaults();
    rogue_memory_LogUsage("ApplicationRun, after InitFettDefaults");
    fett_module_initialize(argc, argv);
    rogue_memory_LogUsage("ApplicationRun, after fett_module_initialize, before game_start_part2");
    game_start_part2();
    return 0;
}

/* QuitGame of the game interface: sets FettQuitRequested, which FettMain_FruteLoop tests before each frame
   to shut the front end down and end the program. Returns 0.
   note: a request made while a frame runs is lost, since the loop then stores RunEditorFrame's result in
   FettQuitRequested. */
int __cdecl game_quit_game(void)
{
    FettQuitRequested = 1;
    return 0;
}

/* Shows the explanation of the screen object called name in the text object "expline": the text
   ExplanationLines has for it, or, for a player's box ("player_1" and on, or "selected_player_box" for the
   current player), the text of the level in the player's saved game and the date of that game; at level 0
   the text alone. For NULL and for an object without an explanation the line is emptied. Nothing changes
   when name is the one of the last call. While ExplanationLineEnabled is 0 the call only forgets that
   last name. Always returns 0. */
int __cdecl UpdateExplanationLine(char *name)
{
    bool found;
    char box_name[20];
    int i;
    char text[152];
    swe_object *expline;

    if (ExplanationLineEnabled == 0) {
        strcpy(LastExplanationObject, "");
        return 0;
    }

    found = false;
    if (name != NULL) {
        if (strcmp(name, LastExplanationObject) != 0) {
            for (i = 0; ExplanationLines[i].object_name != NULL; i++) {
                if (strcmp(ExplanationLines[i].object_name, name) == 0 && ExplanationLines[i].text != NULL) {
                    expline = obj_ObjectFind("expline");
                    if (expline != NULL) {
                        obj_ObjectSetVal(expline, TEXT_SETVAL_source_text, (int)ExplanationLines[i].text, 0, 0, 0);
                    }
                    found = true;
                    break;
                }
            }

            if (!found && NumPlayers != 0) {
                for (i = 0; i < NumPlayers; i++) {
                    sprintf(box_name, "player_%d", i + 1);
                    if (strcmp(box_name, name) == 0) {
                        found = true;
                        break;
                    }
                }
                if (!found && strcmp("selected_player_box", name) == 0) {
                    /* note: -1, no current player, is not tested */
                    i = CurrentPlayer;
                    found = true;
                }
                if (found) {
                    expline = obj_ObjectFind("expline");
                    if (PlayerProfiles[i].Save.Level > 0) {
                        sprintf(text, "%s, %s", TextResource_GetText(PlayerProfiles[i].Save.Level),
                                PlayerProfiles[i].Save.Date);
                    } else if (PlayerProfiles[i].Save.Level > LEVEL_CALAMARI) {
                        /* note: never reached, since the test above takes every level but 0: a bonus level
                           gets the text of its own number */
                        sprintf(text, "%s, %s", TextResource_GetText(LEVEL_CALAMARI), PlayerProfiles[i].Save.Date);
                    } else {
                        strcpy(text, TextResource_GetText(0));
                    }
                    CapitalizeWords(text);
                    /* note: expline is not tested here; obj_ObjectSetVal reports a NULL */
                    obj_ObjectSetVal(expline, TEXT_SETVAL_source_text, (int)text, 0, 0, 0);
                }
            }
        } else {
            found = true;
        }
        strcpy(LastExplanationObject, name);
    } else {
        strcpy(LastExplanationObject, "");
    }

    if (!found) {
        expline = obj_ObjectFind("expline");
        if (expline != NULL) {
            obj_ObjectSetVal(expline, TEXT_SETVAL_source_text, (int)"", 0, 0, 0);
        }
    }
    return 0;
}

/* Lower-cases the letters A to Z of text in place, but for the first of them in each word, so that a line
   in capitals reads as words. Only a space starts a new word. */
void __cdecl CapitalizeWords(char *text)
{
    bool word_start = true;

    while (*text != '\0') {
        if (*text == ' ') {
            word_start = true;
        } else if (*text >= 'A' && *text <= 'Z') {
            if (word_start) {
                word_start = false;
            } else {
                *text += 'a' - 'A';
            }
        }
        text++;
    }
}

/* Script native: turns the explanation line on, or off for 0; while it is off, UpdateExplanationLine leaves
   the line on the screen as it is. Returns 0. */
int __cdecl EnableExplanationLine(int state)
{
    ExplanationLineEnabled = state;
    return 0;
}

/* Script native: has the Fett front end leave for the credits. Returns 0. */
int __cdecl GotoCredits(void)
{
    Next_N64 = FRONTEND_SCREEN_CREDITS;
    GamePaused = false;
    LeaveFett = true;
    return 0;
}

/* Script native: has the Fett front end leave for the biographies. Returns 0. */
int __cdecl GotoBiographies(void)
{
    Next_N64 = FRONTEND_SCREEN_BIOS;
    GamePaused = false;
    LeaveFett = true;
    return 0;
}

/* Script native: has the Fett front end leave for the high scores, or for the showroom while the concert
   hall's or the movies' cheat is on. Returns 0. */
int __cdecl GotoHighScores(void)
{
    Next_N64 = FRONTEND_SCREEN_HISCORES;
    GamePaused = false;
    LeaveFett = true;
    if ((current_game.Cheats[0] & CHEAT_CONCERT_HALL) != 0 || (current_game.Cheats[0] & CHEAT_AT_THE_MOVIES) != 0) {
        Next_N64 = FRONTEND_SCREEN_SHOWROOM;
    }
    return 0;
}
