#include "rs3d_decls.h"

/* cheats.c: the passcodes. The codes themselves do not stand here, only the CRC-32 of the ten characters of
   each; a code whose CRC is in cheats_code_crcs switches that cheat's bit in current_game.Cheats on or off.
   The passcode menu of the title screen and the player profiles hand the codes in. Only the few cheats of
   cheats_saved_list are kept from one session to the next. */

/* from the program's own ScriptConstants */
#ifndef MAX_NUM_CHEATS
#define MAX_NUM_CHEATS 35
#endif
#ifndef MAX_CHEAT_STRLEN
#define MAX_CHEAT_STRLEN 10 /* the characters of a code that count */
#endif

/* Looks the first ten characters of code up among the cheats' CRCs. A match turns the cheat on
   (mode 0) or off (mode 1; any other mode leaves it). Cheats 7 to 18 choose the head in the title's
   logo, so only one of them stays on. *saved tells whether the cheat is kept across sessions. Returns
   1 when the cheat is now on, 2 when it is now off, 0 when no cheat matched or it is cheat 4. */
byte __cdecl cheats_ApplyCode(char *code, byte mode, bool *saved)
{
    bool now_on = false;
    bool found = false;
    uint *table = cheats_CreateCodeTable();
    uint crc = cheats_CalcCodeCrc(table, code, MAX_CHEAT_STRLEN);
    byte cheat;
    byte i;
    byte result;

    for (cheat = 0; cheat < MAX_NUM_CHEATS; cheat++) {
        bool matches = cheats_code_crcs[cheat] == crc;
        if (matches == true) {
            switch (mode) {
            case 0:
                current_game.Cheats[cheat >> 5] |= 1u << (cheat & 31);
                break;
            case 1:
                current_game.Cheats[cheat >> 5] &= ~(1u << (cheat & 31));
                break;
            }
            now_on = (current_game.Cheats[cheat >> 5] & (1u << (cheat & 31))) != 0;
            found = true;
            if ((current_game.Cheats[cheat >> 5] & (1u << (cheat & 31))) != 0 && cheat >= 7 && cheat <= 18) {
                for (i = 7; i <= 18; i++) {
                    current_game.Cheats[i >> 5] &= ~(1u << (i & 31));
                }
                current_game.Cheats[cheat >> 5] |= 1u << (cheat & 31);
            }
            break;
        }
    }
    gsys_free(table);

    *saved = false;
    if (found && cheats_IsSaved(cheat)) {
        *saved = true;
    }
    if (found && cheat == 4) {
        found = false;
    }
    result = found ? (now_on ? 1 : 2) : 0;
    return result;
}

/* Front-end script native: returns how many of the 35 cheats are on. */
int __cdecl GetNumCheats(void)
{
    int count = 0;
    int i;

    for (i = 0; i < MAX_NUM_CHEATS; i++) {
        if ((current_game.Cheats[i >> 5] & (1u << (i & 31))) != 0) {
            count++;
        }
    }
    return count;
}

/* Returns the id of the cheat whose CRC the first ten characters of code have, or 35 when none has. */
byte __cdecl cheats_FindCode(char *code)
{
    uint *table = cheats_CreateCodeTable();
    uint crc = cheats_CalcCodeCrc(table, code, MAX_CHEAT_STRLEN);
    int cheat;

    for (cheat = 0; cheat < MAX_NUM_CHEATS; cheat++) {
        if (cheats_code_crcs[cheat] == crc) {
            break;
        }
    }
    gsys_free(table);
    return (byte)cheat;
}

/* Returns the CRC-32 of the first length characters of code, from the start value 0xFAC5FAC5 and
   with no final inversion. */
uint __cdecl cheats_CalcCodeCrc(uint *table, char *code, uint length)
{
    uint crc = 0xfac5fac5;
    uint i;

    for (i = 0; i < length; i++) {
        crc = table[(crc ^ (uint)code[i]) & 0xff] ^ (crc >> 8);
    }
    return crc;
}

/* Allocates and fills the 256-entry CRC-32 table (reflected polynomial 0xEDB88320). */
uint * __cdecl cheats_CreateCodeTable(void)
{
    uint *code_table = gsys_malloc(256 * sizeof(uint), 0);
    uint i;
    uint bit;
    uint entry;

    if (code_table == NULL) {
        _assert("code_table != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\cheats.c", 278);
    }
    for (i = 0; i < 256; i++) {
        entry = i;
        for (bit = 0; bit < 8; bit++) {
            if ((entry & 1) != 0) {
                entry = (entry >> 1) ^ 0xedb88320;
            } else {
                entry >>= 1;
            }
        }
        code_table[i] = entry;
    }
    return code_table;
}

/* True for the cheats the game keeps across sessions, those in the list that 0xFF ends. */
bool __cdecl cheats_IsSaved(byte cheat)
{
    byte i = 0;

    for (;;) {
        if (cheats_saved_list[i] == 0xff) {
            return false;
        }
        if (cheats_saved_list[i] == cheat) {
            return true;
        }
        i++;
    }
}
