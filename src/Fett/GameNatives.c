#include "rs3d_decls.h"

/* GameNatives: the script natives by which the front end's scripts reach the game: each calls the slot of
   its name in the GAME service, app_game, which the game registers. Starting and pausing the game and the
   settings and player data of GetGameData and SetGameData go through here; the game's own functions for the
   saved games and the high scores do nothing and return 0. StartGame and PauseGame leave their script
   argument unread and always return 1; the others return what the slot returns. */

/* Script native: hands its one argument to the GAME module's GetSavedGames slot and returns what that returns. */
int __cdecl GetSavedGames(void *p1)
{
    return app_game->GetSavedGames(p1);
}

/* Script native: hands its three arguments to the GAME module's SetSavedGame slot and returns what that returns. */
int __cdecl SetSavedGame(int p1, int p2, int p3)
{
    return app_game->SetSavedGame(p1, p2, p3);
}

/* Script native: hands its one argument to the GAME module's GetHighScores slot and returns what that returns. */
int __cdecl GetHighScores(void *p1)
{
    return app_game->GetHighScores(p1);
}

/* Script native: hands its four arguments to the GAME module's SetHighScore slot and returns what that returns. */
int __cdecl SetHighScore(int p1, int p2, int p3, int p4)
{
    /* note: the native table's entry for it (flag 4) makes the interpreter keep only the low 16 bits of the result,
       sign-extended; this function itself returns the slot's whole value. Whether the original declared the return
       short, which the flag suggests and this function's code cannot show, is open. */
    return app_game->SetHighScore(p1, p2, p3, p4);
}

/* Script native: calls the GAME module's StartGame slot and returns 1; its one script argument is unread. */
int __cdecl StartGame(int unused1)
{
    app_game->StartGame();
    return 1;
}

/* Script native: calls the GAME module's PauseGame slot and returns 1; its one script argument is unread. */
int __cdecl PauseGame(int unused1)
{
    app_game->PauseGame();
    return 1;
}

/* Script native: forwards its five arguments to the GAME service table's GetGameData slot and returns what it returns. */
int __cdecl GetGameData(int kind, int p2, int p3, int p4, void *dst)
{
    return app_game->GetGameData(kind, p2, p3, p4, dst);
}

/* Script native: forwards its five arguments to the GAME service table's SetGameData slot and returns what it returns. */
int __cdecl SetGameData(int kind, int p2, int p3, int p4, int value)
{
    return app_game->SetGameData(kind, p2, p3, p4, value);
}
