#include "rs3d_decls.h"

/* title.c: the game's own menus and the screens that go with them: the tally after a mission, which also
   enters the result in the player's progress, the credits, the legal notice and the showroom with its craft
   show, its concert hall and the way to the movies, which game_start_part2 plays. main_frontend_Run runs
   each as a screen of the front end, through title_RunMenu, title_RunTally, title_RunCredits, title_RunLegal
   and title_RunShowroom, each of which sets its screen up, loops over the frames and returns when it is
   over. The player starts from the Fett front end and not from the main menu here; that front end leads here
   for the high scores, the biographies, the credits and the showroom. The screens share the view View and
   the layer pool LayerPool; a menu is a title_menu record, which title_SetupMenuData fills by the menu's
   number. */

#ifndef TITLE_C_FILE
#define TITLE_C_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c"
#endif

/* title_RunMenu's flags */
#ifndef TITLE_FLAG_TIMEOUT
#define TITLE_FLAG_TIMEOUT 0x1 /* 30 seconds in plain menus choose language 0 and go back */
#endif
#ifndef TITLE_FLAG_LEAVE
#define TITLE_FLAG_LEAVE 0x2 /* the next change of menus ends the loop, but not one to MENU_ERASE_SCORES */
#endif
#ifndef TITLE_FLAG_HISCORES
#define TITLE_FLAG_HISCORES 0x4 /* starts with the high scores */
#endif
#ifndef TITLE_FLAG_CHOOSE_LANGUAGE
#define TITLE_FLAG_CHOOSE_LANGUAGE 0x8 /* starts with the languages, and cancel does not leave a menu */
#endif
#ifndef TITLE_FLAG_BIOS
#define TITLE_FLAG_BIOS 0x10 /* starts with the biographies, and leaving them ends the loop */
#endif

/* title_menu.Id, title_menu.Back and the argument of an entry that opens a menu */
#ifndef MENU_MAIN
#define MENU_MAIN 0
#endif
#ifndef MENU_SELECT_GAME
#define MENU_SELECT_GAME 1
#endif
#ifndef MENU_HIGH_SCORES
#define MENU_HIGH_SCORES 4
#endif
#ifndef MENU_CONTROLS
#define MENU_CONTROLS 5
#endif
#ifndef MENU_PASSCODE
#define MENU_PASSCODE 7
#endif
#ifndef MENU_BIOGRAPHY
#define MENU_BIOGRAPHY 8
#endif
#ifndef MENU_LANGUAGE
#define MENU_LANGUAGE 9
#endif
#ifndef MENU_ERASE_SCORES
#define MENU_ERASE_SCORES 10
#endif

/* what title_RunMenu does each frame */
#ifndef TITLE_STATE_MENU
#define TITLE_STATE_MENU 0
#endif
#ifndef TITLE_STATE_LEAVE_MENU
#define TITLE_STATE_LEAVE_MENU 1
#endif
#ifndef TITLE_STATE_SWAP
#define TITLE_STATE_SWAP 2
#endif
#ifndef TITLE_STATE_FADE_OUT
#define TITLE_STATE_FADE_OUT 3
#endif
#ifndef TITLE_STATE_CONTROLS
#define TITLE_STATE_CONTROLS 4
#endif
#ifndef TITLE_STATE_BIOS
#define TITLE_STATE_BIOS 5
#endif
#ifndef TITLE_STATE_SELECT_GAME
#define TITLE_STATE_SELECT_GAME 6
#endif
#ifndef TITLE_STATE_ENTER_NAME
#define TITLE_STATE_ENTER_NAME 7
#endif
#ifndef TITLE_STATE_CONFIRM_NAME
#define TITLE_STATE_CONFIRM_NAME 8
#endif
#ifndef TITLE_STATE_RESET_SELECT
#define TITLE_STATE_RESET_SELECT 9
#endif
#ifndef TITLE_STATE_LEAVE_SELECT
#define TITLE_STATE_LEAVE_SELECT 10
#endif
#ifndef TITLE_STATE_ERASE_GAME
#define TITLE_STATE_ERASE_GAME 11
#endif
#ifndef TITLE_STATE_EMPTY_SLOT
#define TITLE_STATE_EMPTY_SLOT 12
#endif
#ifndef TITLE_STATE_PASSCODE
#define TITLE_STATE_PASSCODE 13
#endif
#ifndef TITLE_STATE_PASSCODE_LEAVE
#define TITLE_STATE_PASSCODE_LEAVE 14
#endif
#ifndef TITLE_STATE_HISCORES
#define TITLE_STATE_HISCORES 15
#endif
#ifndef TITLE_STATE_CONFIRM_RESET
#define TITLE_STATE_CONFIRM_RESET 16
#endif
#ifndef TITLE_STATE_VOLUME
#define TITLE_STATE_VOLUME 17
#endif
#ifndef TITLE_STATE_STAY
#define TITLE_STATE_STAY 0xffff /* title_UpdateEraseGame: no answer yet */
#endif

/* title_menu.Action */
#ifndef MENU_ACTION_NONE
#define MENU_ACTION_NONE 0
#endif
#ifndef MENU_ACTION_OPEN_MENU
#define MENU_ACTION_OPEN_MENU 1
#endif
#ifndef MENU_ACTION_FADE_OUT
#define MENU_ACTION_FADE_OUT 2
#endif
#ifndef MENU_ACTION_PLAY_SLOT
#define MENU_ACTION_PLAY_SLOT 3
#endif
#ifndef MENU_ACTION_TOGGLE_OPTION
#define MENU_ACTION_TOGGLE_OPTION 5
#endif
#ifndef MENU_ACTION_LEAVE_BIO
#define MENU_ACTION_LEAVE_BIO 6
#endif
#ifndef MENU_ACTION_PREV_BIO
#define MENU_ACTION_PREV_BIO 7
#endif
#ifndef MENU_ACTION_NEXT_BIO
#define MENU_ACTION_NEXT_BIO 8
#endif
#ifndef MENU_ACTION_ERASE_GAME
#define MENU_ACTION_ERASE_GAME 9
#endif
#ifndef MENU_ACTION_NEW_GAME_YES
#define MENU_ACTION_NEW_GAME_YES 11
#endif
#ifndef MENU_ACTION_NEW_GAME_NO
#define MENU_ACTION_NEW_GAME_NO 12
#endif
#ifndef MENU_ACTION_ERASE_PROMPT
#define MENU_ACTION_ERASE_PROMPT 13 /* the slot's name while a game is being erased: not selectable */
#endif
#ifndef MENU_ACTION_RESET_OPTIONS
#define MENU_ACTION_RESET_OPTIONS 14
#endif
#ifndef MENU_ACTION_RESET_AUDIO
#define MENU_ACTION_RESET_AUDIO 15
#endif
#ifndef MENU_ACTION_RESET_YES
#define MENU_ACTION_RESET_YES 16
#endif
#ifndef MENU_ACTION_RESET_NO
#define MENU_ACTION_RESET_NO 17
#endif
#ifndef MENU_ACTION_ENTER_PASSCODE
#define MENU_ACTION_ENTER_PASSCODE 18
#endif
#ifndef MENU_ACTION_LEAVE_PASSCODE
#define MENU_ACTION_LEAVE_PASSCODE 19
#endif
#ifndef MENU_ACTION_EDIT_PASSCODE
#define MENU_ACTION_EDIT_PASSCODE 20
#endif
#ifndef MENU_ACTION_MUSIC_VOLUME
#define MENU_ACTION_MUSIC_VOLUME 21
#endif
#ifndef MENU_ACTION_EFFECTS_VOLUME
#define MENU_ACTION_EFFECTS_VOLUME 22
#endif
#ifndef MENU_ACTION_SPEECH_VOLUME
#define MENU_ACTION_SPEECH_VOLUME 23
#endif
#ifndef MENU_ACTION_SET_LANGUAGE
#define MENU_ACTION_SET_LANGUAGE 24
#endif
#ifndef MENU_ACTION_BACK
#define MENU_ACTION_BACK 25
#endif
#ifndef MENU_ACTION_SHOWROOM
#define MENU_ACTION_SHOWROOM 26
#endif
#ifndef MENU_ACTION_ERASE_SCORES
#define MENU_ACTION_ERASE_SCORES 27
#endif

#ifndef MENU_FONT
#define MENU_FONT 5
#endif
#ifndef MENU_LAYER_ENTRY_SHADOW
#define MENU_LAYER_ENTRY_SHADOW 8 /* the shadow of the selected entry; the entries have the layers below */
#endif
#ifndef MENU_LAYER_TITLE
#define MENU_LAYER_TITLE 9
#endif
#ifndef MENU_LAYER_TITLE_SHADOW
#define MENU_LAYER_TITLE_SHADOW 10
#endif
#ifndef SCREEN_WIDTH
#define SCREEN_WIDTH 640
#endif
#ifndef SCREEN_LEFT
#define SCREEN_LEFT (-320) /* the x of a text as wide as the screen */
#endif
#ifndef MENU_ALPHA
#define MENU_ALPHA 254 /* a text's, faded in */
#endif
#ifndef MENU_LINE_HEIGHT
#define MENU_LINE_HEIGHT 36
#endif
#ifndef MENU_SHADOW_ALPHA
#define MENU_SHADOW_ALPHA 85
#endif
#ifndef TEXT_FONT
#define TEXT_FONT 8
#endif

#ifndef TEXT_SELECT_GAME
#define TEXT_SELECT_GAME 168
#endif
#ifndef TEXT_ERASE_GAME
#define TEXT_ERASE_GAME 169
#endif
#ifndef TEXT_ENTER_NAME
#define TEXT_ENTER_NAME 171
#endif
#ifndef TEXT_BIO_QUIT
#define TEXT_BIO_QUIT 173 /* "PRESS ESC TO EXIT" */
#endif
#ifndef TEXT_VOLUME_MIN
#define TEXT_VOLUME_MIN 186 /* "OFF" */
#endif
#ifndef TEXT_VOLUME_MAX
#define TEXT_VOLUME_MAX 187
#endif

#ifndef BUTTONS_ACCEPT
#define BUTTONS_ACCEPT 0x9000
#endif
#ifndef BUTTON_CANCEL
#define BUTTON_CANCEL 0x4000
#endif
#ifndef BUTTONS_LEFT
#define BUTTONS_LEFT 0x800200
#endif
#ifndef BUTTONS_RIGHT
#define BUTTONS_RIGHT 0x400100
#endif
#ifndef BUTTONS_UP
#define BUTTONS_UP 0x200800
#endif
#ifndef BUTTONS_DOWN
#define BUTTONS_DOWN 0x100400
#endif

#ifndef FX_HANGAR_MOVE
#define FX_HANGAR_MOVE 0x17
#endif
#ifndef FX_HANGAR_ACCEPT
#define FX_HANGAR_ACCEPT 0x18
#endif
#ifndef FX_HANGAR_REFUSE
#define FX_HANGAR_REFUSE 0x19
#endif
#ifndef FX_DEVICE_OFF
#define FX_DEVICE_OFF 0x7c
#endif
#ifndef FX_TITLE_TURN
#define FX_TITLE_TURN 0x7b
#endif
#ifndef FX_T16_LASER
#define FX_T16_LASER 0x31 /* the T-16's laser; here a letter is added to the pilot's name */
#endif
#ifndef FX_SPEEDER_HARPOON
#define FX_SPEEDER_HARPOON 0x6a /* the speeder's harpoon; here another value of a menu's entry */
#endif
#ifndef FX_MENU_BACK
#define FX_MENU_BACK 0x6d
#endif
#ifndef SND_PAN_CENTER
#define SND_PAN_CENTER 0x40
#endif
#ifndef SND_SEQVOL_CONTINUE
#define SND_SEQVOL_CONTINUE 0
#endif
#ifndef SND_SEQVOL_STOP
#define SND_SEQVOL_STOP 1
#endif
#ifndef SOUND_GROUP_TITLE
#define SOUND_GROUP_TITLE 1
#endif
#ifndef SONG_ROGUETITLE
#define SONG_ROGUETITLE 1 /* a name of song_names; the title's and its menus' song */
#endif
#ifndef MUSIC_VOLUME
#define MUSIC_VOLUME 0
#endif
#ifndef EFFECTS_VOLUME
#define EFFECTS_VOLUME 1
#endif
#ifndef VOICE_VOLUME
#define VOICE_VOLUME 2
#endif
#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif

#ifndef HAL_FORMAT_RGB16
#define HAL_FORMAT_RGB16 0x2
#endif
#ifndef LAYER_TRANSLUCENT
#define LAYER_TRANSLUCENT 0x1
#endif
#ifndef LAYER_COLORED
#define LAYER_COLORED 0x2
#endif
#ifndef LAYER_POINT_SAMPLED
#define LAYER_POINT_SAMPLED 0x20
#endif
#ifndef FONTS_FORMAT_LEFT
#define FONTS_FORMAT_LEFT 0x1
#endif
#ifndef FONTS_FORMAT_CENTER
#define FONTS_FORMAT_CENTER 0x2
#endif
#ifndef FONTS_FORMAT_WRAP
#define FONTS_FORMAT_WRAP 0x4
#endif
#ifndef FONTS_FORMAT_INDENT
#define FONTS_FORMAT_INDENT 0x8
#endif

#ifndef GAME_FLAG_NO_SUBTITLES
#define GAME_FLAG_NO_SUBTITLES 0x10
#endif
#ifndef GAME_FLAG_MONO
#define GAME_FLAG_MONO 0x80
#endif
#ifndef GAME_FLAG_SHOWROOM
#define GAME_FLAG_SHOWROOM 0x200 /* the front end goes on with the showroom */
#endif
#ifndef CHEAT_SHOWROOM
#define CHEAT_SHOWROOM 0x20
#endif
#ifndef CHEAT_CREDITS
#define CHEAT_CREDITS 0x200000
#endif

#ifndef HISCORES_SHOWN
#define HISCORES_SHOWN 2 /* title_hiscores.State: a page's entries are faded in */
#endif
#ifndef TITLE_NUM_SLOTS
#define TITLE_NUM_SLOTS 3
#endif
#ifndef SLOT_NAME_LENGTH
#define SLOT_NAME_LENGTH 3
#endif
#ifndef PASSCODE_LENGTH
#define PASSCODE_LENGTH 8
#endif
#ifndef NUM_MENU_BACKGROUNDS
#define NUM_MENU_BACKGROUNDS 7
#endif
#ifndef NUM_CONTROL_SETS
#define NUM_CONTROL_SETS 4
#endif
#ifndef GAME_FLAG_BIT_NO_SUBTITLES
#define GAME_FLAG_BIT_NO_SUBTITLES 4
#endif

/* The font of the menus' titles and entries, and its text layers. */
#ifndef MENU_LAYER_NEW_TITLE_SHADOW
#define MENU_LAYER_NEW_TITLE_SHADOW 12
#endif

/* The font of the high scores' columns, and of the subtitles outside the menus. */
#ifndef SUBTITLE_FONT
#define SUBTITLE_FONT 11
#endif

#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif

/* title_slot.State */
#ifndef SLOT_LOADING
#define SLOT_LOADING 0
#endif
#ifndef SLOT_FADING_OUT
#define SLOT_FADING_OUT 1
#endif
#ifndef SLOT_FADING_IN
#define SLOT_FADING_IN 2
#endif
#ifndef SLOT_IDLE
#define SLOT_IDLE 3
#endif
#ifndef SLOT_CHANGING_IMAGE
#define SLOT_CHANGING_IMAGE 4 /* fades out, then starts loading Image */
#endif

/* Text strings: the first of the pilot ranks' names, in the order of the ranks. */
#ifndef TEXT_RANK_NAMES
#define TEXT_RANK_NAMES 146
#endif

#ifndef MAX_LEVELS
#define MAX_LEVELS 19
#endif

#ifndef MEDAL_NONE
#define MEDAL_NONE 0
#endif
#ifndef MEDAL_BRONZE
#define MEDAL_BRONZE 1
#endif
#ifndef MEDAL_SILVER
#define MEDAL_SILVER 2
#endif
#ifndef MEDAL_GOLD
#define MEDAL_GOLD 3
#endif

#ifndef SND_MUSIC_VOLGROUPS
#define SND_MUSIC_VOLGROUPS 0xfd
#endif
#ifndef SND_FX_VOLGROUPS
#define SND_FX_VOLGROUPS 0xfe
#endif

#ifndef PI
#define PI 3.1415927f
#endif

#ifndef TITLE_MAX_ENTRIES
#define TITLE_MAX_ENTRIES 8
#endif

/* The menus title_SetupMenuData builds: title_menu.Id, .Back, and the EntryArg of MENU_ACTION_OPEN_MENU. */
#ifndef MENU_OPTIONS
#define MENU_OPTIONS 2
#endif
#ifndef MENU_SETTINGS
#define MENU_SETTINGS 3
#endif
#ifndef MENU_AUDIO
#define MENU_AUDIO 6
#endif
#ifndef MENU_SHOWROOM
#define MENU_SHOWROOM 11
#endif
#ifndef MENU_CONCERT_HALL
#define MENU_CONCERT_HALL 12
#endif
#ifndef MENU_AT_THE_MOVIES
#define MENU_AT_THE_MOVIES 13
#endif

/* What choosing an entry does: title_menu.Action, which title_RunMenu and title_RunShowroom act on. */
#ifndef MENU_ACTION_PREV_SONG
#define MENU_ACTION_PREV_SONG 28
#endif
#ifndef MENU_ACTION_NEXT_SONG
#define MENU_ACTION_NEXT_SONG 29
#endif
#ifndef MENU_ACTION_PLAY_SONG
#define MENU_ACTION_PLAY_SONG 30
#endif

/* Bits of game_state.Cheats[0]: each opens its part of the showroom. */
#ifndef CHEAT_CONCERT_HALL
#define CHEAT_CONCERT_HALL 0x80000
#endif
#ifndef CHEAT_AT_THE_MOVIES
#define CHEAT_AT_THE_MOVIES 0x100000
#endif

/* Text strings, named for the menus and entries they label. */
#ifndef TEXT_LANGUAGE_NAMES
#define TEXT_LANGUAGE_NAMES 122 /* the first of five */
#endif
#ifndef TEXT_START
#define TEXT_START 162 /* the main menu's entry for the select game menu */
#endif
#ifndef TEXT_OPTIONS
#define TEXT_OPTIONS 163
#endif
#ifndef TEXT_BACK
#define TEXT_BACK 164
#endif
#ifndef TEXT_ERASE
#define TEXT_ERASE 170 /* put before TEXT_HIGH_SCORES */
#endif
#ifndef TEXT_BIOGRAPHIES
#define TEXT_BIOGRAPHIES 172
#endif
#ifndef TEXT_HIGH_SCORES
#define TEXT_HIGH_SCORES 175
#endif
#ifndef TEXT_PASSCODE
#define TEXT_PASSCODE 176
#endif
#ifndef TEXT_GAME_SETTINGS
#define TEXT_GAME_SETTINGS 177
#endif
#ifndef TEXT_AUDIO
#define TEXT_AUDIO 178
#endif
#ifndef TEXT_LANGUAGE
#define TEXT_LANGUAGE 181
#endif
#ifndef TEXT_RESET
#define TEXT_RESET 182
#endif
#ifndef TEXT_MUSIC_VOLUME
#define TEXT_MUSIC_VOLUME 183
#endif
#ifndef TEXT_EFFECTS_VOLUME
#define TEXT_EFFECTS_VOLUME 184
#endif
#ifndef TEXT_SPEECH_VOLUME
#define TEXT_SPEECH_VOLUME 185
#endif
#ifndef TEXT_ENTER_PASSCODE
#define TEXT_ENTER_PASSCODE 188
#endif
#ifndef TEXT_YES
#define TEXT_YES 191
#endif
#ifndef TEXT_NO
#define TEXT_NO 192
#endif
#ifndef TEXT_SHOWROOM
#define TEXT_SHOWROOM 222
#endif
#ifndef TEXT_CONCERT_HALL
#define TEXT_CONCERT_HALL 223
#endif
#ifndef TEXT_MOVIES
#define TEXT_MOVIES 224
#endif

/* The entries of the select-game menu that become a question (title_menu.Entry). */
#ifndef CONFIRM_ENTRY_QUESTION
#define CONFIRM_ENTRY_QUESTION 2
#endif
#ifndef CONFIRM_ENTRY_YES
#define CONFIRM_ENTRY_YES 3
#endif
#ifndef CONFIRM_ENTRY_NO
#define CONFIRM_ENTRY_NO 4
#endif

#ifndef MENU_LAYER_NEW_TITLE
#define MENU_LAYER_NEW_TITLE 11 /* the title that fades in */
#endif

#ifndef MENU_SHADOW_OFFSET
#define MENU_SHADOW_OFFSET 5 /* right of and below the text */
#endif

#ifndef TEXT_ARE_YOU_SURE
#define TEXT_ARE_YOU_SURE 189
#endif

/* title_swap.Dir */
#ifndef SWAP_RIGHTWARD
#define SWAP_RIGHTWARD 0
#endif
#ifndef SWAP_LEFTWARD
#define SWAP_LEFTWARD 1
#endif
#ifndef SWAP_NO_COLUMN
#define SWAP_NO_COLUMN 0xcdcd /* title_swap.LastColumn before the first column */
#endif
#ifndef SWAP_STRIP_COLUMNS
#define SWAP_STRIP_COLUMNS 3
#endif
#ifndef TITLE_MAX_POLYGON_TILES
#define TITLE_MAX_POLYGON_TILES 48
#endif

#ifndef HAL_UV_ONE
#define HAL_UV_ONE 0x1000
#endif
#ifndef HAL_MESH_FLOAT_VERTICES
#define HAL_MESH_FLOAT_VERTICES 0x1
#endif
#ifndef HAL_MESH_NO_DEPTH_WRITE
#define HAL_MESH_NO_DEPTH_WRITE 0x20000
#endif
#ifndef HAL_MESH_NO_DEPTH_TEST
#define HAL_MESH_NO_DEPTH_TEST 0x40000
#endif
#ifndef HAL_FACE_TRANSPARENT
#define HAL_FACE_TRANSPARENT 0x2
#endif
#ifndef HAL_FACE_TEXTURED
#define HAL_FACE_TEXTURED 0x4
#endif
#ifndef HAL_FACE_QUAD
#define HAL_FACE_QUAD 0x8
#endif
#ifndef HAL_FACE_VERTEX_COLORS
#define HAL_FACE_VERTEX_COLORS 0x10
#endif
#ifndef HAL_FACE_DOUBLE_SIDED
#define HAL_FACE_DOUBLE_SIDED 0x80
#endif
#ifndef TRAIL_QUAD_MODE
#define TRAIL_QUAD_MODE 0xd0c9005 /* hal_quad_gouraud in dwords: 13 long, verts at 3, colors at 9, uv at 5 */
#endif

/* The letters of the ring, in the order of LetterChars */
#ifndef TITLE_NUM_LETTERS
#define TITLE_NUM_LETTERS 29
#endif
#ifndef TITLE_NO_LETTER
#define TITLE_NO_LETTER 0xff /* title_letters.Current where no letter has to be set back to its size */
#endif

/* hal_quad_gouraud.mode of a title_letter_quad, in dwords: 14 long, verts at 3, colors at 9, the normal at 13, uv at 5 */
#ifndef LETTER_QUAD_MODE
#define LETTER_QUAD_MODE 0xe0c9345
#endif

#ifndef HAL_FACE_LIT
#define HAL_FACE_LIT 0x40
#endif

#ifndef HAL_MESH_FLOAT_NORMALS
#define HAL_MESH_FLOAT_NORMALS 0x2
#endif
#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8
#endif

/* Either of these two makes hal_DrawMesh compile a cached mesh again */
#ifndef HAL_MESH_DYNAMIC
#define HAL_MESH_DYNAMIC 0x20
#endif
#ifndef HAL_MESH_MOVED
#define HAL_MESH_MOVED 0x40 /* set where the vertices are written */
#endif
#ifndef HAL_MESH_UNLIT
#define HAL_MESH_UNLIT 0x100000
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22
#endif

#ifndef FX_LETTER_STEP
#define FX_LETTER_STEP 0x7a /* another letter came to the front */
#endif

#ifndef FX_YACHT_DISABLED
#define FX_YACHT_DISABLED 0x44 /* a yacht disabled by ion shots; here the tally and the showroom fade out */
#endif
#ifndef FX_SCND_REFUSE
#define FX_SCND_REFUSE 0x67
#endif

/* the text strings used here */
#ifndef TEXT_REALLY_SURE
#define TEXT_REALLY_SURE 190 /* the erase prompt's second question */
#endif
#ifndef TEXT_NO_CONTROLLER
#define TEXT_NO_CONTROLLER 193
#endif
#ifndef TEXT_FIRST_SUFFIX
#define TEXT_FIRST_SUFFIX 194 /* put behind the first place's number; then the second's, third's, others' */
#endif

/* the font of the credits and of the legal screen */
#ifndef CREDITS_FONT
#define CREDITS_FONT 9
#endif

/* EraseState */
#ifndef ERASE_FADE_OUT
#define ERASE_FADE_OUT 0
#endif
#ifndef ERASE_FADE_IN
#define ERASE_FADE_IN 1
#endif
#ifndef ERASE_ASK
#define ERASE_ASK 2
#endif

/* title_hiscores.State */
#ifndef HISCORES_PRINT
#define HISCORES_PRINT 0
#endif
#ifndef HISCORES_FADE_IN
#define HISCORES_FADE_IN 1
#endif
#ifndef HISCORES_FADE_OUT
#define HISCORES_FADE_OUT 3
#endif

#ifndef HISCORES_PER_PAGE
#define HISCORES_PER_PAGE 5
#endif
#ifndef HISCORES_PAGE_TIME
#define HISCORES_PAGE_TIME 10.0f /* seconds until the next page comes by itself */
#endif
#ifndef NUM_HIGH_SCORES
#define NUM_HIGH_SCORES 10
#endif
#ifndef NUM_RANKS
#define NUM_RANKS 16
#endif

/* the tally screen's modes, sounds and states */
#ifndef TALLY_MODE_COMPLETE
#define TALLY_MODE_COMPLETE 0
#endif
#ifndef TALLY_MODE_GAME_OVER
#define TALLY_MODE_GAME_OVER 3
#endif
#ifndef NUM_TALLY_MODES
#define NUM_TALLY_MODES 4
#endif
#ifndef SOUND_GROUP_TALLY_WAIT
#define SOUND_GROUP_TALLY_WAIT 0xc
#endif
#ifndef SOUND_GROUP_JINGLES
#define SOUND_GROUP_JINGLES 0x1d
#endif
#ifndef SONG_C2L5_THEME
#define SONG_C2L5_THEME 0x1c /* a name of song_names; the tally's song once its mode's own has ended */
#endif
#ifndef SONG_JINGLE01
#define SONG_JINGLE01 0x35 /* the song names of the jingles are in song_names */
#endif
#ifndef SONG_JINGLE02
#define SONG_JINGLE02 0x36
#endif
#ifndef SONG_JINGLE03
#define SONG_JINGLE03 0x37
#endif
#ifndef TALLY_FADE_HEADING
#define TALLY_FADE_HEADING 0
#endif
#ifndef TALLY_SHOW_HEADING
#define TALLY_SHOW_HEADING 1
#endif
#ifndef TALLY_FADE_TEXTS
#define TALLY_FADE_TEXTS 2
#endif
#ifndef TALLY_SHOW_TEXTS
#define TALLY_SHOW_TEXTS 3
#endif
#ifndef TALLY_LEAVE
#define TALLY_LEAVE 5
#endif

/* hal_mesh.format */
#ifndef OBJECT_ANY_MATERIAL
#define OBJECT_ANY_MATERIAL 0xffff
#endif

#ifndef LEVEL_BRONZE_BONUS
#define LEVEL_BRONZE_BONUS 16
#endif

/* current_game.Language, after the suffix of the images in that language */
#ifndef LANGUAGE_GERMAN
#define LANGUAGE_GERMAN 1
#endif
#ifndef LANGUAGE_FRENCH
#define LANGUAGE_FRENCH 2
#endif
#ifndef LANGUAGE_ITALIAN
#define LANGUAGE_ITALIAN 3
#endif
#ifndef LANGUAGE_SPANISH
#define LANGUAGE_SPANISH 4
#endif

/* Text strings; the level's name is the string of the level's own number. */
#ifndef TEXT_MEDAL_NAMES
#define TEXT_MEDAL_NAMES 87 /* the first of the medals' names, in the order of the medals */
#endif
#ifndef TEXT_NEXT_MEDAL
#define TEXT_NEXT_MEDAL 198 /* takes the medal's name */
#endif
#ifndef TEXT_STATS_TITLES
#define TEXT_STATS_TITLES 199
#endif
#ifndef TEXT_BRONZE_BONUS_TITLES
#define TEXT_BRONZE_BONUS_TITLES 200
#endif

#ifndef CREDITS_HEIGHT
#define CREDITS_HEIGHT 300
#endif

/* The text layers of CREDITS_FONT, the font all credits are printed in. */
#ifndef CREDITS_FONT_LAYERS
#define CREDITS_FONT_LAYERS 18
#endif
#ifndef CREDIT_NUM_LAYERS
#define CREDIT_NUM_LAYERS 16 /* those the credits print on */
#endif
#ifndef CREDIT_NUM_COLUMNS
#define CREDIT_NUM_COLUMNS 2 /* layers 0 and 1 show Left and Right, the ones after them Mid */
#endif
#ifndef CREDIT_NO_LAYER
#define CREDIT_NO_LAYER 0xffffffff
#endif
#ifndef CREDIT_COLUMN_SIZE
#define CREDIT_COLUMN_SIZE 4096
#endif
#ifndef CREDIT_LINE_SIZE
#define CREDIT_LINE_SIZE 128
#endif

/* The scrolling columns are laid out from this far above the screen's centre to this far below it. */
#ifndef CREDITS_WINDOW
#define CREDITS_WINDOW 170.0f
#endif

/* title_credits.State */
#ifndef CREDITS_NEXT_PAGE
#define CREDITS_NEXT_PAGE 0
#endif
#ifndef CREDITS_FADE_IN
#define CREDITS_FADE_IN 1
#endif
#ifndef CREDITS_HOLD
#define CREDITS_HOLD 2
#endif
#ifndef CREDITS_FADE_OUT
#define CREDITS_FADE_OUT 3
#endif
#ifndef CREDITS_SCROLL
#define CREDITS_SCROLL 4
#endif

/* title_credits.Mode, the digit of the script's "#m:" */
#ifndef CREDITS_MODE_PAGES
#define CREDITS_MODE_PAGES 0
#endif
#ifndef CREDITS_MODE_COLUMNS
#define CREDITS_MODE_COLUMNS 1
#endif

#ifndef FONTS_FORMAT_RIGHT
#define FONTS_FORMAT_RIGHT 0x10
#endif

#ifndef SOUND_GROUP_CREDITS
#define SOUND_GROUP_CREDITS 32
#endif
#ifndef SONG_CREDITS
#define SONG_CREDITS 94 /* "credits" in song_names */
#endif

/* hal_quad.mode: where the parts of a face lie, each counted in dwords from its start */
#ifndef HAL_FACE_MODE_UV
#define HAL_FACE_MODE_UV 0x3f
#endif
#ifndef HAL_FACE_MODE_NORMALS
#define HAL_FACE_MODE_NORMALS 0xfc0
#endif
#ifndef HAL_FACE_MODE_VERTICES
#define HAL_FACE_MODE_VERTICES 0xfc0000
#endif
#ifndef HAL_FACE_MODE_SIZE
#define HAL_FACE_MODE_SIZE 0x3f000000
#endif

#ifndef VERTEX_SCALE
#define VERTEX_SCALE 256.0f
#endif
#ifndef TEXCOORD_ONE
#define TEXCOORD_ONE 4096.0f
#endif

/* The entries of RefNormals and RefTags; a power of two. */
#ifndef REF_CACHE_SIZE
#define REF_CACHE_SIZE 64
#endif
#ifndef CHEAT_PLAY_ATST
#define CHEAT_PLAY_ATST 0x8000 /* current_game.Cheats[0]: the player walks in an AT-ST */
#endif

/* Runs the front end's menus with their screens (save games, options, controls, volumes, biographies,
   high scores, passcode, languages) until one of them ends the loop, then takes the screen down and
   waits for silence. player is the controller that is read and whose options are switched. flags are
   TITLE_FLAG_ bits: the loop starts with the main menu unless one of them says another, and any of
   them has it start before one of the seven menu pictures, by chance, instead of the title's.
   The choices are left in current_game. */
void __cdecl title_RunMenu(uchar player, uchar flags)
{
    char name[64];
    uchar saved_color[4];
    uchar blend_color[4];
    byte load_id;
    byte bio_load_id;
    title_menu *menu;
    title_menu *saved_menu;
    title_hiscores *h_state;
    title_swap *swap;
    void *buttons;
    layer *curr_layer;
    layer *slot_layer;
    hal_node *swap_node;
    high_score *table;
    uchar *volumes;
    uint state;
    uint i;
    ushort layer_num;
    ushort first_layer;
    ushort slot;
    ushort option;
    ushort next_state;
    uchar next_menu;
    uchar back_idx;
    uchar old_sel;
    uchar letter;
    uchar name_len;
    uchar name_step;
    uchar code_len;
    uchar cancel_step;
    uchar bio_state;
    uchar bio_action;
    uchar confirm_kind;
    uchar confirm_step;
    uchar confirm_entry;
    uchar slider_step;
    bool slider_moves;
    uchar volume_idx;
    uchar heard_fx_vol;
    uchar heard_speech_vol;
    uchar kept_mono;
    bool start_game;
    bool existing_game;
    bool bio_quit;
    bool done;
    bool ctrl_relabelled;
    bool bg_lit;
    bool hs_erase;
    bool leave_pending;
    float dt;
    float fade;
    float prev_fade;
    float bg_fade;
    float ctrl_fade;
    float ctrl_spin;
    float ctrl_spin_dir;
    float cancel_fade;
    float confirm_fade;
    float slider_fade;
    float letters_fade;
    float slot_fade;
    float bio_fade;
    float menu_time_left;
    float logo_time;
    float slider_y;
    float half_fade;

    start_game = false;
    bio_quit = false;
    done = false;
    existing_game = true;
    name_len = 0;
    cancel_step = 0;
    bio_state = 0;
    bio_action = MENU_ACTION_NONE;
    next_menu = MENU_MAIN;
    name_step = 2;
    code_len = 0;
    heard_fx_vol = 0;
    heard_speech_vol = 0;
    confirm_kind = 0;
    confirm_step = 0;
    slider_step = 0;
    volume_idx = 0;
    confirm_entry = 0;
    prev_fade = 0.0f;
    ctrl_fade = 0.0f;
    cancel_fade = 0.0f;
    confirm_fade = 0.0f;
    slider_fade = 0.0f;
    letters_fade = 0.0f;
    slot_fade = 0.0f;
    bio_fade = 0.0f;
    saved_menu = NULL;
    h_state = NULL;

    title_InitScreen();
    title_InitMenuSound();
    title_InitSlots();
    LetterRing = title_CreateLetters();
    title_CreateSlider(LayerPool, 15);
    swap = title_CreateSwap();
    buttons = title_CreateButtons();
    back_idx = rand() % NUM_MENU_BACKGROUNDS;

    NextBackground = backdrop_Create(HAL_FORMAT_RGB16, 64, 32, 0);
    BioImage = backdrop_CreateCompatible(NextBackground, 192, 160, 0, 0, 0);
    curr_layer = backdrop_GetLayer(BioImage);
    curr_layer->scale_x = 1.25f;
    layer_util_AddLayer(LayerPool, curr_layer, 20);
    backdrop_AddShadow(LayerPool, BioImage, 8.0f, 20);

    for (i = 0; i < TITLE_NUM_SLOTS; i++) {
        Slot[i].Backdrop = backdrop_CreateCompatible(NextBackground, 256, 160, 0, 256, 160);
        backdrop_AddShadow(LayerPool, Slot[i].Backdrop, 12.0f, 20);
        slot_layer = backdrop_GetLayer(Slot[i].Backdrop);
        slot_layer->flags |= LAYER_POINT_SAMPLED;
        layer_util_AddLayer(LayerPool, slot_layer, 20);
    }

    Hilite = backdrop_Load("hilite", 128, 32, true);
    layer_util_AddLayer(LayerPool, backdrop_GetLayer(Hilite), 45);

    strcpy(name, "title");
    if (flags != 0) {
        sprintf(name, "back%d", back_idx + 1);
    }
    Background = backdrop_LoadJpeg(name, HAL_FORMAT_RGB16, 64, 32, 0, game_thread_id);
    backdrop_SetPos(Background, SCREEN_LEFT, -240);
    title_InitLogo();

    if (flags != (TITLE_FLAG_TIMEOUT | TITLE_FLAG_LEAVE | TITLE_FLAG_CHOOSE_LANGUAGE)) {
        SongSeq = sndSeqPlay(SOUND_GROUP_TITLE, SONG_ROGUETITLE, audio_GetSongData(SONG_ROGUETITLE), NULL);
    }

    state = TITLE_STATE_MENU;
    menu = title_SetupMenuData(MENU_MAIN, player, flags);
    fade = 0.0f;
    ctrl_spin = 0.0f;
    ctrl_spin_dir = 0.0f;
    SlotSpin = 0.0f;
    SlotSpinDir = 0.0f;
    CurSlot = 0;
    SlotTurn = 0;
    ScreenTime = 0.0f;
    ctrl_relabelled = false;
    SlotTextAlpha = 1.0f;
    HiScoreFade = 0.0f;
    HiScoreFadeDir = 0.0f;
    menu_time_left = 30.0f;
    dt = 0.0f;
    logo_time = 23.2717f;
    KeepBackground = false;
    BioSwitching = false;
    SpeechOff = false;
    LettersFade = 0.0f;
    bg_fade = 0.0f;
    bg_lit = false;
    hs_erase = false;
    leave_pending = false;

    if (flags & TITLE_FLAG_HISCORES) {
        h_state = title_InitHiScores();
        HiScoreFade = 0.0f;
        HiScoreFadeDir = 1.0f;
        title_ClearMenu(menu);
        title_SetupMenuData(MENU_HIGH_SCORES, player, flags);
        title_UpdateMenu(menu, dt, 0.0f, true, true);
        menu->Back = MENU_SELECT_GAME;
        state = TITLE_STATE_HISCORES;
    }
    if (flags & TITLE_FLAG_CHOOSE_LANGUAGE) {
        title_ClearMenu(menu);
        title_SetupMenuData(MENU_LANGUAGE, player, flags);
        title_UpdateMenu(menu, dt, 0.0f, true, true);
        state = TITLE_STATE_MENU;
    }
    if (flags & TITLE_FLAG_BIOS) {
        backdrop_ReloadJpeg(NextBackground, "back1", game_thread_id);
        bio_quit = false;
        bio_state = 0;
        next_menu = MENU_BIOGRAPHY;
        title_ClearMenu(menu);
        title_SetupMenuData(MENU_BIOGRAPHY, player, flags);
        title_UpdateMenu(menu, dt, 0.0f, true, true);
        flags &= ~TITLE_FLAG_LEAVE;
        state = TITLE_STATE_BIOS;
    }

    while (true) {
        dt = main_frontend_GetFrameTime();
        gsys_ReadInput();
        buttons_Poll();
        ScreenTime += dt * 30.0f;
        rand();

        if (!bg_lit) {
            bg_fade += dt * 3.0f;
            if (bg_fade > 1.0f) {
                bg_fade = 1.0f;
            }
            curr_layer = backdrop_GetLayer(Background);
            curr_layer->flags |= LAYER_COLORED;
            curr_layer->r = (uchar)(bg_fade * 255.0f);
            curr_layer->g = (uchar)(bg_fade * 255.0f);
            curr_layer->b = (uchar)(bg_fade * 255.0f);
            curr_layer->a = 255;
            if (bg_fade == 1.0f) {
                bg_lit = true;
            }
        }

        SlotLogoNodes = NULL;
        View.nodes = NULL;
        View.lights = NULL;
        View.front_layers = NULL;
        FUN_00573d40();
        hal_BeginFrame();
        View.back_layers = backdrop_GetLayer(Background);
        hal_DrawView(&View);
        hal_FlushLists();
        View.back_layers = NULL;

        switch (state) {
        case TITLE_STATE_MENU:
            if (flags & TITLE_FLAG_TIMEOUT) {
                menu_time_left -= dt;
                if (menu_time_left < 0.0f) {
                    current_game.Language = 0;
                    goto go_back;
                }
            }

        menu_input:
            prev_fade = fade;
            fade += dt;
            if (fade > 1.0f) {
                old_sel = menu->Selected;
                fade = 1.0f;
                if ((buttons_GetPressed(player) & (BUTTONS_LEFT | BUTTONS_RIGHT)) &&
                    menu->Action[menu->Selected] == MENU_ACTION_TOGGLE_OPTION) {
                    goto toggle_option;
                }
                if (buttons_GetPressed(player) & (BUTTONS_DOWN | BUTTONS_RIGHT)) {
                    while (true) {
                        menu->Selected++;
                        if (menu->Selected == menu->NumEntries) {
                            menu->Selected = 0;
                        }
                        if (SpeechOff && menu->Action[menu->Selected] == MENU_ACTION_TOGGLE_OPTION &&
                            OptionToggles[menu->EntryArg[menu->Selected]].Global &&
                            OptionToggles[menu->EntryArg[menu->Selected]].Bit == GAME_FLAG_BIT_NO_SUBTITLES) {
                            continue;
                        }
                        if ((menu->Enabled & (1 << menu->Selected)) &&
                            menu->Action[menu->Selected] != MENU_ACTION_NONE &&
                            menu->Action[menu->Selected] != MENU_ACTION_ERASE_PROMPT) {
                            break;
                        }
                    }
                }
                if (buttons_GetPressed(player) & (BUTTONS_UP | BUTTONS_LEFT)) {
                    while (true) {
                        menu->Selected--;
                        if (menu->Selected == 255) {
                            menu->Selected = menu->NumEntries - 1;
                        }
                        if (SpeechOff && menu->Action[menu->Selected] == MENU_ACTION_TOGGLE_OPTION &&
                            OptionToggles[menu->EntryArg[menu->Selected]].Global &&
                            OptionToggles[menu->EntryArg[menu->Selected]].Bit == GAME_FLAG_BIT_NO_SUBTITLES) {
                            continue;
                        }
                        if ((menu->Enabled & (1 << menu->Selected)) &&
                            menu->Action[menu->Selected] != MENU_ACTION_NONE &&
                            menu->Action[menu->Selected] != MENU_ACTION_ERASE_PROMPT) {
                            break;
                        }
                    }
                }
                if (menu->Selected != old_sel) {
                    sndFXStart(FX_HANGAR_MOVE, 127, SND_PAN_CENTER);
                    menu->HiliteOffset = 0.0f;
                    menu->Pulse = 0.5f;
                }
                if (flags & TITLE_FLAG_CHOOSE_LANGUAGE) {
                    buttons_ClearPressed(player, BUTTON_CANCEL);
                }
                if ((buttons_GetPressed(player) & BUTTON_CANCEL) && menu->Back != menu->Id) {
                go_back:
                    sndFXStart(FX_MENU_BACK, 100, SND_PAN_CENTER);
                    load_save_SaveSettings();
                    if (menu->Id == MENU_PASSCODE) {
                        letters_fade = 1.0f;
                        state = TITLE_STATE_PASSCODE_LEAVE;
                        break;
                    }
                open_back_menu:
                    next_menu = menu->Back;
                    goto open_next_menu;
                }
                if (buttons_GetPressed(player) & BUTTONS_ACCEPT) {
                    switch (menu->Action[menu->Selected]) {
                    case MENU_ACTION_BACK:
                        sndFXStart(FX_MENU_BACK, 100, SND_PAN_CENTER);
                        next_menu = menu->Back;
                        load_save_SaveSettings();
                        goto open_next_menu;
                    case MENU_ACTION_LEAVE_BIO:
                    case MENU_ACTION_PREV_BIO:
                    case MENU_ACTION_NEXT_BIO:
                        bio_action = menu->Action[menu->Selected];
                        break;
                    case MENU_ACTION_OPEN_MENU:
                        sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                        next_menu = (uchar)menu->EntryArg[menu->Selected];
                        if (next_menu == MENU_BIOGRAPHY) {
                            BioSel = -1;
                            BioIndex = 0;
                        }
                    open_next_menu:
                        if (!KeepBackground) {
                            back_idx = (back_idx + (rand() & 3) + 1) % NUM_MENU_BACKGROUNDS;
                        }
                        sprintf(name, "back%d", back_idx + 1);
                        if (next_menu == MENU_MAIN) {
                            strcpy(name, "title");
                        }
                        if (flags & TITLE_FLAG_LEAVE) {
                            strcpy(name, "black");
                        }
                        if (!KeepBackground) {
                            backdrop_StartReload(NextBackground, name);
                        }
                        state = TITLE_STATE_LEAVE_MENU;
                        break;
                    case MENU_ACTION_SHOWROOM:
                    open_showroom:
                        sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
                        flags |= TITLE_FLAG_LEAVE;
                        current_game.Flags |= GAME_FLAG_SHOWROOM;
                        goto open_next_menu;
                    case MENU_ACTION_PLAY_SLOT:
                        if (Slot[CurSlot].SavedGame == NULL) {
                            sndFXStart(FX_TITLE_TURN, 60, SND_PAN_CENTER);
                            name_len = 0;
                            NameFade = 1.0f;
                            name_step = 0;
                            title_ResetLetters(LetterRing, 0.65f, -14.0f);
                            title_SetMenuTitle(menu, TextResource_GetText(TEXT_ENTER_NAME));
                            LettersFade = 0.0f;
                            state = TITLE_STATE_ENTER_NAME;
                        } else {
                            sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
                            load_save_LoadGame(CurSlot);
                            existing_game = true;
                        leave_with_game:
                            slot_fade = 1.0f;
                            start_game = true;
                            state = TITLE_STATE_LEAVE_SELECT;
                        }
                        break;
                    case MENU_ACTION_FADE_OUT:
                    fade_out:
                        if (!backdrop_IsFading()) {
                            backdrop_StartFade(BackPool, &View, 16.0f);
                            sndSeqVolume(0, 400, SongSeq, SND_SEQVOL_STOP);
                            state = TITLE_STATE_FADE_OUT;
                        }
                        break;
                    case MENU_ACTION_TOGGLE_OPTION:
                    toggle_option:
                        option = (ushort)menu->EntryArg[menu->Selected];
                        if (OptionToggles[option].Global == 1) {
                            current_game.Flags ^= 1 << OptionToggles[option].Bit;
                        } else {
                            current_game.Options[player] ^= 1 << OptionToggles[option].Bit;
                        }
                        sndFXStart(FX_SPEEDER_HARPOON, 100, SND_PAN_CENTER);
                        title_UpdateOptionEntries(menu, player);
                        menu->HiliteOffset = 4.99f;
                        load_save_ApplyAudioSettings();
                        break;
                    case MENU_ACTION_NEW_GAME_YES:
                        sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
                        load_save_NewGame(menu->Entry[0], CurSlot);
                        existing_game = false;
                        goto leave_with_game;
                    case MENU_ACTION_NEW_GAME_NO:
                        sndFXStart(FX_HANGAR_REFUSE, 100, SND_PAN_CENTER);
                        strcpy(Slot[CurSlot].Name, "---");
                        SelectReset = false;
                        cancel_step = 1;
                        cancel_fade = 0.0f;
                        state = TITLE_STATE_RESET_SELECT;
                        break;
                    case MENU_ACTION_ERASE_GAME:
                        if (Slot[CurSlot].SavedGame != NULL) {
                            sndFXStart(FX_SPEEDER_HARPOON, 100, SND_PAN_CENTER);
                            title_SetMenuTitle(menu, TextResource_GetText(TEXT_ERASE_GAME));
                            title_UpdateEraseGame(true, (ushort)state, dt, menu, fade, player);
                            state = TITLE_STATE_ERASE_GAME;
                        } else {
                            sndFXStart(FX_HANGAR_REFUSE, 100, SND_PAN_CENTER);
                        }
                        break;
                    case MENU_ACTION_RESET_OPTIONS:
                        sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                        confirm_fade = 0.0f;
                        confirm_kind = 0;
                        confirm_step = 0;
                        confirm_entry = menu->Selected;
                        curr_layer = fonts_GetLayer(MENU_FONT, confirm_entry);
                        memcpy(saved_color, &curr_layer->r, sizeof(saved_color)); /* r, g, b and a */
                        state = TITLE_STATE_CONFIRM_RESET;
                        break;
                    case MENU_ACTION_RESET_AUDIO:
                        sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                        confirm_fade = 0.0f;
                        confirm_kind = 1;
                        confirm_step = 0;
                        confirm_entry = menu->Selected;
                        curr_layer = fonts_GetLayer(MENU_FONT, confirm_entry);
                        memcpy(saved_color, &curr_layer->r, sizeof(saved_color)); /* r, g, b and a */
                        state = TITLE_STATE_CONFIRM_RESET;
                        break;
                    case MENU_ACTION_ENTER_PASSCODE:
                        title_EnterPasscode(menu->Entry[0]);
                        strcpy(menu->Entry[0], "--------");
                        title_PrintMenuEntries(menu, 1, false);
                        code_len = 0;
                        if (current_game.Cheats[0] & CHEAT_SHOWROOM) {
                            goto open_showroom;
                        }
                        if (current_game.Cheats[0] & CHEAT_CREDITS) {
                            sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
                            flags |= TITLE_FLAG_LEAVE;
                            goto open_next_menu;
                        }
                        break;
                    case MENU_ACTION_EDIT_PASSCODE:
                        break;
                    case MENU_ACTION_MUSIC_VOLUME:
                        sndFXStart(FX_SPEEDER_HARPOON, 100, SND_PAN_CENTER);
                        volume_idx = MUSIC_VOLUME;
                        slider_step = 0;
                        state = TITLE_STATE_VOLUME;
                        break;
                    case MENU_ACTION_EFFECTS_VOLUME:
                        sndFXStart(FX_SPEEDER_HARPOON, 100, SND_PAN_CENTER);
                        volume_idx = EFFECTS_VOLUME;
                        slider_step = 0;
                        state = TITLE_STATE_VOLUME;
                        break;
                    case MENU_ACTION_SPEECH_VOLUME:
                        sndFXStart(FX_SPEEDER_HARPOON, 100, SND_PAN_CENTER);
                        volume_idx = VOICE_VOLUME;
                        slider_step = 0;
                        state = TITLE_STATE_VOLUME;
                        break;
                    case MENU_ACTION_SET_LANGUAGE:
                        sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                        TextResource_Free();
                        current_game.Language = (uchar)menu->EntryArg[menu->Selected];
                        TextResource_LoadText("front_TXT");
                        if (current_game.Language != 0) {
                            current_game.Flags &= ~GAME_FLAG_NO_SUBTITLES;
                        }
                        goto open_back_menu;
                    case MENU_ACTION_RESET_YES:
                        switch (confirm_kind) {
                        case 0:
                            kept_mono = current_game.Flags & GAME_FLAG_MONO;
                            load_save_ResetOptions();
                            load_save_SaveSettings();
                            if (kept_mono) {
                                current_game.Flags |= GAME_FLAG_MONO;
                            }
                            load_save_ApplyAudioSettings();
                            break;
                        case 1:
                            load_save_ResetAudioOptions();
                            load_save_SaveSettings();
                            load_save_ApplyAudioSettings();
                            break;
                        }
                        sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
                        confirm_step = 3;
                        break;
                    case MENU_ACTION_RESET_NO:
                        sndFXStart(FX_HANGAR_REFUSE, 100, SND_PAN_CENTER);
                        confirm_step = 3;
                        break;
                    case MENU_ACTION_LEAVE_PASSCODE:
                        sndFXStart(FX_MENU_BACK, 100, SND_PAN_CENTER);
                        letters_fade = 1.0f;
                        state = TITLE_STATE_PASSCODE_LEAVE;
                        break;
                    case MENU_ACTION_ERASE_SCORES:
                        sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
                        load_save_ResetHighScores();
                        next_menu = menu->Back;
                        goto open_next_menu;
                    default:
                        _assert("FALSE", TITLE_C_FILE, 1561);
                        break;
                    }
                }
            }
            title_UpdateMenu(menu, dt, fade, fade != prev_fade, true);
            break;

        case TITLE_STATE_LEAVE_MENU:
            if (fade > 0.0f) {
                fade -= dt;
                if (fade < 0.0f) {
                    fade = 0.0f;
                }
                title_UpdateMenu(menu, dt, fade, true, true);
            } else if (backdrop_GetFinishedLoad(&load_id) || KeepBackground) {
                title_StartSwap(swap, rand() & 3, Background, NextBackground);
                if (flags & TITLE_FLAG_LEAVE) {
                    sndSeqVolume(0, 500, SongSeq, SND_SEQVOL_STOP);
                }
                state = TITLE_STATE_SWAP;
            }
            break;

        case TITLE_STATE_SWAP:
            if (title_UpdateSwap(swap, dt) || KeepBackground) {
                if (flags & TITLE_FLAG_LEAVE) {
                    done = true;
                    break;
                }
                KeepBackground = false;
                switch (next_menu) {
                case MENU_MAIN:
                    logo_time = 23.2717f;
                    state = TITLE_STATE_MENU;
                    break;
                case MENU_CONTROLS:
                    ctrl_fade = ctrl_spin = ctrl_spin_dir = 0.0f;
                    title_SetButtonLabels(buttons, current_game.ControlSet);
                    state = TITLE_STATE_CONTROLS;
                    break;
                case MENU_BIOGRAPHY:
                    bio_quit = false;
                    bio_state = 0;
                    state = TITLE_STATE_BIOS;
                    break;
                case MENU_SELECT_GAME:
                    title_LoadSlots();
                    SlotSpin = 0.0f;
                    state = TITLE_STATE_SELECT_GAME;
                    break;
                case MENU_PASSCODE:
                    sndFXStart(FX_TITLE_TURN, 60, SND_PAN_CENTER);
                    title_ResetLetters(LetterRing, 0.14f, -2.7f);
                    letters_fade = 0.0f;
                    code_len = 0;
                    state = TITLE_STATE_PASSCODE;
                    break;
                case MENU_HIGH_SCORES:
                    h_state = title_InitHiScores();
                    HiScoreFade = 0.0f;
                    HiScoreFadeDir = 1.0f;
                    hs_erase = false;
                    if (leave_pending) {
                        flags |= TITLE_FLAG_LEAVE;
                        leave_pending = false;
                    }
                    state = TITLE_STATE_HISCORES;
                    break;
                default:
                    state = TITLE_STATE_MENU;
                    break;
                }
                title_ClearMenu(menu);
                title_SetupMenuData(next_menu, player, flags);
                fade = 0.0f;
            }
            break;

        case TITLE_STATE_FADE_OUT:
            fade -= dt;
            if (fade < 0.0f) {
                fade = 0.0f;
                if (backdrop_UpdateFade(BackPool, &View, dt)) {
                    done = true;
                }
            }
            title_UpdateMenu(menu, dt, fade, true, true);
            break;

        case TITLE_STATE_CONTROLS:
            if (ctrl_spin_dir != 0.0f) {
                ctrl_spin += ctrl_spin_dir * dt;
                if (ctrl_spin <= 0.0f) {
                    ctrl_spin = ctrl_spin_dir = 0.0f;
                } else if (ctrl_spin >= 1.0f) {
                    ctrl_spin = ctrl_spin_dir = 0.0f;
                }
                if (!ctrl_relabelled && ((ctrl_spin > 0.5f && ctrl_spin_dir > 0.0f) ||
                                         (ctrl_spin < 0.5f && ctrl_spin_dir < 0.0f))) {
                    title_BuildControlsHeading(MenuHeading);
                    menu->Title = MenuHeading;
                    fonts_Print(MENU_FONT, menu->Title, MENU_LAYER_TITLE, menu->TitleX + SCREEN_LEFT,
                                -72 - menu->NumEntries * MENU_LINE_HEIGHT / 2 + menu->Y + menu->TitleY);
                    menu->HiliteOffset = 0.0f;
                    title_SetButtonLabels(buttons, current_game.ControlSet);
                    ctrl_relabelled = true;
                }
            }
            if (ctrl_spin_dir == 0.0f) {
                if (buttons_GetPressed(player) & BUTTONS_LEFT) {
                    current_game.ControlSet = current_game.ControlSet == 0 ? NUM_CONTROL_SETS - 1
                                                                           : current_game.ControlSet - 1;
                    sndFXStart(FX_TITLE_TURN, 65, SND_PAN_CENTER);
                    ctrl_spin = 1.0f;
                    ctrl_spin_dir = -1.0f;
                    ctrl_relabelled = false;
                }
                if (buttons_GetPressed(player) & BUTTONS_RIGHT) {
                    current_game.ControlSet = current_game.ControlSet == NUM_CONTROL_SETS - 1
                                                  ? 0
                                                  : current_game.ControlSet + 1;
                    sndFXStart(FX_TITLE_TURN, 65, SND_PAN_CENTER);
                    ctrl_spin_dir = 1.0f;
                    ctrl_relabelled = false;
                }
            }
            goto menu_input;

        case TITLE_STATE_BIOS:
            curr_layer = backdrop_GetLayer(BioImage);
            backdrop_UpdateShadow(LayerPool, LayerPool, BioImage, 0.0f);
            fonts_UpdateGlow(BioGlow, dt);
            if (bio_state >= 2) {
                fonts_Print(TEXT_FONT, TextResource_GetText(TEXT_BIO_QUIT), 1, SCREEN_LEFT, 210);
                fonts_SetLayerColor(TEXT_FONT, 1, OffWhiteColor);
                fonts_SetLayerScale(TEXT_FONT, 1, 1.0f);
                fonts_SetLayerAlpha(TEXT_FONT, 1,
                                    (uchar)((bio_state == 4 ? 1.0f - bio_fade : bio_fade) * 254.0f));
            }
            switch (bio_state) {
            case 0:
                curr_layer = backdrop_GetLayer(BioImage);
                curr_layer->width = Bios[BioIndex].Width / 64;
                curr_layer->height = Bios[BioIndex].Height / 32;
                BioImage->Shadow.Width = Bios[BioIndex].Width;
                BioImage->Shadow.Height = Bios[BioIndex].Height;
                backdrop_CopyTiles(BioImage, NextBackground, 0);
                backdrop_StartReload(BioImage, Bios[BioIndex].Image);
                backdrop_SetPos(BioImage, Bios[BioIndex].X - 320, Bios[BioIndex].Y - 240);
                sndSeqVolume(60, 500, SongSeq, SND_SEQVOL_CONTINUE);
                bio_state = 1;
                break;
            case 1:
                if (backdrop_GetFinishedLoad(&bio_load_id)) {
                    VoiceQueue = queue_Create(Bios[BioIndex].Speech, 0.7f, 125);
                    fonts_SetFormat(FONTS_FORMAT_LEFT | FONTS_FORMAT_WRAP | FONTS_FORMAT_INDENT, 0, 545);
                    fonts_StartGlow(BioGlow, TextResource_GetText(Bios[BioIndex].Text), 8);
                    fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
                    layer_util_SetLayerVisible(LayerPool, curr_layer, true);
                    curr_layer->flags |= LAYER_TRANSLUCENT | LAYER_COLORED;
                    curr_layer->a = 0;
                    bio_fade = 0.0f;
                    bio_state = 2;
                }
                break;
            case 2:
                bio_fade += dt;
                if (bio_fade > 1.0f) {
                    bio_fade = 1.0f;
                }
                curr_layer->a = (uchar)(bio_fade * 255.0f);
                if (bio_fade == 1.0f) {
                    curr_layer->flags &= ~(LAYER_TRANSLUCENT | LAYER_COLORED);
                    bio_action = MENU_ACTION_NONE;
                    bio_state = 3;
                }
                break;
            case 3:
                if (buttons_GetPressed(player) & BUTTON_CANCEL) {
                    bio_action = MENU_ACTION_LEAVE_BIO;
                }
                switch (bio_action) {
                case MENU_ACTION_LEAVE_BIO:
                    bio_quit = true;
                    bio_action = MENU_ACTION_NONE;
                    BioSwitching = false;
                    sndFXStart(FX_MENU_BACK, 100, SND_PAN_CENTER);
                    if (flags & TITLE_FLAG_BIOS) {
                        flags |= TITLE_FLAG_LEAVE;
                    }
                    goto close_bio;
                case MENU_ACTION_NEXT_BIO:
                    KeepBackground = true;
                    BioSwitching = true;
                    BioSel = 2;
                    BioIndex++;
                    sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                    goto close_bio;
                case MENU_ACTION_PREV_BIO:
                    KeepBackground = true;
                    BioSwitching = true;
                    BioSel = 0;
                    BioIndex--;
                    sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                close_bio:
                    fonts_EraseGlow(BioGlow);
                    curr_layer->flags |= LAYER_TRANSLUCENT | LAYER_COLORED;
                    if (VoiceQueue != NULL) {
                        queue_Stop(VoiceQueue);
                    }
                    bio_fade = 0.0f;
                    bio_state = 4;
                    bio_action = MENU_ACTION_NONE;
                    break;
                }
                buttons_ClearPressed(player, BUTTON_CANCEL);
                goto menu_input;
            case 4:
                bio_fade += dt;
                if (bio_fade > 1.0f) {
                    bio_fade = 1.0f;
                }
                curr_layer->a = (uchar)((1.0f - bio_fade) * 255.0f);
                if (bio_fade == 1.0f && fonts_IsGlowIdle(BioGlow)) {
                    layer_util_SetLayerVisible(LayerPool, curr_layer, false);
                    if (bio_quit) {
                        next_menu = menu->Back;
                    }
                    goto open_next_menu;
                }
                break;
            }
            break;

        case TITLE_STATE_SELECT_GAME:
            title_SpinSlots(menu, dt);
            if (SlotSpinDir == 0.0f) {
                if (buttons_GetPressed(player) & BUTTONS_RIGHT) {
                    sndFXStart(FX_HANGAR_MOVE, 127, SND_PAN_CENTER);
                    SlotSpin = 1.0f - dt;
                    SlotSpinDir = -1.0f;
                    SlotTurn--;
                    if (SlotTurn < 0) {
                        SlotTurn = TITLE_NUM_SLOTS - 1;
                    }
                    SlotRelabelled = false;
                }
                if (buttons_GetPressed(player) & BUTTONS_LEFT) {
                    sndFXStart(FX_HANGAR_MOVE, 127, SND_PAN_CENTER);
                    SlotSpinDir = 1.0f;
                    SlotTurn++;
                    if (SlotTurn == TITLE_NUM_SLOTS) {
                        SlotTurn = 0;
                    }
                    SlotRelabelled = false;
                }
            }
            title_PlaceSlots(math_utility_EaseInOut((float)fmod(SlotSpin, 1.0)) / 3.0f + SlotTurn / 3.0f);
            buttons_ClearPressed(player, BUTTONS_LEFT | BUTTONS_RIGHT);
            if (SlotSpin != 0.0f && SlotSpin != 1.0f) {
                buttons_ClearPressed(player, BUTTONS_ACCEPT);
                buttons_ClearPressed(player, 0xf00);
                buttons_ClearPressed(player, 0xf00000);
            }
            if (!Slot[0].Loaded || !Slot[1].Loaded || !Slot[2].Loaded) {
                buttons_ClearPressed(player, BUTTON_CANCEL);
            } else if (buttons_GetPressed(player) & BUTTON_CANCEL) {
                sndFXStart(FX_MENU_BACK, 100, SND_PAN_CENTER);
                slot_fade = 1.0f;
                start_game = false;
                state = TITLE_STATE_LEAVE_SELECT;
                break;
            }
            goto menu_input;

        case TITLE_STATE_ENTER_NAME:
            if (NameFade > 0.0f) {
                NameFade -= dt;
                if (NameFade < 0.0f) {
                    NameFade = 0.0f;
                }
            }
            half_fade = NameFade < 0.5f ? 0.5f : NameFade;
            half_fade = (half_fade - 0.5f) * 2.0f;
            title_FadeSlots(half_fade, true, true, false, false);
            curr_layer = backdrop_GetLayer(Slot[CurSlot].Backdrop);
            switch (name_step) {
            case 0:
                curr_layer->flags |= LAYER_TRANSLUCENT;
                curr_layer->a = (uchar)(NameFade * 255.0f);
                if (NameFade == 0.0f) {
                    layer_util_SetLayerVisible(LayerPool, curr_layer, false);
                    title_SetSlotImage(CurSlot, "level0");
                    name_step = 1;
                }
                break;
            case 1:
                if (Slot[CurSlot].Loaded && Slot[CurSlot].Alpha == 1.0f) {
                    name_step = 2;
                }
                break;
            case 2:
                if (name_len == SLOT_NAME_LENGTH) {
                    title_AddConfirmEntries(menu, MENU_ACTION_NONE, true);
                    title_UpdateMenu(menu, dt, fade, false, true);
                    title_SetMenuTitle(menu, TextResource_GetText(TEXT_SELECT_GAME));
                    state = TITLE_STATE_CONFIRM_NAME;
                }
                break;
            }
            if (NameFade <= 0.0f) {
                LettersFade += dt;
                if (LettersFade > 1.0f) {
                    LettersFade = 1.0f;
                }
                letter = title_UpdateLetters(&View, LetterRing, player, math_utility_EaseInOut(LettersFade),
                                             dt, true, (short)state, true);
                if (LetterRing->Speed == 0.0f) {
                    if (buttons_GetPressed(player) & BUTTONS_ACCEPT) {
                        if (name_len < SLOT_NAME_LENGTH) {
                            menu->Entry[0][name_len] = LetterChars[letter];
                            name_len++;
                            sndFXStart(FX_T16_LASER, 80, SND_PAN_CENTER);
                            title_PrintMenuEntries(menu, 1, false);
                        } else {
                            sndFXStart(FX_HANGAR_REFUSE, 100, SND_PAN_CENTER);
                        }
                    }
                    if (buttons_GetPressed(player) & BUTTON_CANCEL) {
                        if (name_len > 0) {
                            sndFXStart(FX_DEVICE_OFF, 127, SND_PAN_CENTER);
                            name_len--;
                            menu->Entry[0][name_len] = '-';
                            title_PrintMenuEntries(menu, 1, false);
                        } else {
                            sndFXStart(FX_HANGAR_REFUSE, 100, SND_PAN_CENTER);
                        }
                    }
                }
            }
            break;

        case TITLE_STATE_CONFIRM_NAME:
            if (NameFade < 1.0f) {
                NameFade += dt;
                if (NameFade > 1.0f) {
                    NameFade = 1.0f;
                }
                title_UpdateLetters(&View, LetterRing, player, math_utility_EaseInOut(1.0f - NameFade), dt,
                                    false, (short)state, false);
                title_FadeSlots(NameFade, false, true, false, false);
                break;
            }
            goto menu_input;

        case TITLE_STATE_RESET_SELECT:
            curr_layer = backdrop_GetLayer(Slot[CurSlot].Backdrop);
            switch (cancel_step) {
            case 1:
                cancel_fade += dt * 2.0f;
                if (cancel_fade > 1.0f) {
                    cancel_fade = 1.0f;
                    title_SetSlotImage(CurSlot, "empty");
                    cancel_step = 2;
                }
                break;
            case 2:
                if (Slot[CurSlot].Loaded && Slot[CurSlot].Alpha == 1.0f) {
                    cancel_step = 3;
                }
                break;
            }
            if (NameFade > 0.0f) {
                NameFade -= dt;
                if (NameFade < 0.0f) {
                    NameFade = 0.0f;
                }
                half_fade = NameFade > 0.5f ? 1.0f - NameFade : NameFade;
                half_fade = 1.0f - half_fade * 2.0f;
                first_layer = EraseExit ? 2 : 0;
                for (layer_num = first_layer; layer_num < 5; layer_num++) {
                    fonts_SetLayerAlpha(MENU_FONT, layer_num, (uchar)(half_fade * 254.0f));
                }
                title_FadeSlots(1.0f - NameFade, true, false, false, false);
                curr_layer = fonts_GetLayer(MENU_FONT, menu->Selected);
                fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_ENTRY_SHADOW,
                                    (uchar)((float)MENU_SHADOW_ALPHA * fade * (curr_layer->a / 255.0f)));
                if (NameFade < 0.5f && !SelectReset) {
                    title_ResetSelectGame(menu);
                    title_UpdateMenu(menu, dt, fade, false, true);
                    SelectReset = true;
                }
            }
            if (NameFade == 0.0f && (cancel_step == 0 || cancel_step == 3)) {
                EraseExit = false;
                cancel_step = 0;
                state = Erased ? TITLE_STATE_EMPTY_SLOT : TITLE_STATE_SELECT_GAME;
                Erased = false;
            }
            break;

        case TITLE_STATE_LEAVE_SELECT:
            slot_fade -= dt * 3.0f;
            if (slot_fade < 0.0f) {
                slot_fade = 0.0f;
            }
            title_FadeSlots(slot_fade, true, false, true, !existing_game);
            if (slot_fade == 0.0f) {
                if (!start_game) {
                    menu->Back = MENU_MAIN;
                    goto open_back_menu;
                }
                goto fade_out;
            }
            break;

        case TITLE_STATE_ERASE_GAME:
            next_state = title_UpdateEraseGame(false, (ushort)state, dt, menu, fade, player);
            if (next_state == TITLE_STATE_STAY) {
                goto menu_input;
            }
            state = next_state;
            break;

        case TITLE_STATE_EMPTY_SLOT:
            switch (EraseSlotStep) {
            case 0:
                EraseSlotFade += dt * 2.0;
                if (EraseSlotFade > 1.0f) {
                    EraseSlotFade = 1.0f;
                }
                curr_layer = backdrop_GetLayer(Slot[CurSlot].Backdrop);
                curr_layer->flags |= LAYER_TRANSLUCENT;
                curr_layer->a = (uchar)((1.0f - EraseSlotFade) * 255.0f);
                if (EraseSlotFade == 1.0f) {
                    title_SetSlotImage(CurSlot, "empty");
                    EraseSlotStep = 1;
                }
                break;
            case 1:
                if (Slot[CurSlot].Loaded && Slot[CurSlot].Alpha == 1.0f) {
                    state = TITLE_STATE_SELECT_GAME;
                }
                break;
            }
            break;

        case TITLE_STATE_PASSCODE:
            letters_fade += dt;
            if (letters_fade > 1.0f) {
                letters_fade = 1.0f;
            }
            if (menu->Selected == 0) {
                letter = title_UpdateLetters(&View, LetterRing, player, math_utility_EaseInOut(letters_fade),
                                             dt, true, (short)state, true);
                if (LetterRing->Speed == 0.0f) {
                    if (buttons_GetPressed(player) & BUTTONS_ACCEPT) {
                        if (code_len < PASSCODE_LENGTH) {
                            menu->Entry[0][code_len] = LetterChars[letter];
                            code_len++;
                            sndFXStart(FX_T16_LASER, 80, SND_PAN_CENTER);
                            title_PrintMenuEntries(menu, 1, false);
                        } else {
                            sndFXStart(FX_HANGAR_REFUSE, 100, SND_PAN_CENTER);
                        }
                    }
                    if (buttons_GetPressed(player) & BUTTON_CANCEL) {
                        if (code_len > 0) {
                            sndFXStart(FX_DEVICE_OFF, 127, SND_PAN_CENTER);
                            code_len--;
                            menu->Entry[0][code_len] = '-';
                            title_PrintMenuEntries(menu, 1, false);
                        } else {
                            sndFXStart(FX_HANGAR_REFUSE, 100, SND_PAN_CENTER);
                        }
                    }
                }
                buttons_ClearPressed(player, BUTTONS_LEFT | BUTTONS_RIGHT | BUTTON_CANCEL);
            } else {
                buttons_ClearPressed(player, BUTTONS_LEFT | BUTTONS_RIGHT);
                title_UpdateLetters(&View, LetterRing, player, math_utility_EaseInOut(letters_fade), dt,
                                    false, (short)state, false);
                LetterRing->Time = 0.0f;
            }
            goto menu_input;

        case TITLE_STATE_PASSCODE_LEAVE:
            letters_fade -= dt;
            if (letters_fade < 0.0f) {
                letters_fade = 0.0f;
            }
            title_UpdateLetters(&View, LetterRing, player, math_utility_EaseInOut(letters_fade), dt, false,
                                (short)state, false);
            if (letters_fade == 0.0f) {
                next_menu = menu->Back;
                goto open_next_menu;
            }
            break;

        case TITLE_STATE_HISCORES:
            HiScoreFade += HiScoreFadeDir * dt;
            if (HiScoreFade > 1.0f) {
                HiScoreFade = 1.0f;
            }
            if (HiScoreFade < 0.0f) {
                HiScoreFade = 0.0f;
            }
            table = load_save_GetHighScores();
            title_UpdateHiScores(table, h_state, player, dt, HiScoreFade, fade == 1.0f);
            if (h_state->State == HISCORES_SHOWN) {
                if (fade == 1.0f && (buttons_GetPressed(player) & (BUTTONS_ACCEPT | BUTTON_CANCEL))) {
                    if (HiScoreFade == 1.0f) {
                        HiScoreFadeDir = -1.0f;
                        sndFXStart(FX_MENU_BACK, 100, SND_PAN_CENTER);
                    }
                    if (menu->Selected == 0) {
                        if (flags & TITLE_FLAG_LEAVE) {
                            leave_pending = true;
                            flags &= ~TITLE_FLAG_LEAVE;
                        }
                        hs_erase = true;
                    }
                }
                if (HiScoreFade == 0.0f && HiScoreFadeDir < 0.0f) {
                    if (!hs_erase) {
                        layer_util_SetLayerVisible(LayerPool, backdrop_GetLayer(Hilite), false);
                        next_menu = menu->Back;
                        goto open_next_menu;
                    }
                    layer_util_SetLayerVisible(LayerPool, backdrop_GetLayer(Hilite), false);
                    next_menu = MENU_ERASE_SCORES;
                    goto open_next_menu;
                }
                buttons_ClearPressed(player, BUTTONS_UP | BUTTONS_DOWN | BUTTONS_ACCEPT | BUTTON_CANCEL);
                if (HiScoreFadeDir < 0.0f) {
                    fade = HiScoreFade;
                }
                goto menu_input;
            }
            break;

        case TITLE_STATE_CONFIRM_RESET:
            switch (confirm_step) {
            case 0:
                confirm_fade += dt;
                if (confirm_fade > 1.0f) {
                    confirm_fade = 1.0f;
                }
                title_UpdateMenu(menu, dt, 1.0f - confirm_fade, true, false);
                blend_color[0] = (uchar)(saved_color[0] * (1.0f - confirm_fade) + GoldColor[0] * confirm_fade);
                blend_color[1] = (uchar)(saved_color[1] * (1.0f - confirm_fade) + GoldColor[1] * confirm_fade);
                blend_color[2] = (uchar)(saved_color[2] * (1.0f - confirm_fade) + GoldColor[2] * confirm_fade);
                blend_color[3] = (uchar)(saved_color[3] * (1.0f - confirm_fade) + GoldColor[3] * confirm_fade);
                fonts_SetLayerColor(MENU_FONT, confirm_entry, blend_color);
                fonts_SetLayerAlpha(MENU_FONT, confirm_entry, blend_color[3]);
                fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE_SHADOW, MENU_SHADOW_ALPHA);
                fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE, MENU_ALPHA);
                if (confirm_fade == 1.0f) {
                    saved_menu = title_PushConfirmMenu(menu);
                    menu->Enabled |= 1 << confirm_entry;
                    menu->Action[confirm_entry] = MENU_ACTION_NONE;
                    confirm_step = 1;
                }
                break;
            case 1:
                confirm_fade -= dt;
                if (confirm_fade < 0.0f) {
                    confirm_fade = 0.0f;
                }
                title_UpdateMenu(menu, dt, 1.0f - confirm_fade, true, false);
                fonts_SetLayerAlpha(MENU_FONT, confirm_entry, MENU_ALPHA);
                fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE_SHADOW, MENU_SHADOW_ALPHA);
                fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE, MENU_ALPHA);
                if (confirm_fade == 0.0f) {
                    confirm_fade = 0.0f;
                    confirm_step = 2;
                }
                break;
            case 2:
                goto menu_input;
            case 3:
                confirm_fade += dt;
                if (confirm_fade > 1.0f) {
                    confirm_fade = 1.0f;
                }
                title_UpdateMenu(menu, dt, 1.0f - confirm_fade, true, false);
                fonts_SetLayerAlpha(MENU_FONT, confirm_entry, MENU_ALPHA);
                fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE_SHADOW, MENU_SHADOW_ALPHA);
                fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE, MENU_ALPHA);
                if (confirm_fade == 1.0f) {
                    gsys_memcpy(menu, saved_menu, sizeof(title_menu));
                    title_PrintMenuEntries(menu, menu->Enabled, false);
                    title_UpdateOptionEntries(menu, player);
                    confirm_fade = 0.0f;
                    confirm_step = 4;
                }
                break;
            case 4:
                confirm_fade += dt;
                if (confirm_fade > 1.0f) {
                    confirm_fade = 1.0f;
                }
                title_UpdateMenu(menu, dt, confirm_fade, true, false);
                fonts_SetLayerAlpha(MENU_FONT, confirm_entry, MENU_ALPHA);
                fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE_SHADOW, MENU_SHADOW_ALPHA);
                fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE, MENU_ALPHA);
                if (confirm_fade == 1.0f) {
                    menu->Pulse = 0.0f;
                    state = TITLE_STATE_MENU;
                }
                break;
            }
            break;

        case TITLE_STATE_VOLUME:
            volumes = current_game.Volumes;
            slider_y = (float)(menu->Selected * MENU_LINE_HEIGHT - menu->NumEntries * MENU_LINE_HEIGHT / 2 +
                               menu->Y + menu->EntryPos[menu->Selected].y + 7);
            switch (slider_step) {
            case 0:
                slider_fade = 0.0f;
                heard_fx_vol = current_game.Volumes[EFFECTS_VOLUME];
                heard_speech_vol = current_game.Volumes[VOICE_VOLUME];
                fonts_Print(TEXT_FONT, TextResource_GetText(TEXT_VOLUME_MIN), 1, -405, (short)(slider_y + 2.0f));
                fonts_Print(TEXT_FONT, TextResource_GetText(TEXT_VOLUME_MAX), 2, -232, (short)(slider_y + 2.0f));
                fonts_SetLayerColor(TEXT_FONT, 1, OffWhiteColor);
                fonts_SetLayerScale(TEXT_FONT, 1, 1.0f);
                fonts_SetLayerColor(TEXT_FONT, 2, OffWhiteColor);
                fonts_SetLayerScale(TEXT_FONT, 2, 1.0f);
                slider_step = 1;
                /* fall through */
            case 1:
                slider_fade += dt * 3.0f;
                if (slider_fade > 1.0f) {
                    slider_fade = 1.0f;
                }
                title_UpdateSlider(LayerPool, slider_fade, slider_y, volumes[volume_idx]);
                fonts_SetLayerAlpha(MENU_FONT, menu->Selected, (uchar)((1.0f - slider_fade * 0.75f) * 254.0f));
                fonts_SetLayerAlpha(TEXT_FONT, 1, (uchar)(254.0f * slider_fade));
                fonts_SetLayerAlpha(TEXT_FONT, 2, (uchar)(254.0f * slider_fade));
                if (slider_fade == 1.0f) {
                    slider_step = 2;
                }
                break;
            case 2:
                if (heard_fx_vol != volumes[EFFECTS_VOLUME] &&
                    !(buttons_GetCurrent(player) & (BUTTONS_LEFT | BUTTONS_RIGHT))) {
                    sndFXStart((rand() & 1) ? 0x1a : 0xb, 127, SND_PAN_CENTER);
                    heard_fx_vol = volumes[EFFECTS_VOLUME];
                }
                if (heard_speech_vol != volumes[VOICE_VOLUME] &&
                    !(buttons_GetCurrent(player) & (BUTTONS_LEFT | BUTTONS_RIGHT)) && VoiceQueue == NULL) {
                    SpeechSampleList[0] = SpeechSamples[rand() & 3];
                    VoiceQueue = queue_Create(SpeechSampleList, 0.7f, MAX_VOLUME);
                    heard_speech_vol = volumes[VOICE_VOLUME];
                }
                /* one step in 1/30 second; in the original in each frame, however short */
                slider_moves = frame_time_Count(dt) > 0;
                if (slider_moves && (buttons_GetCurrent(player) & BUTTONS_LEFT) && volumes[volume_idx] > 0) {
                    volumes[volume_idx]--;
                    load_save_ApplyAudioSettings();
                }
                /* note: the volume can go one above MAX_VOLUME */
                if (slider_moves && (buttons_GetCurrent(player) & BUTTONS_RIGHT) && volumes[volume_idx] < 128) {
                    volumes[volume_idx]++;
                    load_save_ApplyAudioSettings();
                }
                title_UpdateSlider(LayerPool, slider_fade, slider_y, volumes[volume_idx]);
                SpeechOff = volumes[VOICE_VOLUME] == 0;
                title_UpdateOptionEntries(menu, player);
                if (buttons_GetPressed(player) & (BUTTONS_ACCEPT | BUTTON_CANCEL)) {
                    sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                    slider_fade = 0.0f;
                    slider_step = 3;
                }
                break;
            case 3:
                slider_fade += dt * 3.0f;
                if (slider_fade > 1.0f) {
                    slider_fade = 1.0f;
                }
                title_UpdateSlider(LayerPool, 1.0f - slider_fade, slider_y, volumes[volume_idx]);
                fonts_SetLayerAlpha(MENU_FONT, menu->Selected,
                                    (uchar)((1.0f - (1.0f - slider_fade) * 0.75f) * 254.0f));
                fonts_SetLayerAlpha(TEXT_FONT, 1, (uchar)((1.0f - slider_fade) * 254.0f));
                fonts_SetLayerAlpha(TEXT_FONT, 2, (uchar)((1.0f - slider_fade) * 254.0f));
                if (slider_fade == 1.0f) {
                    state = TITLE_STATE_MENU;
                }
                break;
            }
            buttons_ClearPressed(player, BUTTONS_ACCEPT | BUTTON_CANCEL);
            buttons_ClearPressed(player, BUTTONS_LEFT | BUTTONS_RIGHT);
            buttons_ClearPressed(player, BUTTONS_UP | BUTTONS_DOWN);
            goto menu_input;
        }

        title_UpdateSlots(0, NULL, dt);
        title_DrawSlotLogos(&View, 1.0f, ScreenTime);
        title_PrintNoController(false);
        title_UpdateMenuTitle(menu, dt);

        curr_layer = backdrop_GetLayer(Slot[CurSlot].Backdrop);
        if (layer_util_IsLayerVisible(LayerPool, curr_layer)) {
            title_SetMedalsAlpha(curr_layer->a / 255.0f * SlotTextAlpha);
        }
        for (slot = 0; slot < TITLE_NUM_SLOTS; slot++) {
            backdrop_UpdateShadow(LayerPool, LayerPool, Slot[slot].Backdrop, -2.0f);
        }

        if (VoiceQueue != NULL && queue_Update(VoiceQueue, dt) == true) {
            sndSeqVolume(120, 500, SongSeq, SND_SEQVOL_CONTINUE);
            VoiceQueue = NULL;
        }

        if (state == TITLE_STATE_SWAP) {
            swap_node = &swap->Tiles->Node;
            hal_mtx_SetScale(&swap_node->matrix, 0.266669f, 0.13323332f, 1.0f);
            hal_mtx_Translate(&swap_node->matrix, -0.00168f, -0.00081f, 2.41421f);
            swap_node->next = View.nodes;
            if (View.nodes != NULL) {
                swap_node->next->prev = swap_node;
            }
            swap_node->prev = NULL;
            View.nodes = swap_node;
        }

        /* note: logo_time is never counted down, so its test never holds */
        if (!(flags & TITLE_FLAG_LEAVE) || logo_time < 0.0f) {
            curr_layer = backdrop_GetLayer(Logo);
            curr_layer->a = (uchar)(fade * 255.0f);
            layer_util_SetLayerVisible(LayerPool, curr_layer, menu->Id == MENU_MAIN);
            LogoShadowLayer.a = (uchar)(fade * 128.0f);
            layer_util_SetLayerVisible(LayerPool, &LogoShadowLayer, menu->Id == MENU_MAIN);
            curr_layer = backdrop_GetLayer(SkywalkerHead);
            curr_layer->a = (uchar)(fade * 255.0f);
            layer_util_SetLayerVisible(LayerPool, curr_layer, menu->Id == MENU_MAIN);
            title_PrintLogoMarks(menu, fade);
        }

        if (state == TITLE_STATE_CONTROLS) {
            ctrl_fade += dt;
            if (ctrl_fade > 1.0f) {
                ctrl_fade = 1.0f;
            }
        } else {
            ctrl_fade -= dt;
            if (ctrl_fade < 0.0f) {
                ctrl_fade = 0.0f;
            }
        }
        half_fade = ctrl_spin > 0.5f ? 1.0f - ctrl_spin : ctrl_spin;
        if (ctrl_fade > 0.025f) {
            title_DrawControllerModel(&View, ctrl_fade, ScreenTime, ctrl_spin);
            title_DrawButtons(&View, buttons, (1.0f - half_fade * 2.0f) * ctrl_fade);
        }

        if (done == true) {
            break;
        }

        View.front_layers = layer_util_LinkVisibleLayers(BackPool);
        View.back_layers = layer_util_LinkVisibleLayers(LayerPool);
        hal_DrawView(&View);
        if (SlotLogoNodes != NULL) {
            hal_FlushLists();
            View.front_layers = NULL;
            View.back_layers = NULL;
            View.nodes = SlotLogoNodes;
            hal_DrawView(&View);
        }
        hal_FlushLists();
        View.front_layers = layer_util_LinkVisibleLayers(FrontPool);
        View.back_layers = NULL;
        View.nodes = NULL;
        hal_DrawView(&View);
        hal_EndFrame();
        hal_RenderFrame();
        CheckSnapKey();
    }

    title_ExitScreen(true);
    hal_WaitIdle();
    backdrop_EndFade(BackPool, &View);
    sndSilence();
    while (!sndIsIdle()) {
    }
    sndDeactivateReverb();
}

/* While menu is the main menu, prints the two marks of the title logo, a "tm" or "r" glyph in black
   and a "tm" glyph in off-white, with the opacity fade, 0 to 1. Does nothing for another menu. */
void __cdecl title_PrintLogoMarks(title_menu *menu, float fade)
{
    bool variant;
    layer *mark1;
    layer *mark2;
    char *glyph;

    variant = load_save_IsPAL();
    if (menu->Id == MENU_MAIN) {
        glyph = variant ? "\5" : "\6";
        fonts_Print(TEXT_FONT, glyph, 1, variant ? -129 : -139, variant ? -190 : -193);
        fonts_Print(TEXT_FONT, "\5", 2, -134, -147);
        mark1 = fonts_GetLayer(TEXT_FONT, 1);
        mark2 = fonts_GetLayer(TEXT_FONT, 2);
        mark1->r = BlackColor[0];
        mark1->g = BlackColor[1];
        mark1->b = BlackColor[2];
        mark1->a = BlackColor[3];
        mark2->r = OffWhiteColor[0];
        mark2->g = OffWhiteColor[1];
        mark2->b = OffWhiteColor[2];
        mark2->a = OffWhiteColor[3];
        fonts_SetLayerScale(TEXT_FONT, 1, variant ? 0.75f : 0.6f);
        fonts_SetLayerScale(TEXT_FONT, 2, 0.6f);
        /* note: the same height either way */
        mark1->scale_y = variant ? 0.625f : 0.625f;
        mark2->scale_y = 0.55f;
        fonts_SetLayerAlpha(TEXT_FONT, 1, (uchar)(int)(fade * 254.0f));
        fonts_SetLayerAlpha(TEXT_FONT, 2, (uchar)(int)(fade * 254.0f));
    }
}

/* Loads the title logo and the picture of a head beside it, the_head0 or the one the highest set of
   the cheat bits 0x80 to 0x40000 picks, and adds both and the logo's shadow to LayerPool, hidden. The
   shadow is a copy of the logo's layer, black and fully transparent, 5 to the right and 5 down, that
   keeps only the logo's last row and last column of tiles. */
void __cdecl title_InitLogo(void)
{
    layer *l;
    ushort row;
    ushort col;
    ushort head;
    char head_name[16];

    Logo = backdrop_Load("logo", 64, 32, false);
    l = backdrop_GetLayer(Logo);
    l->flags |= LAYER_TRANSLUCENT | LAYER_COLORED;
    l->scale_x = l->scale_y = 1.075f;
    l->scale_x *= 1.25f;
    backdrop_SetPos(Logo, (short)(int)(-194.0f * l->scale_x), -197);
    layer_util_AddLayer(LayerPool, l, 35);

    gsys_memcpy(&LogoShadowLayer, l, sizeof(layer));
    LogoShadowLayer.x = l->x + 5.0f;
    LogoShadowLayer.y = l->y + 5.0f;
    LogoShadowLayer.r = 0;
    LogoShadowLayer.g = 0;
    LogoShadowLayer.b = 0;
    LogoShadowLayer.a = 0;
    LogoShadowLayer.map = gsys_malloc(l->width * sizeof(ushort) * l->height, 0);
    if (LogoShadowLayer.map == NULL) {
        _assert("LogoShadowLayer.map", TITLE_C_FILE, 2557);
    }
    gsys_memcpy(LogoShadowLayer.map, l->map, l->width * sizeof(ushort) * l->height);
    for (row = 0; row < l->height - 1; row++) {
        for (col = 0; col < l->width - 1; col++) {
            LogoShadowLayer.map[row * l->width + col] = HAL_MATERR;
        }
    }
    layer_util_AddLayer(LayerPool, &LogoShadowLayer, 37);

    head = 0;
    if ((current_game.Cheats[0] & 0x80) != 0) {
        head = 1;
    }
    if ((current_game.Cheats[0] & 0x100) != 0) {
        head = 2;
    }
    if ((current_game.Cheats[0] & 0x200) != 0) {
        head = 3;
    }
    if ((current_game.Cheats[0] & 0x400) != 0) {
        head = 4;
    }
    if ((current_game.Cheats[0] & 0x800) != 0) {
        head = 5;
    }
    if ((current_game.Cheats[0] & 0x1000) != 0) {
        head = 6;
    }
    if ((current_game.Cheats[0] & 0x2000) != 0) {
        head = 7;
    }
    if ((current_game.Cheats[0] & 0x4000) != 0) {
        head = 8;
    }
    if ((current_game.Cheats[0] & CHEAT_PLAY_ATST) != 0) {
        head = 9;
    }
    if ((current_game.Cheats[0] & 0x10000) != 0) {
        head = 10;
    }
    if ((current_game.Cheats[0] & 0x20000) != 0) {
        head = 11;
    }
    if ((current_game.Cheats[0] & 0x40000) != 0) {
        head = 12;
    }
    sprintf(head_name, "the_head%d", head);
    SkywalkerHead = backdrop_Load(head_name, 32, 32, false);
    if (SkywalkerHead == NULL) {
        _assert("SkywalkerHead", TITLE_C_FILE, 2579);
    }
    l = backdrop_GetLayer(SkywalkerHead);
    l->flags |= LAYER_TRANSLUCENT | LAYER_COLORED;
    backdrop_SetPos(SkywalkerHead, 164, -150);
    layer_util_AddLayer(LayerPool, l, 34);
}

/* Fills the carousel's slots from the save slots: name, rank and the image to fade in, "level0" to
   "level15" or "empty". Gives each slot's backdrop its own part of NextBackground's tiles, turns the
   carousel to the current save slot, and leaves the medal counts of the last slot printed. The slots'
   backdrops have to exist. */
void __cdecl title_LoadSlots(void)
{
    uchar used_slots;
    uchar level;
    uint i;
    char image[32];
    uchar medals[MAX_LEVELS];

    used_slots = load_save_GetUsedSlots();
    CurSlot = load_save_GetCurrentSlot();
    SlotTurn = (TITLE_NUM_SLOTS - CurSlot) % TITLE_NUM_SLOTS;
    for (i = 0; i < TITLE_NUM_SLOTS; i++) {
        if ((used_slots & (1 << i)) != 0) {
            Slot[i].SavedGame = load_save_GetSavedGame((uchar)i);
            if (Slot[i].SavedGame == NULL) {
                _assert("Slot[i].SavedGame", TITLE_C_FILE, 2613);
            }
            level = Slot[i].SavedGame->Level;
            if (level > 15) {
                level = 15;
            }
            sprintf(image, "level%d", level);
            /* note: a longer name runs over the members behind Name before it is replaced */
            strcpy(Slot[i].Name, Slot[i].SavedGame->Name);
            if (strlen(Slot[i].Name) != 3) {
                strcpy(Slot[i].Name, "---");
            }
            Slot[i].Rank = Slot[i].SavedGame->Rank;
            load_save_UnpackMedals(Slot[i].SavedGame, medals);
            title_PrintMedals(medals);
        } else {
            Slot[i].SavedGame = NULL;
            Slot[i].Rank = 0;
            strcpy(Slot[i].Name, "---");
            sprintf(image, "empty");
            title_PrintMedals(NULL);
        }
        backdrop_CopyTiles(Slot[i].Backdrop, NextBackground, (ushort)(i * 20));
        title_SetSlotImage((uchar)i, image);
        Slot[i].Fade = 1.0f;
        Slot[i].Alpha = 0.0f;
    }
    title_PlaceSlots((float)SlotTurn / 3.0f);
}

/* Clears the carousel's slots: no backdrop, no saved game, transparent, and with nothing to load. The
   names are left alone. */
void __cdecl title_InitSlots(void)
{
    byte i;

    for (i = 0; i < TITLE_NUM_SLOTS; i++) {
        Slot[i].Backdrop = NULL;
        Slot[i].X = 0;
        Slot[i].Y = 0;
        Slot[i].Scale = 1.0f;
        Slot[i].SavedGame = NULL;
        Slot[i].Rank = 0;
        Slot[i].Rank = 0; /* note: a second time */
        Slot[i].Loaded = false;
        Slot[i].Alpha = 0.0f;
        Slot[i].LoadId = 0;
        Slot[i].Image[0] = '\0';
        Slot[i].State = SLOT_IDLE;
        Slot[i].Fade = 1.0f;
        Slot[i].IsEmpty = true;
        Slot[i].LogoAngle = 0.0f;
    }
}

/* Has a slot fade out, load the image 'backdrop/<image>' and fade in with it, which
   title_UpdateSlots does step by step: in this build slot 0 alone gets past the loading (see the note
   there). image is copied: up to 31 characters. */
void __cdecl title_SetSlotImage(uchar slot, char *image)
{
    title_UpdateSlots(slot, image, 0.0f);
}

/* With an image, only makes it the next image of slot. With NULL, moves every slot on by dt: fades it
   out, loads its next image or fades it in, as its state says, and gives its layer the resulting
   alpha, hidden where that is 0; slot is not used then. */
void __cdecl title_UpdateSlots(uchar slot, char *image, float dt)
{
    byte i;
    byte j;
    byte n;
    byte load_id;
    bool load_done;
    float alpha;
    layer *l;

    if (image != NULL) {
        strcpy(Slot[slot].Image, image);
        Slot[slot].State = SLOT_CHANGING_IMAGE;
    } else {
        load_done = false;
        for (i = 0; i < TITLE_NUM_SLOTS; i++) {
            if (Slot[i].State == SLOT_LOADING) {
                /* note: load_id is set here alone; without it load_done stays false */
                load_done = backdrop_GetFinishedLoad(&load_id);
                break;
            }
        }

        for (n = 0; n < TITLE_NUM_SLOTS; n++) {
            i = (byte)((CurSlot + n) % TITLE_NUM_SLOTS);
            switch (Slot[i].State) {
            case SLOT_CHANGING_IMAGE:
                if (Slot[i].Alpha > 0.0f) {
                    Slot[i].Alpha -= dt;
                }
                if (Slot[i].Alpha <= 0.0f) {
                    Slot[i].Alpha = 0.0f;
                    Slot[i].LoadId = backdrop_StartReload(Slot[i].Backdrop, Slot[i].Image);
                    Slot[i].Loaded = false;
                    Slot[i].State = SLOT_LOADING;
                }
                break;
            case SLOT_LOADING:
                /* note: this finds the first slot with the load's id, whatever its state, and all ids
                   are 0 in this build: it is always slot 0, and the others stay in SLOT_LOADING */
                if (load_done == true) {
                    for (j = 0; j < TITLE_NUM_SLOTS; j++) {
                        if (Slot[j].LoadId == load_id) {
                            Slot[j].Loaded = true;
                            Slot[j].State = SLOT_FADING_IN;
                            Slot[j].IsEmpty = strcmp(Slot[j].Image, "empty") == 0;
                            break;
                        }
                    }
                }
                break;
            case SLOT_FADING_OUT:
                Slot[i].Alpha -= dt;
                if (Slot[i].Alpha < 0.0f) {
                    Slot[i].Alpha = 0.0f;
                    Slot[i].State = SLOT_IDLE;
                }
                break;
            case SLOT_FADING_IN:
                Slot[i].Alpha += dt;
                if (Slot[i].Alpha > 1.0f) {
                    Slot[i].Alpha = 1.0f;
                    Slot[i].State = SLOT_IDLE;
                }
                break;
            case SLOT_IDLE:
                break;
            default:
                _assert("FALSE", TITLE_C_FILE, 2760);
                break;
            }
        }

        for (i = 0; i < TITLE_NUM_SLOTS; i++) {
            l = backdrop_GetLayer(Slot[i].Backdrop);
            l->flags &= ~(LAYER_TRANSLUCENT | LAYER_COLORED);
            alpha = Slot[i].Alpha * Slot[i].Fade;
            if (alpha > 0.0f && alpha < 1.0f) {
                l->flags |= LAYER_TRANSLUCENT | LAYER_COLORED;
            }
            l->a = (uchar)(int)(alpha * 255.0f);
            layer_util_SetLayerVisible(LayerPool, l, l->a != 0);
        }
    }
}

/* While the carousel turns, moves SlotSpin on by dt / 1.2717 in the direction SlotSpinDir and stops
   at 0 or 1, both of which leave SlotSpin 0. Fades the texts of the slots out to the middle of the
   turn and in again, and there, once until SlotRelabelled is cleared, makes the slot that comes to
   the front the current one and prints the entries of menu for it. SlotTextAlpha gets the texts'
   opacity, 1 where nothing turns. */
void __cdecl title_SpinSlots(title_menu *menu, float dt)
{
    float text_alpha = 1.0f;
    byte i;

    if (SlotSpinDir != 0.0f) {
        SlotSpin += SlotSpinDir * dt / 1.2717f;
        if (SlotSpin <= 0.0f) {
            SlotSpin = SlotSpinDir = 0.0f;
        } else if (SlotSpin >= 1.0f) {
            SlotSpin = SlotSpinDir = 0.0f;
        }
        text_alpha = math_utility_EaseInOut(1.0f - (SlotSpin > 0.5f ? 1.0f - SlotSpin : SlotSpin) * 2.0f);
        for (i = 0; i < 4; i++) {
            fonts_SetLayerAlpha(MENU_FONT, i, (uchar)(int)(text_alpha * 254.0f));
        }
        if (((SlotSpin > 0.5f && SlotSpinDir > 0.0f) || (SlotSpin < 0.5f && SlotSpinDir < 0.0f))
            && !SlotRelabelled) {
            CurSlot = title_SetSlotEntries(menu);
            title_PrintMenuEntries(menu, 0xf, false);
            SlotRelabelled = true;
        }
    }
    SlotTextAlpha = text_alpha;
}

/* Sets the texts of the first four entries of menu, without printing them: the front slot's name and
   rank, then the names of the two other slots. Prints the front slot's medal counts and returns the
   front slot, which follows from SlotTurn. */
uchar __cdecl title_SetSlotEntries(title_menu *menu)
{
    sbyte slot;
    uchar medals[MAX_LEVELS];

    slot = (TITLE_NUM_SLOTS - SlotTurn) % TITLE_NUM_SLOTS;
    menu->Entry[0] = Slot[slot].Name;
    menu->Entry[1] = TextResource_GetText(Slot[slot].Rank + TEXT_RANK_NAMES);
    menu->Entry[2] = Slot[(slot + 1) % TITLE_NUM_SLOTS].Name;
    menu->Entry[3] = Slot[(slot + 2) % TITLE_NUM_SLOTS].Name;
    if (Slot[slot].SavedGame != NULL) {
        load_save_UnpackMedals(Slot[slot].SavedGame, medals);
        title_PrintMedals(medals);
    } else {
        title_PrintMedals(NULL);
    }
    return slot;
}

/* Places and scales the slots for the carousel turned by pos, in whole turns: on an ellipse, a third
   of a turn apart, the front one at the smallest y and in full size. The slots' backdrops have to exist. */
void __cdecl title_PlaceSlots(float pos)
{
    uint i;
    layer *l;

    /* turning forward, SlotTurn already counts the step that is still under way */
    if (SlotSpinDir > 0.0f) {
        pos -= 0.33333334f;
    }
    for (i = 0; i < TITLE_NUM_SLOTS; i++) {
        l = backdrop_GetLayer(Slot[i].Backdrop);
        /* note: 2.0944057 is not quite a third of a circle, 2.0943951 */
        Slot[i].X = (short)(int)(sin((pos + 0.5f) * 2.0f * PI + (float)i * 2.0944057f) * 180.0 - 128.0);
        Slot[i].Y = (short)(int)(cos((pos + 0.5f) * 2.0f * PI + (float)i * 2.0944057f) * 140.0 - 20.0);
        Slot[i].Scale = (float)(cos(2.0f * pos * PI + (float)i * 2.0944057f) * 0.37f + 1.0 - 0.37f);
        l->x = (float)Slot[i].X + (1.0f - Slot[i].Scale * 640.0f / 640.0f) * 0.5f * 256.0f;
        l->y = (float)Slot[i].Y + (1.0f - Slot[i].Scale) * 0.5f * 160.0f;
        l->scale_x = Slot[i].Scale * 640.0f / 640.0f;
        l->scale_y = Slot[i].Scale;
    }
}

/* Sets an opacity, 0 to 1: with text, of the menu's entries 2 to 4, and with slots, of the
   carousel's slots, as the Fade that title_UpdateSlots applies. Of the slots, the current one takes
   part only with current, and the others only without current_only. */
void __cdecl title_FadeSlots(float alpha, bool slots, bool text, bool current, bool current_only)
{
    byte i;

    if (text) {
        for (i = 2; i < 5; i++) {
            fonts_SetLayerAlpha(MENU_FONT, i, (uchar)(int)(alpha * 254.0f));
        }
    }
    if (slots) {
        for (i = 0; i < TITLE_NUM_SLOTS; i++) {
            if ((i != CurSlot || current) && (i == CurSlot || !current_only)) {
                Slot[i].Fade = alpha;
            }
        }
    }
}

/* Counts the gold, silver and bronze medals in medal_array, which holds one for each level, and
   prints the three counts, with a shadow, and the medals' glyphs, all fully transparent:
   title_SetMedalsAlpha shows them. NULL prints zeros. */
void __cdecl title_PrintMedals(uchar *medal_array)
{
    uchar counts[4];
    char text[64];
    byte i;

    counts[MEDAL_NONE] = counts[MEDAL_BRONZE] = counts[MEDAL_SILVER] = counts[MEDAL_GOLD] = 0;
    if (medal_array != NULL) {
        for (i = 0; i < MAX_LEVELS; i++) {
            if (medal_array[i] > MEDAL_GOLD) {
                _assert("medal_array[i] <= MEDAL_GOLD", TITLE_C_FILE, 2900);
            }
            counts[medal_array[i]]++;
        }
    }
    sprintf(text, "~%d\n\n~~~~~~~~~%d\n\n~~~~~~~~%d", counts[MEDAL_GOLD], counts[MEDAL_SILVER],
            counts[MEDAL_BRONZE]);
    fonts_Print(TEXT_FONT, "\4\n\n\n\3\n\n\n\2", 1, -180, -127);
    fonts_Print(TEXT_FONT, text, 2, -188, -127);
    fonts_Print(TEXT_FONT, text, 3, -187, -125);
    layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(TEXT_FONT, 1), 15);
    layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(TEXT_FONT, 2), 10);
    layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(TEXT_FONT, 3), 12);
    fonts_SetLayerColor(TEXT_FONT, 1, OffWhiteColor);
    fonts_SetLayerColor(TEXT_FONT, 2, OffWhiteColor);
    fonts_SetLayerColor(TEXT_FONT, 3, BlackColor);
    fonts_SetLayerScale(TEXT_FONT, 1, 1.0f);
    fonts_SetLayerScale(TEXT_FONT, 2, 1.2f);
    fonts_SetLayerScale(TEXT_FONT, 3, 1.2f);
    title_SetMedalsAlpha(0.0f);
}

/* Sets the opacity, 0 to 1, of what title_PrintMedals printed. */
void __cdecl title_SetMedalsAlpha(float alpha)
{
    uchar a;

    a = (uchar)(int)(alpha * 254.0f);
    fonts_SetLayerAlpha(TEXT_FONT, 1, a);
    fonts_SetLayerAlpha(TEXT_FONT, 2, a);
    fonts_SetLayerAlpha(TEXT_FONT, 3, a);
}

/* Sets up what the menu and the tally screen share: the view, three layer pools, the
   three fonts with their text layers in two of them, the typewriter of the biographies, the gold reflection
   material, the object directory, the speech package and the shadows' materials. */
void __cdecl title_InitScreen(void)
{
    View.lights = NULL;
    View.front_layers = NULL;
    View.back_layers = NULL;
    View.width = game_boot_config.display.width; /* always 640 by 480 in the original, and still so for the menu */
    View.height = game_boot_config.display.height;
    View.center_x = game_boot_config.display.width / 2;
    View.center_y = game_boot_config.display.height / 2;
    View.fov = 45.0f;
    View.near_clip = 0.1171875f;
    View.far_clip = 93.75f;
    hal_EnableClear(false);
    hal_SetDitherMode(0);
    FUN_00573d40();
    hal_mtx_SetIdentity(&View.matrix);
    LayerPool = layer_util_CreatePool(64);
    BackPool = layer_util_CreatePool(8);
    FrontPool = layer_util_CreatePool(8);
    game_frame_count = 0;
    tex_anim_Init(4);
    RefMat = craft_fx_LoadReflectionMap("frontend/gold_TM");
    if (RefMat == HAL_MATERR) {
        _assert("RefMat != HAL_MATERR", TITLE_C_FILE, 2972);
    }

    fonts_LoadFX(true);
    fonts_LoadFont(LayerPool, MENU_FONT, 13, 32);
    fonts_LoadFont(LayerPool, TEXT_FONT, 17, 1024);
    fonts_LoadFont(FrontPool, SUBTITLE_FONT, 8, 512);
    fonts_AddLayersToPool(SUBTITLE_FONT, 20);
    fonts_SetLayerColor(MENU_FONT, MENU_LAYER_ENTRY_SHADOW, BlackColor);
    fonts_SetLayerColor(MENU_FONT, MENU_LAYER_TITLE_SHADOW, BlackColor);
    fonts_SetLayerColor(MENU_FONT, MENU_LAYER_NEW_TITLE_SHADOW, BlackColor);
    fonts_AddLayersToPool(TEXT_FONT, 20);
    fonts_AddLayersToPool(MENU_FONT, 20);
    layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(MENU_FONT, MENU_LAYER_ENTRY_SHADOW), 25);
    layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(MENU_FONT, MENU_LAYER_TITLE_SHADOW), 25);
    layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(MENU_FONT, MENU_LAYER_NEW_TITLE_SHADOW), 25);
    fonts_SetIndentCallback(title_GetBioIndent);
    BioGlow = fonts_CreateGlow(TEXT_FONT, 40, 14, -264, -128, 180, 1.35f);
    fonts_SetLayerColor(TEXT_FONT, 14, OffWhiteColor);
    fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);

    object_Init();
    SpeechLoadPackage(0, current_game.Volumes[VOICE_VOLUME]);
    VoiceQueue = NULL;
    backdrop_CreateShadowMats(150.0f);
    backdrop_Init(5);
}

/* Ends a title screen's use of the backdrops and, with free_speech, releases the speech package. */
void __cdecl title_ExitScreen(bool free_speech)
{
    backdrop_Exit();
    if (free_speech) {
        SpeechFreePackage();
    }
}

/* Loads the menu's sound group and song, sets the volumes of effects and music, and switches the
   reverb on. The song is not started. */
void __cdecl title_InitMenuSound(void)
{
    audio_PushGroup(SOUND_GROUP_TITLE);
    audio_LoadSong(game_thread_id, SONG_ROGUETITLE);
    sndVolume(MAX_VOLUME, 50, SND_FX_VOLGROUPS);
    sndVolume(120, 50, SND_MUSIC_VOLGROUPS);
    MenuReverb.buf_size = 160;
    MenuReverb.ref_num = 1;
    MenuReverb.ref_off[0] = 155;
    MenuReverb.ref_vol[0] = 120;
    MenuReverb.fb_vol = 65;
    MenuReverb.filter = 1;
    MenuReverb.filter_coef[0] = 1310;
    MenuReverb.filter_coef[1] = 3932;
    MenuReverb.filter_coef[2] = 6553;
    MenuReverb.filter_coef[3] = 2048;
    sndActivateReverb(&MenuReverb);
}

/* Puts the parts layer_4 to layer_0 of ControllerModel at the head of view's nodes, all with one
   matrix: scale, 0 to 1, is the size, which also turns the model once about z as it goes from 0 to 1,
   time sways it, and wobble, 0 to 1, turns it once more, smallest halfway. Does nothing up to a scale
   of 0.05.
   note: nothing in the program sets ControllerModel. */
void __cdecl title_DrawControllerModel(hal_view *view, float scale, float time, float wobble)
{
    hal_matrix mtx;
    hal_node *tn;
    float pulse;
    byte i;
    char node_name[12];

    if (scale > 0.05f) {
        hal_mtx_SetScale(&mtx, scale * 0.75f, scale * 0.75f, scale * 0.75f);
        pulse = math_utility_EaseInOut(wobble);
        if (pulse > 0.5f) {
            pulse = 1.0f - pulse;
        }
        pulse = 1.0f - pulse / 1.4f;
        hal_mtx_Scale(&mtx, pulse, pulse, pulse);
        hal_mtx_RotateX(&mtx, (float)(sin(time / 29.0f) * 3.5 + 90.0));
        hal_mtx_RotateY(&mtx, (float)(sin(time / 37.0f) * 3.5));
        hal_mtx_RotateZ(&mtx, math_utility_EaseInOut(scale) * 360.0f);
        hal_mtx_RotateZ(&mtx, math_utility_EaseInOut(wobble) * 360.0f);
        hal_mtx_Translate(&mtx, 0.0f, 0.5f, 15.0f);
        for (i = 0; i < 5; i++) {
            sprintf(node_name, "layer_%d", 4 - i);
            tn = object_FindTNode(ControllerModel, node_name, NULL);
            if (tn == NULL) {
                _assert("tn", TITLE_C_FILE, 3194);
            }
            tn->matrix = mtx;
            tn->next = view->nodes;
            if (tn->next != NULL) {
                tn->next->prev = tn;
            }
            tn->prev = NULL;
            view->nodes = tn;
        }
    }
}

/* Turns a Rebel logo over every slot of the carousel that is marked empty, and puts the
   logos at the head of SlotLogoNodes. The slot's size and opacity and scale give the logo's size; one
   that comes out at 0.005 or less is left out. Does nothing up to a scale of 0.05. The logos turn by
   time, in the original by the call; view and time are not used.
   note: a logo is drawn from the slot's own RebelLogo, and nothing in the program makes more than the
   first of the three. */
void __cdecl title_DrawSlotLogos(hal_view *view, float scale, float time)
{
    byte i;
    hal_node *node;
    hal_matrix *mtx;
    float logo_scale;
    float angle;
    float x;
    float y;
    float frames; /* how many thirtieths of a second the frame is */

    if (scale > 0.05f) {
        frames = frame_time_Frames(frame_time_GetStep());
        for (i = 0; i < TITLE_NUM_SLOTS; i++) {
            if (Slot[i].IsEmpty) {
                logo_scale = scale * 0.4f * Slot[i].Scale * Slot[i].Alpha * Slot[i].Fade;
                if (logo_scale > 0.005f) {
                    x = ((float)Slot[i].X + 128.0f) * 0.0352f;
                    y = ((float)Slot[i].Y + 160.0f) * 0.02842f - 2.3f;
                    node = RebelLogo[i]->parts;
                    mtx = &node->matrix;
                    hal_mtx_SetScale(mtx, logo_scale, logo_scale, logo_scale);
                    hal_mtx_RotateX(mtx, 180.0f);
                    Slot[i].LogoAngle += (Slot[i].Scale / 2.0f + 2.0f) * frames;
                    angle = (float)(fmod(Slot[i].LogoAngle, 180.0) - 90.0);
                    Slot[i].LogoAngle += math_utility_EaseInOut((float)(fabs(angle) / 90.0)) * 3.5f * frames;
                    hal_mtx_RotateY(mtx, angle);
                    hal_mtx_RotateZ(mtx, 180.0f);
                    hal_mtx_Translate(mtx, x, y, 15.0f);
                    node->next = SlotLogoNodes;
                    if (SlotLogoNodes != NULL) {
                        node->next->prev = node;
                    }
                    node->prev = NULL;
                    SlotLogoNodes = node;
                }
            }
        }
    }
}

/* Builds menu menu_id (a MENU_ value) in MenuData, prints it and returns MenuData, which each
   call fills again. player is whose options the on/off entries show, but for those of the whole
   game's flags. flags are title_RunMenu's; only TITLE_FLAG_CHOOSE_LANGUAGE is read, which leaves the
   way back out of the language menu. The entries and the two shadows are printed with alpha 0, the
   title is not. */
title_menu *__cdecl title_SetupMenuData(uchar menu_id, uchar player, uchar flags)
{
    uchar i;
    layer *title_layer;
    char *name;
    char *heading;

    MenuData.Id = MenuData.Back = menu_id;
    MenuData.Y = 40;
    MenuData.TitleFade = 0.0f;
    MenuData.NextTitle = NULL;
    for (i = 0; i < TITLE_MAX_ENTRIES; i++) {
        MenuData.EntryPos[i].x = 0;
        MenuData.EntryPos[i].y = 0;
        MenuData.EntryScale[i] = 1.0f;
    }
    MenuData.TitleX = MenuData.TitleY = 0;
    MenuData.Selected = 0;
    i = 0;

    switch (menu_id) {
    case MENU_MAIN:
        MenuData.Title = "";
        MenuData.Y = 165;
        MenuData.Entry[i] = TextResource_GetText(TEXT_START);
        MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
        MenuData.EntryArg[i] = MENU_SELECT_GAME;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_OPTIONS);
        MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
        MenuData.EntryArg[i] = MENU_OPTIONS;
        i++;
        MenuData.EntryPos[0].x = -156;
        MenuData.EntryPos[1].x = -143;
        break;

    case MENU_SELECT_GAME:
        MenuData.Title = TextResource_GetText(TEXT_SELECT_GAME);
        MenuData.Y = -35;
        /* title_SetSlotEntries gives the first four their texts */
        MenuData.Entry[i] = "";
        MenuData.Action[i] = MENU_ACTION_PLAY_SLOT;
        i++;
        MenuData.Entry[i] = "";
        MenuData.Action[i] = MENU_ACTION_NONE;
        i++;
        MenuData.Entry[i] = "";
        MenuData.Action[i] = MENU_ACTION_NONE;
        i++;
        MenuData.Entry[i] = "";
        MenuData.Action[i] = MENU_ACTION_NONE;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_ERASE_GAME);
        MenuData.Action[i] = MENU_ACTION_ERASE_GAME;
        i++;
        title_SetSlotEntries(&MenuData);
        MenuData.EntryPos[2].x = -70;
        MenuData.EntryPos[3].x = 70;
        MenuData.EntryPos[0].y = 140;
        MenuData.EntryPos[1].y = 135;
        MenuData.EntryPos[2].y = 187;
        MenuData.EntryPos[3].y = 151;
        MenuData.EntryPos[4].y = 159;
        MenuData.EntryScale[0] = 0.9f;
        MenuData.EntryScale[1] = 0.6f;
        MenuData.EntryScale[2] = 0.6f;
        MenuData.EntryScale[3] = 0.6f;
        break;

    case MENU_OPTIONS:
        MenuData.Back = MENU_MAIN;
        MenuData.Title = TextResource_GetText(TEXT_OPTIONS);
        if ((current_game.Cheats[0] & CHEAT_CONCERT_HALL) != 0
            || (current_game.Cheats[0] & CHEAT_AT_THE_MOVIES) != 0) {
            MenuData.Entry[i] = TextResource_GetText(TEXT_BIOGRAPHIES);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_BIOGRAPHY;
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_HIGH_SCORES);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_HIGH_SCORES;
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_SHOWROOM);
            MenuData.Action[i] = MENU_ACTION_SHOWROOM;
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_PASSCODE);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_PASSCODE;
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_GAME_SETTINGS);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_SETTINGS;
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_AUDIO);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_AUDIO;
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
            MenuData.Action[i] = MENU_ACTION_BACK;
            i++;
            MenuData.Y = 20;
            MenuData.TitleY = 10;
            MenuData.EntryPos[4].y = MenuData.EntryPos[5].y = MenuData.EntryPos[6].y =
                MenuData.EntryPos[7].y = 20;
        } else {
            MenuData.Entry[i] = TextResource_GetText(TEXT_BIOGRAPHIES);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_BIOGRAPHY;
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_HIGH_SCORES);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_HIGH_SCORES;
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_PASSCODE);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_PASSCODE;
            i++;
            MenuData.Entry[i] = "";
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_GAME_SETTINGS);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_SETTINGS;
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_AUDIO);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_AUDIO;
            i++;
            MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
            MenuData.Action[i] = MENU_ACTION_BACK;
            i++;
            MenuData.Y = 30;
            MenuData.TitleY = 10;
            MenuData.EntryPos[4].y = MenuData.EntryPos[5].y = MenuData.EntryPos[6].y =
                MenuData.EntryPos[7].y = -10;
        }
        break;

    case MENU_SETTINGS:
        MenuData.Back = MENU_OPTIONS;
        MenuData.Title = TextResource_GetText(TEXT_GAME_SETTINGS);
        i = title_AddOptionEntries(player, &MenuData, MENU_SETTINGS, i, 0);
        /* note: this menu does not show the line it writes here */
        name = TextResource_GetText(LanguageTexts[current_game.Language]);
        heading = TextResource_GetText(TEXT_LANGUAGE);
        sprintf(MenuHeading, "%s: %s", heading, name);
        if (load_save_IsPAL()) {
            MenuData.Entry[i] = TextResource_GetText(TEXT_LANGUAGE);
            MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
            MenuData.EntryArg[i] = MENU_LANGUAGE;
            i++;
        } else {
            MenuData.Entry[i] = "";
            i++;
        }
        MenuData.Entry[i] = TextResource_GetText(TEXT_RESET);
        MenuData.Action[i] = MENU_ACTION_RESET_OPTIONS;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
        MenuData.Action[i] = MENU_ACTION_BACK;
        i++;
        break;

    case MENU_HIGH_SCORES:
        MenuData.Back = MENU_OPTIONS;
        MenuData.Title = TextResource_GetText(TEXT_HIGH_SCORES);
        MenuData.Entry[i] = TextResource_GetText(TEXT_ERASE);
        MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
        MenuData.EntryArg[i] = MENU_ERASE_SCORES;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
        MenuData.Action[i] = MENU_ACTION_BACK;
        i++;
        MenuData.Y = -86;
        MenuData.EntryPos[0].x = -160;
        MenuData.EntryPos[0].y = 308;
        MenuData.EntryPos[1].x = 160;
        MenuData.EntryPos[1].y = 254;
        MenuData.Selected = 1;
        break;

    case MENU_BIOGRAPHY:
        MenuData.Back = MENU_OPTIONS;
        MenuData.Title = TextResource_GetText(Bios[BioIndex].Name);
        MenuData.Y = -40;
        if (BioIndex > 0) {
            MenuData.Entry[i] = "<<<";
            MenuData.Action[i] = MENU_ACTION_PREV_BIO;
            i++;
        } else {
            MenuData.Entry[i] = "";
            MenuData.Action[i] = MENU_ACTION_NONE;
            i++;
        }
        MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
        MenuData.Action[i] = MENU_ACTION_LEAVE_BIO;
        i++;
        if (BioIndex < main_frontend_GetLastBio(current_progress.max_level)) {
            MenuData.Entry[i] = ">>>";
            MenuData.Action[i] = MENU_ACTION_NEXT_BIO;
            i++;
        } else {
            MenuData.Entry[i] = "";
            MenuData.Action[i] = MENU_ACTION_NONE;
            i++;
        }
        MenuData.EntryPos[0].x = -160;
        MenuData.EntryPos[2].x = 160;
        MenuData.EntryPos[0].y = 267;
        MenuData.EntryPos[1].y = 231;
        MenuData.EntryPos[2].y = 195;
        MenuData.TitleX = Bios[BioIndex].TitleX + 160;
        MenuData.TitleY = -10;
        /* the arrow last chosen stays selected while it is there */
        MenuData.Selected = (BioSel != -1 && strlen(MenuData.Entry[BioSel]) != 0) ? BioSel : 1;
        break;

    case MENU_CONTROLS:
        MenuData.Back = MENU_OPTIONS;
        title_BuildControlsHeading(MenuHeading);
        MenuData.Title = MenuHeading;
        MenuData.Y = -90;
        MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
        MenuData.Action[i] = MENU_ACTION_BACK;
        i++;
        MenuData.EntryPos[0].y = 265;
        break;

    case MENU_AUDIO:
        MenuData.Back = MENU_OPTIONS;
        MenuData.Title = TextResource_GetText(TEXT_AUDIO);
        MenuData.Entry[i] = TextResource_GetText(TEXT_MUSIC_VOLUME);
        MenuData.Action[i] = MENU_ACTION_MUSIC_VOLUME;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_EFFECTS_VOLUME);
        MenuData.Action[i] = MENU_ACTION_EFFECTS_VOLUME;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_SPEECH_VOLUME);
        MenuData.Action[i] = MENU_ACTION_SPEECH_VOLUME;
        i++;
        i = title_AddOptionEntries(player, &MenuData, MENU_AUDIO, i, 0);
        MenuData.Entry[i] = "";
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_RESET);
        MenuData.Action[i] = MENU_ACTION_RESET_AUDIO;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
        MenuData.Action[i] = MENU_ACTION_BACK;
        i++;
        break;

    case MENU_PASSCODE:
        MenuData.Back = MENU_OPTIONS;
        MenuData.Title = TextResource_GetText(TEXT_PASSCODE);
        MenuData.Y = -25;
        MenuData.Entry[i] = PasscodeText;
        MenuData.Action[i] = MENU_ACTION_EDIT_PASSCODE;
        i++;
        strcpy(MenuData.Entry[0], "--------");
        MenuData.Entry[i] = "";
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_ENTER_PASSCODE);
        MenuData.Action[i] = MENU_ACTION_ENTER_PASSCODE;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
        MenuData.Action[i] = MENU_ACTION_LEAVE_PASSCODE;
        i++;
        MenuData.EntryScale[0] = 1.4f;
        MenuData.EntryPos[2].y = 142;
        MenuData.EntryPos[3].x = -4;
        MenuData.EntryPos[3].y = 165;
        break;

    case MENU_LANGUAGE:
        MenuData.Back = MENU_SETTINGS;
        MenuData.Title = TextResource_GetText(TEXT_LANGUAGE);
        MenuData.Entry[i] = TextResource_GetText(TEXT_LANGUAGE_NAMES);
        MenuData.Action[i] = MENU_ACTION_SET_LANGUAGE;
        MenuData.EntryArg[i] = 0;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_LANGUAGE_NAMES + 1);
        MenuData.Action[i] = MENU_ACTION_SET_LANGUAGE;
        MenuData.EntryArg[i] = 1;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_LANGUAGE_NAMES + 2);
        MenuData.Action[i] = MENU_ACTION_SET_LANGUAGE;
        MenuData.EntryArg[i] = 2;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_LANGUAGE_NAMES + 3);
        MenuData.Action[i] = MENU_ACTION_SET_LANGUAGE;
        MenuData.EntryArg[i] = 3;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_LANGUAGE_NAMES + 4);
        MenuData.Action[i] = MENU_ACTION_SET_LANGUAGE;
        MenuData.EntryArg[i] = 4;
        i++;
        if ((flags & TITLE_FLAG_CHOOSE_LANGUAGE) == 0) {
            MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
            MenuData.Action[i] = MENU_ACTION_BACK;
            i++;
        }
        break;

    case MENU_SHOWROOM:
        MenuData.Title = TextResource_GetText(TEXT_SHOWROOM);
        MenuData.Entry[i] = TextResource_GetText(TEXT_CONCERT_HALL);
        MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
        MenuData.EntryArg[i] = MENU_CONCERT_HALL;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_MOVIES);
        MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
        MenuData.EntryArg[i] = MENU_AT_THE_MOVIES;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
        MenuData.Action[i] = MENU_ACTION_BACK;
        i++;
        MenuData.EntryScale[0] = 0.9f;
        MenuData.EntryScale[1] = 0.9f;
        MenuData.EntryScale[2] = 0.9f;
        break;

    case MENU_CONCERT_HALL:
        MenuData.Title = "";
        MenuData.Back = MENU_SHOWROOM;
        MenuData.Entry[i] = "<<<";
        MenuData.Action[i] = MENU_ACTION_PREV_SONG;
        i++;
        MenuData.Entry[i] = SongNameText;
        MenuData.Action[i] = MENU_ACTION_PLAY_SONG;
        i++;
        MenuData.Entry[i] = ">>>";
        MenuData.Action[i] = MENU_ACTION_NEXT_SONG;
        i++;
        strcpy(MenuData.Entry[1], Songs[SongSel].Name);
        MenuData.EntryPos[0].x = -243;
        MenuData.EntryPos[0].y = 125;
        MenuData.EntryPos[1].y = 89;
        MenuData.EntryPos[2].x = 243;
        MenuData.EntryPos[2].y = 53;
        MenuData.EntryScale[0] = 0.9f;
        MenuData.EntryScale[1] = 0.9f;
        MenuData.EntryScale[2] = 0.9f;
        MenuData.Selected = 2;
        break;

    case MENU_AT_THE_MOVIES:
        MenuData.Title = "";
        MenuData.Entry[i] = TextResource_GetText(TEXT_BACK);
        MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
        MenuData.EntryArg[i] = MENU_SHOWROOM;
        i++;
        break;

    case MENU_ERASE_SCORES:
        MenuData.Back = MENU_HIGH_SCORES;
        name = TextResource_GetText(TEXT_HIGH_SCORES);
        heading = TextResource_GetText(TEXT_ERASE);
        sprintf(EraseHeading, "%s %s", heading, name);
        MenuData.Title = EraseHeading;
        MenuData.Y = 85;
        MenuData.Entry[i] = TextResource_GetText(TEXT_YES);
        MenuData.Action[i] = MENU_ACTION_ERASE_SCORES;
        i++;
        MenuData.Entry[i] = TextResource_GetText(TEXT_NO);
        MenuData.Action[i] = MENU_ACTION_OPEN_MENU;
        MenuData.EntryArg[i] = MENU_HIGH_SCORES;
        i++;
        MenuData.EntryPos[0].x = -128;
        MenuData.EntryPos[0].y = 0;
        MenuData.EntryPos[1].x = 128;
        MenuData.EntryPos[1].y = -36;
        MenuData.Selected = 1;
        break;
    }

    MenuData.NumEntries = i;
    if (i > TITLE_MAX_ENTRIES) {
        _assert("i <= TITLE_MAX_ENTRIES", TITLE_C_FILE, 3565);
    }

    /* an entry without a text is a gap */
    MenuData.Enabled = 0;
    for (i = 0; i < MenuData.NumEntries; i++) {
        if (strlen(MenuData.Entry[i]) != 0) {
            MenuData.Enabled |= 1 << i;
        }
    }
    while ((MenuData.Enabled & (1 << MenuData.Selected)) == 0
           || MenuData.Action[MenuData.Selected] == MENU_ACTION_NONE) {
        MenuData.Selected++;
    }

    for (i = 0; i < MenuData.NumEntries; i++) {
        if ((MenuData.Enabled & (1 << i)) != 0) {
            MenuData.EntryPos[i].y += MenuData.Action[i] == MENU_ACTION_BACK ? 18 : 0;
        }
    }

    title_PrintMenuEntries(&MenuData, (1 << MenuData.NumEntries) - 1, true);

    fonts_Print(MENU_FONT, MenuData.Title, MENU_LAYER_TITLE, MenuData.TitleX + SCREEN_LEFT,
                -2 * MENU_LINE_HEIGHT - MenuData.NumEntries * MENU_LINE_HEIGHT / 2 + MenuData.Y
                    + MenuData.TitleY);
    fonts_SetLayerColor(MENU_FONT, MENU_LAYER_TITLE, GoldColor);
    title_layer = fonts_GetLayer(MENU_FONT, MENU_LAYER_TITLE);
    MenuData.TitleLayerX = title_layer->x;
    MenuData.TitleLayerY = title_layer->y;

    /* title_UpdateMenu copies the selected entry's and the title's layers over the two shadows */
    MenuData.HiliteOffset = 0.0f;
    fonts_Print(MENU_FONT, MenuData.Entry[0], MENU_LAYER_ENTRY_SHADOW,
                (short)(SCREEN_LEFT + MenuData.HiliteOffset + MenuData.EntryPos[0].x),
                (short)(-(MenuData.NumEntries * MENU_LINE_HEIGHT / 2) + MenuData.Y
                        + MenuData.HiliteOffset * 5.0f / 6.0f + MenuData.EntryPos[0].y));
    fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_ENTRY_SHADOW, 0);
    fonts_Print(MENU_FONT, MenuData.Title, MENU_LAYER_TITLE_SHADOW, MenuData.TitleX + SCREEN_LEFT,
                -2 * MENU_LINE_HEIGHT - MenuData.NumEntries * MENU_LINE_HEIGHT / 2 + MenuData.Y
                    + MenuData.TitleY);
    fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE_SHADOW, 0);
    return &MenuData;
}

/* Prints the menu's entries whose bits are set in mask, bit 0 for the first, each in the text layer
   of its own number and at its own scale, and keeps where the layers came to lie in EntryX and
   EntryY. hide sets their alpha to 0.
   note: title_SetupMenuData's mask has the entries with an empty text too, and fonts_SetLayerScale reads
   the offset of a layer's last glyph without a check. */
void __cdecl title_PrintMenuEntries(title_menu *menu, uint mask, bool hide)
{
    uint i;
    layer *entry_layer;

    for (i = 0; i < menu->NumEntries; i++) {
        if ((mask & (1 << i)) != 0) {
            fonts_Print(MENU_FONT, menu->Entry[i], (ushort)i, menu->EntryPos[i].x + SCREEN_LEFT,
                        (short)(i * MENU_LINE_HEIGHT - menu->NumEntries * MENU_LINE_HEIGHT / 2
                                + menu->Y + menu->EntryPos[i].y));
            fonts_SetLayerScale(MENU_FONT, (ushort)i, menu->EntryScale[i]);
            if (hide == true) {
                fonts_SetLayerAlpha(MENU_FONT, (ushort)i, 0);
            }
            entry_layer = fonts_GetLayer(MENU_FONT, (ushort)i);
            menu->EntryX[i] = entry_layer->x;
            menu->EntryY[i] = entry_layer->y;
        }
    }
}

/* Appends the on/off entries OptionToggles has for menu menu_id and group, from entry first on, each
   with the text of what choosing it does (SetText, such as "AUTOROLL_OFF", while its bit is set), and
   returns the index after the last one. A toggle with Global set is for a bit of current_game.Flags, any
   other one for a bit of the player's options. The toggle of GAME_FLAG_HIGH_RES, global bit 0, is left out
   while current_game.expansion_pak is 0. */
uchar __cdecl title_AddOptionEntries(uchar player, title_menu *menu, uchar menu_id, uchar first,
                                     uchar group)
{
    uint num_toggles = sizeof(OptionToggles) / sizeof(OptionToggles[0]);
    uint i;
    char *text;

    for (i = 0; i < num_toggles; i++) {
        if (OptionToggles[i].Bit == 0 && OptionToggles[i].Global != 0
            && current_game.expansion_pak == 0) {
            continue;
        }
        if (OptionToggles[i].Menu == menu_id && group == OptionToggles[i].Group) {
            if (OptionToggles[i].Global == 0) {
                text = TextResource_GetText(
                    (current_game.Options[player] & (1 << OptionToggles[i].Bit)) != 0
                        ? OptionToggles[i].SetText
                        : OptionToggles[i].ClearText);
            } else {
                text = TextResource_GetText((current_game.Flags & (1 << OptionToggles[i].Bit)) != 0
                                                ? OptionToggles[i].SetText
                                                : OptionToggles[i].ClearText);
            }
            menu->Entry[first] = text;
            menu->Action[first] = MENU_ACTION_TOGGLE_OPTION;
            menu->EntryArg[first] = i;
            first++;
        }
    }
    return first;
}

/* Leaves the menu without entries; what is printed of it stays. */
void __cdecl title_ClearMenu(title_menu *menu)
{
    menu->NumEntries = 0;
    menu->Enabled = 0;
}

/* Sets a menu's text layers for this frame, with fade from 0 (gone) to 1 (there). The enabled entries get
   their colors: the selected one pulses, and in the select-game menu the rank below the player's name
   pulses with it. With set_alpha they also get the alpha of fade, and with slide too they come in from
   the left and the right in turn. slide, with set_alpha or without, brings the title in from the right,
   and in the biography menu sets the background's shade. The shadows follow the title and the selected
   entry until the entry's shadow has moved out to its full offset and fade is 1; their alpha and the
   title's are set every time. */
void __cdecl title_UpdateMenu(title_menu *menu, float dt, float fade, bool set_alpha, bool slide)
{
    layer *text_layer;
    layer *src_layer;
    layer *back_layer;
    uchar *color;
    uchar pulse_color[3];
    short red;
    short green;
    short blue;
    short alpha;
    ushort i;
    bool from_left;
    float slide_dist;
    float shade;

    menu->Pulse += dt * 2.0f;
    red = (short)(GoldColor[0] + sin(menu->Pulse * PI + PI) * fade * 20.0 - 20.0);
    green = (short)(GoldColor[1] + sin(menu->Pulse * PI + PI) * fade * 55.0 - 55.0);
    /* note: the other two swing below the gold, this one around it; the test for 0 catches it */
    blue = (short)(GoldColor[2] + sin(menu->Pulse * PI + PI) * fade * 10.0);
    red = (short)(red < 0 ? 0 : (red > 255 ? 255 : red));
    green = (short)(green < 0 ? 0 : (green > 255 ? 255 : green));
    blue = (short)(blue < 0 ? 0 : (blue > 255 ? 255 : blue));
    pulse_color[0] = (uchar)red;
    pulse_color[1] = (uchar)green;
    pulse_color[2] = (uchar)blue;

    from_left = false;
    slide_dist = 250.0f;
    alpha = (short)(math_utility_EaseInOut(fade) * MENU_ALPHA);
    if (slide == true) {
        text_layer = fonts_GetLayer(MENU_FONT, MENU_LAYER_TITLE);
        text_layer->x = math_utility_EaseInOut(1.0f - fade) * (from_left ? -1.0f : 1.0f) * slide_dist
                        + menu->TitleLayerX;
        slide_dist += 50.0f;
        from_left = !from_left;
        if (menu->Id == MENU_BIOGRAPHY) {
            shade = (1.0f - math_utility_EaseInOut(BioSwitching ? 1.0f : fade) / 1.75f) * 255.0f;
            back_layer = backdrop_GetLayer(Background);
            back_layer->flags |= LAYER_COLORED;
            back_layer->r = (uchar)shade;
            back_layer->g = (uchar)shade;
            back_layer->b = (uchar)shade;
            back_layer->a = 255;
        }
    }

    for (i = 0; i < menu->NumEntries; i++) {
        if (menu->Enabled & (1 << i)) {
            color = DarkGoldColor;
            if (i == menu->Selected) {
                color = pulse_color;
            }
            if (menu->Action[i] == MENU_ACTION_NONE) {
                color = GoldColor;
            }
            if (menu->Id == MENU_SELECT_GAME && menu->Selected == 0 && i == 1) {
                color = pulse_color;
            }
            fonts_SetLayerColor(MENU_FONT, i, color);
            if (set_alpha == true) {
                fonts_SetLayerAlpha(MENU_FONT, i, (uchar)alpha);
                if (slide == true) {
                    text_layer = fonts_GetLayer(MENU_FONT, i);
                    text_layer->x = math_utility_EaseInOut(1.0f - fade) * (from_left ? -1.0f : 1.0f) * slide_dist
                                    + menu->EntryX[i];
                    from_left = !from_left;
                    slide_dist += 50.0f;
                }
            }
        }
    }

    if (menu->HiliteOffset < MENU_SHADOW_OFFSET || fade < 1.0f) {
        menu->HiliteOffset += dt * 14.0f;
        if (menu->HiliteOffset >= MENU_SHADOW_OFFSET) {
            menu->HiliteOffset = MENU_SHADOW_OFFSET;
        }
        text_layer = fonts_GetLayer(MENU_FONT, MENU_LAYER_TITLE_SHADOW);
        src_layer = fonts_GetLayer(MENU_FONT, MENU_LAYER_TITLE);
        gsys_memcpy(text_layer, src_layer, sizeof(layer));
        text_layer->x = MENU_SHADOW_OFFSET * fade + src_layer->x;
        text_layer->y = MENU_SHADOW_OFFSET * fade + src_layer->y;
        memcpy(&text_layer->r, BlackColor, sizeof(BlackColor));

        text_layer = fonts_GetLayer(MENU_FONT, MENU_LAYER_ENTRY_SHADOW);
        src_layer = fonts_GetLayer(MENU_FONT, menu->Selected);
        gsys_memcpy(text_layer, src_layer, sizeof(layer));
        text_layer->x = src_layer->x + menu->HiliteOffset;
        text_layer->y = src_layer->y + menu->HiliteOffset;
        memcpy(&text_layer->r, BlackColor, sizeof(BlackColor));
    }

    text_layer = fonts_GetLayer(MENU_FONT, menu->Selected);
    fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_ENTRY_SHADOW,
                        (uchar)(MENU_SHADOW_ALPHA * fade * (text_layer->a / 255.0f)));
    fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE_SHADOW, (uchar)(MENU_SHADOW_ALPHA * fade));
    fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE, (uchar)alpha);
}

/* Asks for another menu title, which title_UpdateMenuTitle fades in. Nothing happens while an earlier
   change is still fading. The text is kept by its address until the change is done. */
void __cdecl title_SetMenuTitle(title_menu *menu, char *title)
{
    if (menu->TitleFade == 0.0f) {
        menu->NextTitle = title;
    }
}

/* Takes the title change that title_SetMenuTitle asked for dt further: the old title and its shadow fade
   out in one second while the new ones fade in on two layers of their own, and at the end the new text
   is printed on the title's own layers. Nothing happens when no change is asked for. */
void __cdecl title_UpdateMenuTitle(title_menu *menu, float dt)
{
    layer *title_layer;

    if (menu->NextTitle != NULL && menu->TitleFade == 0.0f) {
        title_layer = fonts_GetLayer(MENU_FONT, MENU_LAYER_TITLE);
        fonts_Print(MENU_FONT, menu->NextTitle, MENU_LAYER_NEW_TITLE, SCREEN_LEFT, (short)title_layer->y);
        fonts_Print(MENU_FONT, menu->NextTitle, MENU_LAYER_NEW_TITLE_SHADOW, SCREEN_LEFT + MENU_SHADOW_OFFSET,
                    (short)(title_layer->y + MENU_SHADOW_OFFSET));
        fonts_SetLayerScale(MENU_FONT, MENU_LAYER_NEW_TITLE, 1.0f);
        fonts_SetLayerColor(MENU_FONT, MENU_LAYER_NEW_TITLE, GoldColor);
        menu->TitleFade = 1.0f;
    }
    if (menu->TitleFade > 0.0f) {
        menu->TitleFade -= dt;
        if (menu->TitleFade < 0.0f) {
            menu->TitleFade = 0.0f;
        }
        fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE, (uchar)(menu->TitleFade * MENU_ALPHA));
        fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE_SHADOW, (uchar)(menu->TitleFade * MENU_SHADOW_ALPHA));
        fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_NEW_TITLE, (uchar)((1.0f - menu->TitleFade) * MENU_ALPHA));
        fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_NEW_TITLE_SHADOW,
                            (uchar)((1.0f - menu->TitleFade) * MENU_SHADOW_ALPHA));
        if (menu->TitleFade == 0.0f) {
            title_layer = fonts_GetLayer(MENU_FONT, MENU_LAYER_TITLE);
            fonts_Print(MENU_FONT, menu->NextTitle, MENU_LAYER_TITLE, SCREEN_LEFT, (short)title_layer->y);
            /* note: title_layer->y is read again behind the call that prints on that layer */
            fonts_Print(MENU_FONT, menu->NextTitle, MENU_LAYER_TITLE_SHADOW, SCREEN_LEFT + MENU_SHADOW_OFFSET,
                        (short)(title_layer->y + MENU_SHADOW_OFFSET));
            fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE, MENU_ALPHA);
            fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_TITLE_SHADOW, MENU_SHADOW_ALPHA);
            fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_NEW_TITLE, 0);
            fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_NEW_TITLE_SHADOW, 0);
            menu->NextTitle = NULL;
        }
    }
}

/* Turns entries 2 to 4 of the select-game menu into the question "are you sure", yes and no, and prints
   them. Entry 0 gets the action given; select_yes selects yes, else no is selected. */
void __cdecl title_AddConfirmEntries(title_menu *menu, uchar action, bool select_yes)
{
    menu->Entry[CONFIRM_ENTRY_QUESTION] = TextResource_GetText(TEXT_ARE_YOU_SURE);
    menu->Entry[CONFIRM_ENTRY_YES] = TextResource_GetText(TEXT_YES);
    menu->Entry[CONFIRM_ENTRY_NO] = TextResource_GetText(TEXT_NO);
    menu->Action[0] = action;
    menu->Action[CONFIRM_ENTRY_QUESTION] = MENU_ACTION_NONE;
    menu->Action[CONFIRM_ENTRY_YES] = MENU_ACTION_NEW_GAME_YES;
    menu->Action[CONFIRM_ENTRY_NO] = MENU_ACTION_NEW_GAME_NO;
    menu->EntryPos[CONFIRM_ENTRY_QUESTION].x = 0;
    menu->EntryPos[CONFIRM_ENTRY_YES].x = -52;
    menu->EntryPos[CONFIRM_ENTRY_NO].x = 52;
    menu->EntryPos[CONFIRM_ENTRY_QUESTION].y = 152;
    menu->EntryPos[CONFIRM_ENTRY_YES].y = 162;
    menu->EntryPos[CONFIRM_ENTRY_NO].y = 126;
    menu->EntryScale[CONFIRM_ENTRY_QUESTION] = 1.0f;
    menu->EntryScale[CONFIRM_ENTRY_YES] = 0.8f;
    menu->EntryScale[CONFIRM_ENTRY_NO] = 0.8f;
    menu->Selected = select_yes ? CONFIRM_ENTRY_YES : CONFIRM_ENTRY_NO;
    menu->Enabled |= 0x1c;
    title_PrintMenuEntries(menu, 0x1c, false);
    menu->HiliteOffset = 0.0f;
}

/* Copies the menu to SavedMenu and makes its first three entries the question "are you sure", yes and no,
   with "no" selected and the menu's other entries disabled. The three are printed hidden. Returns the
   copy, which the next call overwrites. */
title_menu *__cdecl title_PushConfirmMenu(title_menu *menu)
{
    gsys_memcpy(&SavedMenu, menu, sizeof(title_menu));
    menu->Entry[0] = TextResource_GetText(TEXT_ARE_YOU_SURE);
    menu->Entry[1] = TextResource_GetText(TEXT_YES);
    menu->Entry[2] = TextResource_GetText(TEXT_NO);
    menu->Action[0] = MENU_ACTION_NONE;
    menu->Action[1] = MENU_ACTION_RESET_YES;
    menu->Action[2] = MENU_ACTION_RESET_NO;
    menu->EntryPos[0].x = 0;
    menu->EntryPos[1].x = -52;
    menu->EntryPos[2].x = 52;
    menu->EntryPos[0].y = 37;
    menu->EntryPos[1].y = 47;
    menu->EntryPos[2].y = 11;
    menu->EntryScale[0] = 1.1f;
    menu->EntryScale[1] = 0.9f;
    menu->EntryScale[2] = 0.9f;
    menu->Selected = 2;
    menu->Enabled = 0x7;
    title_PrintMenuEntries(menu, menu->Enabled, true);
    menu->HiliteOffset = 0.0f;
    return &SavedMenu;
}

/* Gives the select-game menu its own five entries back after title_AddConfirmEntries made three of them a
   question: the front slot's name and rank, the other two slots' names and "erase game". It selects the
   name and prints all five. */
void __cdecl title_ResetSelectGame(title_menu *menu)
{
    menu->Entry[4] = TextResource_GetText(TEXT_ERASE_GAME);
    title_SetSlotEntries(menu);
    menu->Action[0] = MENU_ACTION_PLAY_SLOT;
    menu->Action[2] = MENU_ACTION_NONE;
    menu->Action[3] = MENU_ACTION_NONE;
    menu->Action[4] = MENU_ACTION_ERASE_GAME;
    menu->EntryPos[2].x = -70;
    menu->EntryPos[3].x = 70;
    menu->EntryPos[4].x = 0;
    menu->EntryPos[2].y = 187;
    menu->EntryPos[3].y = 151;
    menu->EntryPos[4].y = 159;
    menu->EntryScale[2] = 0.6f;
    menu->EntryScale[3] = 0.6f;
    menu->EntryScale[4] = 1.0f;
    menu->Selected = 0;
    title_PrintMenuEntries(menu, 0x1f, false);
    menu->HiliteOffset = 0.0f;
}

/* Prints every on/off entry of the menu again with the text for its flag's present state: a flag of the
   game, or one of player's options. While SpeechOff is set, the entry of the subtitles has the
   text for subtitles off, whatever their flag says. */
void __cdecl title_UpdateOptionEntries(title_menu *menu, uchar player)
{
    uint i;
    uint opt;
    uchar is_set;

    for (i = 0; i < TITLE_MAX_ENTRIES; i++) {
        if (menu->Action[i] == MENU_ACTION_TOGGLE_OPTION) {
            opt = menu->EntryArg[i];
            if (OptionToggles[opt].Global == 1) {
                /* note: a byte, so a flag above bit 7 would always show as clear */
                is_set = (uchar)(current_game.Flags & (1 << OptionToggles[opt].Bit));
                if (OptionToggles[opt].Bit == GAME_FLAG_BIT_NO_SUBTITLES && SpeechOff) {
                    is_set = 1;
                }
                menu->Entry[i] = TextResource_GetText(is_set ? OptionToggles[opt].SetText
                                                             : OptionToggles[opt].ClearText);
                fonts_Print(MENU_FONT, menu->Entry[i], (ushort)i, SCREEN_LEFT,
                            (short)(i * MENU_LINE_HEIGHT - menu->NumEntries * MENU_LINE_HEIGHT / 2 + menu->Y));
            } else {
                menu->Entry[i] = TextResource_GetText(
                    current_game.Options[player] & (1 << OptionToggles[opt].Bit) ? OptionToggles[opt].SetText
                                                                                 : OptionToggles[opt].ClearText);
                fonts_Print(MENU_FONT, menu->Entry[i], (ushort)i, SCREEN_LEFT,
                            (short)(i * MENU_LINE_HEIGHT - menu->NumEntries * MENU_LINE_HEIGHT / 2 + menu->Y));
            }
        }
    }
}

/* Allocates the state of a backdrop swap with its tile mesh. Only Tiles is set: title_StartSwap fills in
   the rest. */
title_swap *__cdecl title_CreateSwap(void)
{
    title_swap *swap;

    swap = gsys_malloc(sizeof(title_swap), 0);
    if (swap == NULL) {
        _assert("swap", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 3971);
    }
    swap->Tiles = title_CreateSwapTiles();
    return swap;
}

/* Starts to swap the tiles of two backdrops, column by column, from the left or from the right at random,
   and builds the first strip. title_UpdateSwap does the rest. */
void __cdecl title_StartSwap(title_swap *swap, uint dir, backdrop *from, backdrop *to)
{
    (void)dir; /* note: never read, the direction is drawn here */
    swap->Dir = (uchar)(rand() & 1);
    swap->Pos = 0.0f;
    swap->From = from;
    swap->To = to;
    swap->LastColumn = SWAP_NO_COLUMN;
    title_BuildSwapTiles(swap);
}

/* Builds the strip of a backdrop swap for its present position, moves the position on by dt and exchanges
   the column that the strip has passed, tiles and materials, between the two backdrops. Returns true once
   the position is past the last column. */
bool __cdecl title_UpdateSwap(title_swap *swap, float dt)
{
    int width;
    int column;
    ushort row;
    ushort tmp;
    bool done;

    done = false;
    width = swap->From->Layer->width;
    title_BuildSwapTiles(swap);
    /* note: one column is exchanged a call, so a dt above 1/10.5 can leave columns out */
    swap->Pos += dt * 10.5f;
    switch (swap->Dir) {
    case SWAP_RIGHTWARD:
        column = (int)swap->Pos - 2;
        if (column != swap->LastColumn && column >= 0 && column < width) {
            for (row = 0; row < swap->From->Layer->height; row++) {
                tmp = swap->From->Layer->map[row * width + column];
                swap->From->Layer->map[row * width + column] = swap->To->Layer->map[row * width + column];
                swap->To->Layer->map[row * width + column] = tmp;
                tmp = swap->From->MaterialIDs[row * width + column];
                swap->From->MaterialIDs[row * width + column] = swap->To->MaterialIDs[row * width + column];
                swap->To->MaterialIDs[row * width + column] = tmp;
            }
            swap->LastColumn = column;
        }
        if (column >= swap->From->Layer->width) {
            done = true;
        }
        break;
    case SWAP_LEFTWARD:
        column = width - ((int)swap->Pos - 1);
        if (column != swap->LastColumn && column >= 0 && column < width) {
            for (row = 0; row < swap->From->Layer->height; row++) {
                tmp = swap->From->Layer->map[row * width + column];
                swap->From->Layer->map[row * width + column] = swap->To->Layer->map[row * width + column];
                swap->To->Layer->map[row * width + column] = tmp;
                tmp = swap->From->MaterialIDs[row * width + column];
                swap->From->MaterialIDs[row * width + column] = swap->To->MaterialIDs[row * width + column];
                swap->To->MaterialIDs[row * width + column] = tmp;
            }
            swap->LastColumn = column;
        }
        if (column < 0) {
            done = true;
        }
        break;
    }
    return done;
}

/* Allocates the mesh that shows the strip of a backdrop swap: a node, a mesh and 48 white quads with four
   vertices each. Vertices, materials and the rest of the texture coordinates come from
   title_BuildSwapTiles. */
title_swap_tiles *__cdecl title_CreateSwapTiles(void)
{
    title_swap_tiles *tl;
    hal_quad_gouraud *quad;
    uint i;

    tl = gsys_malloc(sizeof(title_swap_tiles), 0);
    if (tl == NULL) {
        _assert("tl", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 4049);
    }
    memset(tl, 0, sizeof(title_swap_tiles));
    hal_mtx_SetIdentity(&tl->Node.matrix);
    tl->Node.meshes = &tl->Mesh;
    tl->Mesh.list.face = &tl->Group;
    tl->Mesh.vertices = tl->Verts;
    tl->Mesh.vertex_num = TITLE_MAX_POLYGON_TILES * 4;
    tl->Mesh.format = 0x8200000 | HAL_MESH_NO_DEPTH_TEST | HAL_MESH_NO_DEPTH_WRITE | HAL_MESH_FLOAT_VERTICES;
    tl->Group.faces = tl->Tiles;
    tl->Group.face_num = TITLE_MAX_POLYGON_TILES;
    for (i = 0; i < TITLE_MAX_POLYGON_TILES; i++) {
        quad = &tl->Tiles[i];
        quad->flags = HAL_FACE_TRANSPARENT | HAL_FACE_TEXTURED | HAL_FACE_QUAD | HAL_FACE_VERTEX_COLORS
                      | HAL_FACE_DOUBLE_SIDED;
        quad->mode = TRAIL_QUAD_MODE;
        quad->material = 0;
        quad->material = (uint)HAL_MATERR << 16;
        quad->verts[0] = (ushort)(i * 4);
        quad->verts[1] = (ushort)(i * 4 + 1);
        quad->verts[2] = (ushort)(i * 4 + 3);
        quad->verts[3] = (ushort)(i * 4 + 2);
        quad->uv[1] = quad->uv[3] = 0;
        quad->uv[5] = quad->uv[7] = HAL_UV_ONE;
        memcpy(&quad->colors[3], WhiteColor, sizeof(hal_rgba));
        memcpy(&quad->colors[2], WhiteColor, sizeof(hal_rgba));
        memcpy(&quad->colors[1], WhiteColor, sizeof(hal_rgba));
        memcpy(&quad->colors[0], WhiteColor, sizeof(hal_rgba));
    }
    return tl;
}

/* Builds the strip that stands at swap->Pos over the edge between the exchanged columns and the others:
   three quads for each row, with the tiles of swap->To. Quad 2 is opaque and reaches up to the position;
   quads 0 and 1 cover the column's width beyond it, meet at the tile edge that lies there, and fade from
   255 to 0 over that width. A backdrop can have at most 16 rows. */
void __cdecl title_BuildSwapTiles(title_swap *swap)
{
    title_swap_tiles *tiles;
    layer *from_layer;
    layer *to_layer;
    hal_quad_gouraud *quad;
    int column;
    int step;
    uint num_tiles;
    uint tile;
    uint src;
    int vert;
    int corner_x;
    int corner_y;
    int edge;
    float x;
    float y;
    float frac;
    ushort u;
    uchar alpha;

    column = 0;
    step = 0;
    num_tiles = 0;
    tiles = swap->Tiles;
    from_layer = swap->From->Layer;
    to_layer = swap->To->Layer;
    x = y = 0.0f;
    switch (swap->Dir) {
    case SWAP_RIGHTWARD:
        x = -(float)from_layer->width / 2.0f + swap->Pos - 1.0f;
        y = -(float)from_layer->height / 2.0f;
        step = 1;
        num_tiles = from_layer->height * SWAP_STRIP_COLUMNS;
        column = (int)swap->Pos;
        column--;
        break;
    case SWAP_LEFTWARD:
        x = (float)from_layer->width / 2.0f - swap->Pos;
        y = -(float)from_layer->height / 2.0f;
        step = -1;
        num_tiles = from_layer->height * SWAP_STRIP_COLUMNS;
        column = (int)swap->Pos;
        column = from_layer->width - column;
        break;
    case 2:
    case 3:
        _assert("FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 4125);
        break;
    }
    if (num_tiles > TITLE_MAX_POLYGON_TILES) {
        _assert("num_tiles <= TITLE_MAX_POLYGON_TILES", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c",
                4129);
    }
    tiles->NumTiles = (ushort)num_tiles;
    tiles->Mesh.vertex_num = num_tiles * 4;
    tiles->Group.face_num = num_tiles;

    for (tile = 0, vert = 0; tile < num_tiles; vert += 4, tile++) {
        quad = &tiles->Tiles[tile];
        src = (uint)(column + (tile % SWAP_STRIP_COLUMNS == 1 ? step : 0));
        /* note: src is unsigned, so a column left of the first takes the last one's tile; the program's
           own test for less than 0 never holds and is left out */
        src = src >= from_layer->width ? (uint)(from_layer->width - 1) : src;
        src += tile / SWAP_STRIP_COLUMNS * from_layer->width;
        quad->material = (uint)to_layer->map[src] << 16;
        for (corner_y = 0; corner_y < 2; corner_y++) {
            for (corner_x = 0; corner_x < 2; corner_x++) {
                tiles->Verts[vert + corner_x + corner_y * 2].x = (float)corner_x + x;
                tiles->Verts[vert + corner_x + corner_y * 2].y = (float)corner_y + y;
                tiles->Verts[vert + corner_x + corner_y * 2].z = 0.0f;
            }
        }

        /* the next tile edge right of x (x itself where that is a whole number below 0), and how far x is
           into the tile that ends there */
        edge = (int)(x < 0.0f ? x : x + 1.0f);
        frac = x - (float)edge + 1.0f;
        switch (swap->Dir) {
        case SWAP_RIGHTWARD:
            u = (ushort)(frac * HAL_UV_ONE);
            alpha = (uchar)(frac * 255.0f);
            switch (tile % SWAP_STRIP_COLUMNS) {
            case 2:
                tiles->Verts[vert].x = (float)(edge - 1);
                tiles->Verts[vert + 2].x = (float)(edge - 1);
                tiles->Verts[vert + 1].x -= 1.0f;
                tiles->Verts[vert + 3].x -= 1.0f;
                quad->uv[0] = 0;
                quad->uv[2] = (short)u;
                quad->uv[4] = (short)u;
                quad->uv[6] = 0;
                quad->colors[0].a = quad->colors[1].a = quad->colors[2].a = quad->colors[3].a = 255;
                break;
            case 0:
                tiles->Verts[vert + 1].x = (float)edge;
                tiles->Verts[vert + 3].x = (float)edge;
                quad->uv[0] = (short)u;
                quad->uv[2] = HAL_UV_ONE;
                quad->uv[4] = HAL_UV_ONE;
                quad->uv[6] = (short)u;
                quad->colors[0].a = 255;
                quad->colors[1].a = alpha;
                quad->colors[2].a = alpha;
                quad->colors[3].a = 255;
                break;
            case 1:
                tiles->Verts[vert].x = (float)edge;
                tiles->Verts[vert + 2].x = (float)edge;
                quad->uv[0] = 0;
                quad->uv[2] = (short)u;
                quad->uv[4] = (short)u;
                quad->uv[6] = 0;
                quad->colors[0].a = alpha;
                quad->colors[1].a = 0;
                quad->colors[2].a = 0;
                quad->colors[3].a = alpha;
                break;
            }
            break;
        case SWAP_LEFTWARD:
            u = (ushort)((1.0f - frac) * HAL_UV_ONE);
            alpha = (uchar)((1.0f - frac) * 255.0f);
            switch (tile % SWAP_STRIP_COLUMNS) {
            case 2:
                tiles->Verts[vert + 1].x = (float)(edge + 1);
                tiles->Verts[vert + 3].x = (float)(edge + 1);
                tiles->Verts[vert].x += 1.0f;
                tiles->Verts[vert + 2].x += 1.0f;
                quad->uv[0] = (short)(HAL_UV_ONE - u);
                quad->uv[2] = HAL_UV_ONE;
                quad->uv[4] = HAL_UV_ONE;
                quad->uv[6] = (short)(HAL_UV_ONE - u);
                quad->colors[0].a = quad->colors[1].a = quad->colors[2].a = quad->colors[3].a = 255;
                break;
            case 0:
                tiles->Verts[vert].x = (float)edge;
                tiles->Verts[vert + 2].x = (float)edge;
                quad->uv[0] = 0;
                quad->uv[2] = (short)(HAL_UV_ONE - u);
                quad->uv[4] = (short)(HAL_UV_ONE - u);
                quad->uv[6] = 0;
                quad->colors[0].a = alpha;
                quad->colors[1].a = 255;
                quad->colors[2].a = 255;
                quad->colors[3].a = alpha;
                break;
            case 1:
                tiles->Verts[vert + 1].x = (float)edge;
                tiles->Verts[vert + 3].x = (float)edge;
                quad->uv[0] = (short)(HAL_UV_ONE - u);
                quad->uv[2] = HAL_UV_ONE;
                quad->uv[4] = HAL_UV_ONE;
                quad->uv[6] = (short)(HAL_UV_ONE - u);
                quad->colors[0].a = 0;
                quad->colors[1].a = alpha;
                quad->colors[2].a = alpha;
                quad->colors[3].a = 0;
                break;
            }
            break;
        }
        if (tile % SWAP_STRIP_COLUMNS == 2) {
            x += 0.0f; /* note: as in the program, no effect: all rows start at the same x */
            y += 1.0f;
        }
    }
}

/* Switched off: always returns NULL. Unreachable code behind the return, of which the compiler dropped the start, sets
   up 14 controller buttons of 0x1a0 bytes each. */
void * __cdecl title_CreateButtons(void)
{
    return NULL;
}

/* Switched off: looks up the control set's masks and returns. Unreachable code behind the return writes the labels of
   the 14 controller buttons. */
void __cdecl title_SetButtonLabels(void *buttons, uchar style)
{
    ushort *masks;

    (void)buttons;
    masks = ControlSetMasks[style];
    (void)masks;
}

/* Switched off: does nothing. Unreachable code behind the return fades the 14 controller buttons and links them into
   the view. */
void __cdecl title_DrawButtons(hal_view *view, void *buttons, float alpha)
{
    (void)view;
    (void)buttons;
    (void)alpha;
}

/* The indent of a line of biography text at height y, a callback for fonts_SetIndentCallback: the current biography's
   Indent, scaled from a width of 512 to one of 640, above its IndentEnd, and 0 from there on. */
short __cdecl title_GetBioIndent(short y)
{
    int indent;

    indent = Bios[BioIndex].IndentEnd > y ? Bios[BioIndex].Indent : 0;
    indent = indent * 640 / 512;
    return (short)indent;
}

/* Allocates the ring of letters: a front and a back quad for each character of LetterChars in font 5, each side a mesh
   of its own under its own node, over shared vertices and normals. Every letter is placed at its normal size and the
   ring is reset. */
title_letters * __cdecl title_CreateLetters(void)
{
    title_letters *tl;
    title_letter_quad *front;
    title_letter_quad *back;
    ushort mat_id;
    int i;

    tl = gsys_malloc(sizeof(title_letters), 0);
    if (tl == NULL) {
        _assert("tl", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 4541);
    }
    memset(tl, 0, sizeof(title_letters));

    hal_mtx_SetIdentity(&tl->Nodes[0].matrix);
    hal_mtx_SetIdentity(&tl->Nodes[1].matrix);
    tl->Nodes[0].meshes = &tl->Meshes[0];
    tl->Nodes[1].meshes = &tl->Meshes[1];

    tl->Meshes[0].list.face = &tl->Groups[0];
    tl->Meshes[0].vertices = tl->Verts;
    tl->Meshes[0].vertex_num = TITLE_NUM_LETTERS * 4;
    tl->Meshes[0].normals = tl->Normals;
    tl->Meshes[0].num_normals = TITLE_NUM_LETTERS;
    tl->Meshes[0].format = 0x6000000 | (3 << HAL_MESH_DITHER_SHIFT) | HAL_MESH_NO_DEPTH_TEST | HAL_MESH_NO_DEPTH_WRITE |
                           HAL_MESH_CACHE | HAL_MESH_FLOAT_NORMALS | HAL_MESH_FLOAT_VERTICES;

    tl->Meshes[1].list.face = &tl->Groups[1];
    tl->Meshes[1].vertices = tl->Verts;
    tl->Meshes[1].vertex_num = TITLE_NUM_LETTERS * 4;
    tl->Meshes[1].normals = tl->Normals;
    tl->Meshes[1].num_normals = TITLE_NUM_LETTERS;
    tl->Meshes[1].format = 0x6000000 | (3 << HAL_MESH_DITHER_SHIFT) | HAL_MESH_UNLIT | HAL_MESH_NO_DEPTH_TEST |
                           HAL_MESH_NO_DEPTH_WRITE | HAL_MESH_CACHE | HAL_MESH_FLOAT_NORMALS | HAL_MESH_FLOAT_VERTICES;

    tl->Groups[0].faces = tl->Front;
    tl->Groups[0].face_num = TITLE_NUM_LETTERS;
    tl->Groups[1].faces = tl->Back;
    tl->Groups[1].face_num = TITLE_NUM_LETTERS;

    for (i = 0; i < TITLE_NUM_LETTERS; i++) {
        front = &tl->Front[i];
        back = &tl->Back[i];

        front->Quad.flags = HAL_FACE_LIT | HAL_FACE_VERTEX_COLORS | HAL_FACE_QUAD | HAL_FACE_TEXTURED | HAL_FACE_TRANSPARENT;
        front->Quad.mode = LETTER_QUAD_MODE;
        front->Quad.material = 0;
        back->Quad.flags = HAL_FACE_LIT | HAL_FACE_VERTEX_COLORS | HAL_FACE_QUAD | HAL_FACE_TEXTURED | HAL_FACE_TRANSPARENT;
        back->Quad.mode = LETTER_QUAD_MODE;
        back->Quad.material = 0;

        mat_id = fonts_GetAlphaMaterial(5, LetterChars[i]);
        if (mat_id == HAL_MATERR) {
            _assert("mat_id != HAL_MATERR", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 4583);
        }
        front->Quad.material = (uint)mat_id << 16;
        back->Quad.material = (uint)mat_id << 16;

        /* the same four corners, the other way round for the back */
        front->Quad.verts[0] = (ushort)(i * 4);
        front->Quad.verts[1] = (ushort)(i * 4 + 2);
        front->Quad.verts[2] = (ushort)(i * 4 + 3);
        front->Quad.verts[3] = (ushort)(i * 4 + 1);
        back->Quad.verts[0] = (ushort)(i * 4);
        back->Quad.verts[1] = (ushort)(i * 4 + 1);
        back->Quad.verts[2] = (ushort)(i * 4 + 3);
        back->Quad.verts[3] = (ushort)(i * 4 + 2);
        back->Normal = (short)i;
        front->Normal = (short)i;

        front->Quad.uv[6] = HAL_UV_ONE;
        front->Quad.uv[5] = HAL_UV_ONE;
        front->Quad.uv[4] = HAL_UV_ONE;
        front->Quad.uv[3] = HAL_UV_ONE;
        back->Quad.uv[2] = HAL_UV_ONE;
        back->Quad.uv[5] = HAL_UV_ONE;
        back->Quad.uv[4] = HAL_UV_ONE;
        back->Quad.uv[7] = HAL_UV_ONE;

        memcpy(&front->Quad.colors[3], LightBlueColor, sizeof(hal_rgba));
        memcpy(&front->Quad.colors[0], LightBlueColor, sizeof(hal_rgba));
        memcpy(&front->Quad.colors[2], BlueColor, sizeof(hal_rgba));
        memcpy(&front->Quad.colors[1], BlueColor, sizeof(hal_rgba));
        memcpy(&back->Quad.colors[3], BlackColor, sizeof(hal_rgba));
        memcpy(&back->Quad.colors[2], BlackColor, sizeof(hal_rgba));
        memcpy(&back->Quad.colors[1], BlackColor, sizeof(hal_rgba));
        memcpy(&back->Quad.colors[0], BlackColor, sizeof(hal_rgba));

        title_PlaceLetter(tl, (uchar)i, 1.0f);
    }
    title_ResetLetters(tl, 0.65f, -14.0f);
    return tl;
}

/* Writes the four vertices and the normal of one letter of the ring: upright on a circle of radius 2 about the Y axis,
   0.5 high and a fortieth of the character's width in font 5 wide, both times scale, with the normal towards the
   middle. */
void __cdecl title_PlaceLetter(title_letters *tl, uchar letter, float scale)
{
    float angle;
    float width;
    float center_x;
    float center_z;
    hal_vec3 up;
    hal_vec3 dir;
    hal_vec3 side;
    int vert;
    int row;
    int col;

    angle = letter * 6.2831855f / TITLE_NUM_LETTERS - 0.108330786f; /* less half a letter's share of the circle */
    width = fonts_GetCharWidth(5, LetterChars[letter]);
    center_x = (float)(cos(angle) * 2.0);
    center_z = (float)(sin(angle) * 2.0);

    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    dir.x = center_x;
    dir.y = 0.0f;
    dir.z = center_z;
    hal_vec_Normalize(&dir);
    hal_vec_Cross(&side, &dir, &up);
    side.x = width / 80.0f * side.x;
    side.y = width / 80.0f * side.y;
    side.z = width / 80.0f * side.z;

    vert = letter * 4;
    for (row = 0; row < 2; row++) {
        for (col = 0; col < 2; col++) {
            tl->Verts[vert].x = (col == 0 ? -1.0f : 1.0f) * side.x * scale + center_x;
            tl->Verts[vert].y = (-0.5f + row) * 0.5f * scale;
            tl->Verts[vert].z = (col == 0 ? -1.0f : 1.0f) * side.z * scale + center_z;
            vert++;
        }
    }

    tl->Normals[letter].x = -center_x;
    tl->Normals[letter].y = 0.0f;
    tl->Normals[letter].z = -center_z;
    hal_vec_Normalize(&tl->Normals[letter]);
    tl->Meshes[0].format |= HAL_MESH_MOVED;
}

/* Stops the ring, turns it to its start angle and gives it a height and a tilt in degrees. */
void __cdecl title_ResetLetters(title_letters *tl, float y, float tilt)
{
    tl->Angle = 86.8997f;
    tl->Speed = 0.0f;
    tl->Y = y;
    tl->Tilt = tilt;
}

/* Turns the ring by dt seconds and returns the index in LetterChars of the letter at its front.
   With input set, the player's right and left buttons speed the ring up one way or the other, to 150 degrees a second;
   otherwise a turning ring slows down to 20, or goes up to it from less, and stops where a letter is at the front
   (Speed is then 0). The front letter pulses in size while pulse is set, and FX_LETTER_STEP sounds when another one
   takes its place. With a fade above 0.05 the ring is linked into the view, which gets LettersLight for its lights,
   turned and shifted in z the more the smaller the fade is; in the two passcode states title_DrawPasscodeModel comes
   between its back and its front. With a smaller fade it is not linked, a change of the front letter makes no sound,
   and the pulse starts over at each call. */
uchar __cdecl title_UpdateLetters(hal_view *view, title_letters *tl, uchar player, float fade, float dt, bool input,
                                  ushort state, bool pulse)
{
    float snap_angle;
    float phase;
    float scale;
    uchar j;

    /* the original changes the speed by a whole step in each frame, however short that is */
    if (input && (buttons_GetCurrent(player) & BUTTONS_RIGHT) != 0) {
        tl->Speed += 7.5f * frame_time_Frames(dt);
        if (tl->Speed > 150.0f) {
            tl->Speed = 150.0f;
        }
    } else if (input && (buttons_GetCurrent(player) & BUTTONS_LEFT) != 0) {
        tl->Speed -= 7.5f * frame_time_Frames(dt);
        if (tl->Speed < -150.0f) {
            tl->Speed = -150.0f;
        }
    } else if (tl->Speed != 0.0f) {
        if (tl->Speed < 0.0f) {
            tl->Speed += (float)fabs(tl->Speed) * frame_time_Share(5.0f / 25.0f, dt);
            if (tl->Speed > -20.0f) {
                tl->Speed = -20.0f;
            }
        } else if (tl->Speed > 0.0f) {
            tl->Speed -= (float)fabs(tl->Speed) * frame_time_Share(5.0f / 25.0f, dt);
            if (tl->Speed < 20.0f) {
                tl->Speed = 20.0f;
            }
        }
        snap_angle = (float)(tl->Angle - fmod(tl->Angle, 360.0f / TITLE_NUM_LETTERS) + 10.0);
        if (fabs(tl->Speed) < 25.0) {
            if ((tl->Angle < snap_angle ? snap_angle - tl->Angle : tl->Angle - snap_angle) < 0.5f) {
                tl->Angle = snap_angle;
                tl->Speed = 0.0f;
            }
        }
    }

    tl->Angle += dt * tl->Speed;
    if (tl->Angle < 0.0f) {
        tl->Angle += 360.0f;
    }
    if (tl->Angle >= 360.0f) {
        tl->Angle -= 360.0f;
    }

    if (fade > 0.05f) {
        phase = ScreenTime / 30.0f * 3.2f;
        hal_mtx_SetScale(&tl->Nodes[0].matrix, 0.34f, 0.34f, 0.34f);
        hal_mtx_RotateY(&tl->Nodes[0].matrix, (1.0f - fade) * 69.69f + tl->Angle);
        hal_mtx_RotateX(&tl->Nodes[0].matrix, tl->Tilt);
        hal_mtx_Translate(&tl->Nodes[0].matrix, 0.0f, tl->Y, 2.41421f - (1.0f - fade) * 0.8172f);
        gsys_memcpy(&tl->Nodes[1].matrix, &tl->Nodes[0].matrix, sizeof(hal_matrix));

        tl->Meshes[0].format &= ~(HAL_MESH_MOVED | HAL_MESH_DYNAMIC);
        tl->Meshes[1].format &= ~(HAL_MESH_MOVED | HAL_MESH_DYNAMIC);

        view->lights = &LettersLight;
        LettersLight.pos.x = 0.0f;
        LettersLight.pos.y = tl->Y;
        LettersLight.pos.z = 0.41421008f;
        LettersLight.color[0] = (float)(sin(phase) * 0.35f + 1.1f);
        LettersLight.color[1] = (float)(sin(phase) * 0.3f + 1.1f);
        LettersLight.color[2] = (float)(sin(phase) * 0.25f + 1.1f);
        LettersLight.radius = (float)(sin(ScreenTime / 30.0f * 7.2f) * 7.5 + 20.0);

        tl->Meshes[0].format |= HAL_MESH_DYNAMIC;
        title_FadeLetters(tl, fade);

        tl->Nodes[1].next = view->nodes;
        if (tl->Nodes[1].next != NULL) {
            tl->Nodes[1].next->prev = &tl->Nodes[1];
        }
        tl->Nodes[1].prev = NULL;
        view->nodes = &tl->Nodes[1];

        if (state == TITLE_STATE_PASSCODE || state == TITLE_STATE_PASSCODE_LEAVE) {
            title_DrawPasscodeModel(view, fade);
        }

        tl->Nodes[0].next = view->nodes;
        if (tl->Nodes[0].next != NULL) {
            tl->Nodes[0].next->prev = &tl->Nodes[0];
        }
        tl->Nodes[0].prev = NULL;
        view->nodes = &tl->Nodes[0];
    } else {
        tl->Current = TITLE_NO_LETTER;
        tl->Time = 0.0f;
    }

    j = (uchar)(fmod(tl->Angle + 270.0f + 0.04027778f, 360.0) / 360.0 * TITLE_NUM_LETTERS + 0.75);
    if (j >= TITLE_NUM_LETTERS) {
        j -= TITLE_NUM_LETTERS;
    }
    if (j >= TITLE_NUM_LETTERS) {
        _assert("j < TITLE_NUM_LETTERS", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 4766);
    }
    if (j != tl->Current) {
        if (tl->Current != TITLE_NO_LETTER) {
            title_PlaceLetter(tl, tl->Current, 1.0f);
            sndFXStart(FX_LETTER_STEP, 110, SND_PAN_CENTER);
        }
        tl->Current = j;
        tl->Time = 0.0f;
    }

    scale = (float)(pulse ? (sin(tl->Time * 6.2f) * 0.2f + 0.1f) * fade + 1.0 : 1.0);
    title_PlaceLetter(tl, j, scale);
    tl->Time += dt;
    return j;
}

/* Draws the view and takes all nodes out of it. With a fade above 0.05 it then links the parts layer_1 and layer_0 of
   PasscodeModel into the view, scaled by the fade and swaying with ScreenTime, draws it and takes them out again, and
   leaves the parts layer_3 and layer_2 linked, placed the same, for the caller's next draw.
   note: nothing in the program stores PasscodeModel, and object_FindTNode reads through it without a test. */
void __cdecl title_DrawPasscodeModel(hal_view *view, float fade)
{
    hal_matrix mtx;
    hal_node *tn;
    char node_name[12];
    uchar i;

    hal_DrawView(view);
    hal_FlushLists();
    view->nodes = NULL;
    if (fade > 0.05f) {
        hal_mtx_SetScale(&mtx, fade * 0.12f, fade * 0.11f, fade * 0.12f);
        hal_mtx_RotateX(&mtx, (float)(sin(ScreenTime / 45.0f) * 2.0 + 2.5));
        hal_mtx_RotateY(&mtx, (float)(sin(ScreenTime / 35.0f) * 4.5));
        hal_mtx_Translate(&mtx, 0.0f, 0.1f, 2.41421f);

        for (i = 0; i < 2; i++) {
            sprintf(node_name, "layer_%d", 1 - i);
            tn = object_FindTNode(PasscodeModel, node_name, NULL);
            if (tn == NULL) {
                _assert("tn", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 3148);
            }
            tn->matrix = mtx;
            tn->next = view->nodes;
            if (tn->next != NULL) {
                tn->next->prev = tn;
            }
            tn->prev = NULL;
            view->nodes = tn;
        }
        hal_DrawView(view);
        hal_FlushLists();
        view->nodes = NULL;

        for (i = 0; i < 2; i++) {
            sprintf(node_name, "layer_%d", 3 - i);
            tn = object_FindTNode(PasscodeModel, node_name, NULL);
            if (tn == NULL) {
                _assert("tn", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 3160);
            }
            tn->matrix = mtx;
            tn->next = view->nodes;
            if (tn->next != NULL) {
                tn->next->prev = tn;
            }
            tn->prev = NULL;
            view->nodes = tn;
        }
    }
}

/* Gives every letter, front and back, the vertex alpha of a fade below 1.0 and marks both meshes to be compiled again.
   An alpha of 1.0 or more changes nothing: the letters keep the alpha they have. */
void __cdecl title_FadeLetters(title_letters *tl, float alpha)
{
    hal_quad_gouraud *quad;
    int i;

    if (alpha < 1.0f) {
        for (i = 0; i < TITLE_NUM_LETTERS; i++) {
            quad = &tl->Front[i].Quad;
            quad->colors[0].a = quad->colors[1].a = quad->colors[2].a = quad->colors[3].a = (uchar)(alpha * 255.0f);
            quad = &tl->Back[i].Quad;
            quad->colors[0].a = quad->colors[1].a = quad->colors[2].a = quad->colors[3].a = (uchar)(alpha * 255.0f);
        }
        tl->Meshes[0].format |= HAL_MESH_DYNAMIC;
        tl->Meshes[1].format |= HAL_MESH_DYNAMIC;
    }
}

/* One step of the menu's prompt before a saved game is erased. With reset it only starts the prompt over
   and returns 0. Else it fades the old entries out, puts the question in their place, fades it in and
   waits for an answer. The first yes asks once more; the second erases the game of slot CurSlot; a no
   erases nothing. Returns TITLE_STATE_RESET_SELECT after the second yes or a no, TITLE_STATE_STAY while no
   answer is given, and state itself in every other step. */
ushort __cdecl title_UpdateEraseGame(bool reset, ushort state, float dt, title_menu *menu, float fade,
                                     uchar player)
{
    layer *sel_layer;

    if (reset == true) {
        EraseState = EraseAsked = 0;
        EraseFade = 0.0f;
        return 0;
    }

    switch (EraseState) {
    case ERASE_FADE_OUT:
        EraseFade += dt * 2.0f;
        if (EraseFade > 1.0f) {
            EraseFade = 1.0f;
        }
        title_FadeSlots(1.0f - EraseFade, EraseAsked == 0, true, false, false);
        sel_layer = fonts_GetLayer(MENU_FONT, menu->Selected);
        fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_ENTRY_SHADOW,
                            (uchar)(int)(MENU_SHADOW_ALPHA * fade * (sel_layer->a / 255.0f)));
        if (EraseFade == 1.0f) {
            title_AddConfirmEntries(menu, MENU_ACTION_ERASE_PROMPT, false);
            if (EraseAsked != 0) {
                menu->Entry[CONFIRM_ENTRY_QUESTION] = TextResource_GetText(TEXT_REALLY_SURE);
                menu->EntryScale[CONFIRM_ENTRY_QUESTION] = 1.2f;
                title_PrintMenuEntries(menu, 1 << CONFIRM_ENTRY_QUESTION, false);
            }
            title_UpdateMenu(menu, dt, fade, false, false);
            EraseState = ERASE_FADE_IN;
        }
        break;
    case ERASE_FADE_IN:
        EraseFade -= dt * 2.0f;
        if (EraseFade < 0.0f) {
            EraseFade = 0.0f;
            EraseState = ERASE_ASK;
        }
        title_FadeSlots(1.0f - EraseFade, false, true, false, false);
        sel_layer = fonts_GetLayer(MENU_FONT, menu->Selected);
        fonts_SetLayerAlpha(MENU_FONT, MENU_LAYER_ENTRY_SHADOW,
                            (uchar)(int)(MENU_SHADOW_ALPHA * fade * (sel_layer->a / 255.0f)));
        break;
    case ERASE_ASK:
        if ((buttons_GetPressed(player) & BUTTONS_ACCEPT) != 0) {
            if (menu->Selected == CONFIRM_ENTRY_YES) {
                if (EraseAsked == 0) {
                    sndFXStart(FX_SPEEDER_HARPOON, 100, SND_PAN_CENTER);
                    EraseAsked++;
                    EraseState = ERASE_FADE_OUT;
                    break;
                }
                sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
                load_save_EraseGame((uchar)CurSlot);
                Slot[CurSlot].SavedGame = NULL;
                Slot[CurSlot].Rank = 0;
                strcpy(Slot[CurSlot].Name, "---");
                EraseSlotFade = 0.0f;
                EraseSlotStep = 0;
                Erased = true;
            } else {
                sndFXStart(FX_HANGAR_REFUSE, 100, SND_PAN_CENTER);
            }
            NameFade = 1.0f;
            SelectReset = false;
            EraseExit = true;
            title_SetMenuTitle(menu, TextResource_GetText(TEXT_SELECT_GAME));
            state = TITLE_STATE_RESET_SELECT;
        } else {
            buttons_ClearPressed(player, BUTTONS_ACCEPT | BUTTON_CANCEL);
            state = TITLE_STATE_STAY;
        }
        break;
    }
    return state;
}

/* Tries an entered passcode as a cheat code: one sound when cheats_ApplyCode answers 0 (no match, or cheat
   4), another when a cheat is on now. The settings are saved when the cheat is one that is kept. */
void __cdecl title_EnterPasscode(char *code)
{
    bool saved = false;
    byte result;

    result = cheats_ApplyCode(code, 0, &saved);
    switch (result) {
    case 0:
        sndFXStart(FX_SCND_REFUSE, 110, SND_PAN_CENTER);
        break;
    case 1:
        sndFXStart(FX_HANGAR_ACCEPT, 95, SND_PAN_CENTER);
        break;
    }
    if (saved) {
        load_save_SaveSettings();
    }
}

/* Starts the high-score display over at its first page and returns its one record. */
title_hiscores *__cdecl title_InitHiScores(void)
{
    HiScoreState.State = HISCORES_PRINT;
    HiScoreState.First = 0;
    HiScoreState.Time = 0.0f;
    return &HiScoreState;
}

/* One step of the high-score display, which shows the ten entries of table in two pages of five: place,
   name, level, rank and the numbers of gold, silver and bronze medals. A page is printed, slides in, stays
   for ten seconds and slides out for the other one; with input the player's up and down buttons turn it at
   once. fade, from 0 to 1, slides the whole display in and out. Where the entry
   current_game.HighScorePlace is on the page, a pulsing bar lies behind it. */
void __cdecl title_UpdateHiScores(high_score *table, title_hiscores *h_state, uchar player, float dt,
                                  float fade, bool input)
{
    ushort text_tabs[6] = { 45, 90, 320, 360, 400, 0 };
    ushort medal_tabs[4] = { 317, 357, 397, 0 };
    float alpha = 0.0f;
    char places[128];
    char medal_counts[3][48]; /* gold, silver, bronze */
    char name[24];
    uchar color[3];
    uchar rank;
    char *rank_text;
    char *level_text;
    char page_dir;
    sbyte row;
    sbyte entry;
    sbyte i;
    layer *text_layer;
    layer *hilite;
    float offset;
    float gold;
    float white;

    if (h_state == NULL) {
        _assert("h_state", TITLE_C_FILE, 4944);
    }

    switch (h_state->State) {
    case HISCORES_PRINT:
        fonts_SetTabStops(SUBTITLE_FONT, text_tabs, 5);
        fonts_SetTabStops(MENU_FONT, text_tabs, 5);
        fonts_SetFormat(FONTS_FORMAT_LEFT, 0, 0);
        HiScoreText[0] = places[0] = '\0';
        medal_counts[0][0] = medal_counts[1][0] = medal_counts[2][0] = '\0';
        for (row = 0, entry = h_state->First; entry < h_state->First + HISCORES_PER_PAGE; row++, entry++) {
            rank = (uchar)((table[entry].Medals & 0x1f) + ((table[entry].Medals >> 5) & 0x1f) * 2
                           + ((table[entry].Medals >> 10) & 0x1f) * 4);
            rank >>= 2;
            if (rank >= NUM_RANKS) {
                rank = NUM_RANKS - 1;
            }
            /* the ranks' names stand between dashes ("-CADET-"), which are not shown here: the first is
               skipped here, the last cut off below */
            rank_text = TextResource_GetText(TEXT_RANK_NAMES + rank) + 1;
            level_text = TextResource_GetText(table[entry].Level);
            sprintf(HiScoreText + strlen(HiScoreText), "\t\t%s\t\t\t\n\t\t%s", level_text, rank_text);
            /* the dash behind the rank's name */
            HiScoreText[strlen(HiScoreText) - 1] = '\0';
            sprintf(HiScoreText + strlen(HiScoreText), "\n\n\n");
            sprintf(places + strlen(places), "%d%s\n\n\n\n", entry + 1,
                    entry == 0   ? TextResource_GetText(TEXT_FIRST_SUFFIX)
                    : entry == 1 ? TextResource_GetText(TEXT_FIRST_SUFFIX + 1)
                    : entry == 2 ? TextResource_GetText(TEXT_FIRST_SUFFIX + 2)
                                 : TextResource_GetText(TEXT_FIRST_SUFFIX + 3));
            sprintf(medal_counts[0] + strlen(medal_counts[0]), "%d\n\n\n\n",
                    (table[entry].Medals >> 10) & 0x1f);
            sprintf(medal_counts[1] + strlen(medal_counts[1]), "%d\n\n\n\n", (table[entry].Medals >> 5) & 0x1f);
            sprintf(medal_counts[2] + strlen(medal_counts[2]), "%d\n\n\n\n", table[entry].Medals & 0x1f);
            strcpy(name, table[entry].Name);
            fonts_Print(MENU_FONT, name, (ushort)(row + 2), -177, (short)(row * 68 - 156));
        }
        fonts_Print(SUBTITLE_FONT, HiScoreText, 1, -259, -128);
        fonts_Print(SUBTITLE_FONT, places, 2, -218, -128);
        fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
        for (i = 0; i < 3; i++) {
            fonts_Print(SUBTITLE_FONT, medal_counts[i], (ushort)(i + 3),
                        (short)(medal_tabs[i] + (i == 2) - 526), -130);
        }
        fonts_SetFormat(FONTS_FORMAT_LEFT, 0, 0);
        for (row = 0; row < HISCORES_PER_PAGE; row++) {
            fonts_SetLayerScale(MENU_FONT, (ushort)(row + 2), 0.71f);
            fonts_SetLayerColor(MENU_FONT, (ushort)(row + 2), GoldColor);
        }
        for (i = 1; i <= 5; i++) {
            fonts_SetLayerColor(SUBTITLE_FONT, (ushort)i, OffWhiteColor);
            fonts_SetLayerScale(SUBTITLE_FONT, (ushort)i, 1.0f);
        }
        /* note: the table has 4 tab stops, not 7; a line of the text uses the first 3 */
        fonts_SetTabStops(TEXT_FONT, medal_tabs, 7);
        /* the images of a gold, a silver and a bronze medal (the effect glyphs 4, 3 and 2) for each entry,
           each centered on its tab stop, under the count, which FrontPool draws over it; a '~' starts a line
           one pixel lower */
        fonts_Print(TEXT_FONT,
                    "\t\004\t\003\t\002~~~~~~~~~~~~~~\n\n\n"
                    "\t\004\t\003\t\002~~~~~~~~~~~~~~\n\n\n"
                    "\t\004\t\003\t\002~~~~~~~~~~~~~~\n\n\n"
                    "\t\004\t\003\t\002~~~~~~~~~~~~~~\n\n\n"
                    "\t\004\t\003\t\002",
                    1, -205, -122);
        layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(TEXT_FONT, 1), 25);
        fonts_SetLayerColor(TEXT_FONT, 1, WhiteColor);
        fonts_SetLayerScale(TEXT_FONT, 1, 1.0f);
        fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
        fonts_ClearTabStops(SUBTITLE_FONT);
        fonts_ClearTabStops(TEXT_FONT);
        fonts_ClearTabStops(MENU_FONT);
        for (i = 0; i < 5; i++) {
            text_layer = fonts_GetLayer(SUBTITLE_FONT, (ushort)(i + 1));
            h_state->LayerX[i] = text_layer->x;
            h_state->LayerY[i] = text_layer->y;
            text_layer = fonts_GetLayer(MENU_FONT, (ushort)(i + 2));
            h_state->LayerX[i + 5] = text_layer->x;
            h_state->LayerY[i + 5] = text_layer->y;
            if (i < 1) {
                text_layer = fonts_GetLayer(TEXT_FONT, (ushort)(i + 1));
                h_state->LayerX[i + 10] = text_layer->x;
                h_state->LayerY[i + 10] = text_layer->y;
            }
        }
        h_state->State = HISCORES_FADE_IN;
        /* fall through */
    case HISCORES_FADE_IN:
        h_state->Time += dt * 1.2717f;
        if (h_state->Time > 1.0f) {
            h_state->Time = 1.0f;
        }
        alpha = h_state->Time * 254.0f;
        if (h_state->Time == 1.0f) {
            h_state->Time = 0.0f;
            h_state->State = HISCORES_SHOWN;
        }
        break;
    case HISCORES_SHOWN:
        page_dir = 1;
        h_state->Time += dt;
        alpha = 254.0f;
        if (input) {
            if ((buttons_GetPressed(player) & BUTTONS_UP) != 0) {
                h_state->Time = HISCORES_PAGE_TIME;
                page_dir = -1;
            }
            if ((buttons_GetPressed(player) & BUTTONS_DOWN) != 0) {
                h_state->Time = HISCORES_PAGE_TIME;
            }
        }
        if (h_state->Time >= HISCORES_PAGE_TIME) {
            sndFXStart(FX_TITLE_TURN, 60, SND_PAN_CENTER);
            h_state->Dir = page_dir;
            h_state->Time = 0.0f;
            h_state->State = HISCORES_FADE_OUT;
        }
        break;
    case HISCORES_FADE_OUT:
        h_state->Time += dt * 1.2717f;
        if (h_state->Time > 1.0f) {
            h_state->Time = 1.0f;
        }
        alpha = (1.0f - h_state->Time) * 254.0f;
        if (h_state->Time == 1.0f) {
            h_state->First += h_state->Dir * HISCORES_PER_PAGE;
            if (h_state->First >= NUM_HIGH_SCORES) {
                h_state->First = 0;
            }
            if (h_state->First < 0) {
                h_state->First = NUM_HIGH_SCORES - HISCORES_PER_PAGE;
            }
            h_state->Time = 0.0f;
            h_state->State = HISCORES_PRINT;
        }
        break;
    }

    for (i = 0; i < 8; i++) {
        text_layer = fonts_GetLayer(SUBTITLE_FONT, (ushort)i);
        layer_util_SetLayerVisible(FrontPool, text_layer, false);
    }

    /* the texts come in from one side and go out to the other, up or down: the levels and ranks and the places
       against the rest */
    for (i = 0; i < 5; i++) {
        offset = math_utility_EaseInOut(1.0f - alpha * fade / 254.0f) * 350.0f;
        if (h_state->State == HISCORES_FADE_OUT) {
            offset *= -1.0f;
        }
        offset *= 1.5f;
        fonts_SetLayerAlpha(SUBTITLE_FONT, (ushort)(i + 1), 255);
        text_layer = fonts_GetLayer(SUBTITLE_FONT, (ushort)(i + 1));
        text_layer->y = (i < 2 ? -1.0f : 1.0f) * offset + h_state->LayerY[i];
        fonts_SetLayerAlpha(MENU_FONT, (ushort)(i + 2), MENU_ALPHA);
        text_layer = fonts_GetLayer(MENU_FONT, (ushort)(i + 2));
        text_layer->y = h_state->LayerY[i + 5] + offset;
        if (i < 1) {
            fonts_SetLayerAlpha(TEXT_FONT, (ushort)(i + 1), MENU_ALPHA);
            text_layer = fonts_GetLayer(TEXT_FONT, (ushort)(i + 1));
            text_layer->y = h_state->LayerY[i + 10] + offset;
        }
    }

    /* the names pulse between white and dark gold, each a little out of step with the next */
    for (i = 0; i < HISCORES_PER_PAGE; i++) {
        gold = (float)(sin(ScreenTime / 10.0f + (4 - i) * PI / 3.0f) * 0.5 + 0.5);
        gold = math_utility_EaseInOut(gold);
        white = 1.0f - gold;
        color[0] = (uchar)(int)(DarkGoldColor[0] * gold + white * 255.0f);
        color[1] = (uchar)(int)(DarkGoldColor[1] * gold + white * 255.0f);
        color[2] = (uchar)(int)(DarkGoldColor[2] * gold + white * 255.0f);
        fonts_SetLayerColor(MENU_FONT, (ushort)(i + 2), color);
    }

    if (current_game.HighScorePlace != 0) {
        hilite = backdrop_GetLayer(Hilite);
        if (current_game.HighScorePlace - 1 >= h_state->First
            && current_game.HighScorePlace - 1 < h_state->First + HISCORES_PER_PAGE) {
            hilite->flags |= LAYER_TRANSLUCENT | LAYER_COLORED;
            memcpy(&hilite->r, TranslucentBlueColor, sizeof(TranslucentBlueColor)); /* r, g, b and a */
            hilite->scale_x = 3.9f;
            hilite->scale_y = 3.2f;
            hilite->x = -64.0f * hilite->scale_x;
            hilite->y = -16.0f * hilite->scale_y - 93.0f - 27.0f
                        + (current_game.HighScorePlace - h_state->First - 1) * 68.0f;
            hilite->a = (uchar)(int)((sin(ScreenTime / 5.5f) * 15.0 + 75.0) * alpha / 254.0 * fade);
            layer_util_SetLayerVisible(LayerPool, hilite, hilite->a != 0);
        } else {
            layer_util_SetLayerVisible(LayerPool, hilite, false);
        }
    }
}

/* Creates Slider, the volume slider of the sound settings menu, and adds its layers to pool, hidden: the
   background at priority, the bar at one less, and the drop shadow of the background. title_UpdateSlider
   shows and places it. */
void __cdecl title_CreateSlider(layer_pool *pool, uchar priority)
{
    backdrop *box;

    box = backdrop_CreateBox(128, 16);
    Slider = title_NewSlider(box, -64, 80);
    layer_util_AddLayer(pool, &Slider->Bar, (uchar)(priority - 1));
    layer_util_AddLayer(pool, &Slider->Back, priority);
    backdrop_CreateShadow(pool, &Slider->Shadow, &Slider->Back, 128, 16, 5.0f, priority);
    Slider->field_0x74 = 0;
}

/* Allocates a slider at (x, y): an orange bar and a dark blue background, each two tiles wide and one
   high, that show the tiles of box, whose map they share. Both have the alpha 0. */
title_slider *__cdecl title_NewSlider(backdrop *box, short x, short y)
{
    title_slider *slider;
    layer *bar;
    layer *back;
    layer *box_layer;

    slider = gsys_malloc(sizeof(title_slider), 0);
    if (slider == NULL) {
        _assert("slider", TITLE_C_FILE, 5299);
    }
    memset(slider, 0, sizeof(title_slider));
    bar = &slider->Bar;
    back = &slider->Back;
    box_layer = backdrop_GetLayer(box);
    bar->x = back->x = x;
    bar->y = back->y = y;
    bar->scale_y = back->scale_y = 1.0f;
    bar->scale_x = back->scale_x = 1.0f;
    bar->flags |= LAYER_TRANSLUCENT | LAYER_COLORED;
    back->flags |= LAYER_TRANSLUCENT | LAYER_COLORED;
    bar->map = back->map = box_layer->map;
    bar->width = back->width = 2;
    bar->height = back->height = 1;
    bar->r = 0xff;
    bar->g = 0x8f;
    bar->b = 0x20;
    back->r = 0x18;
    back->g = 0x28;
    back->b = 0x48;
    return slider;
}

/* Shows the volume slider in pool at the height y with alpha, from 0 to 1, which hides it at 0. The bar is
   as long as value says, the background's full length at 127, and hidden at 0. */
void __cdecl title_UpdateSlider(layer_pool *pool, float alpha, float y, uchar value)
{
    layer *bar = &Slider->Bar;
    layer *back = &Slider->Back;

    bar->scale_x = value / 127.0f;
    back->a = (uchar)(int)(alpha * 255.0f);
    bar->a = back->a;
    back->y = y;
    bar->y = y;
    layer_util_SetLayerVisible(pool, bar, alpha != 0.0f && bar->scale_x != 0.0f);
    layer_util_SetLayerVisible(pool, back, alpha == 0.0f ? false : true);
    backdrop_UpdateShadowInfo(pool, pool, &Slider->Shadow, 0.0f);
}

/* Prints the text that no controller is there near the bottom of the screen, right of its middle, while
   current_game.NoController is set, and hides it while it is not. small, which the legal screen passes,
   takes the legal screen's font at about half its size and a place further right. */
void __cdecl title_PrintNoController(bool small)
{
    uchar font_id = small ? CREDITS_FONT : TEXT_FONT;
    uchar layer_num = small ? 10 : 16;
    float scale = small ? 0.48f : 1.0f;
    float margin = (float)(small ? 212 : 160);
    layer *text_layer;
    short x;

    if (current_game.NoController != 0) {
        text_layer = fonts_GetLayer(font_id, layer_num);
        fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
        x = (short)(int)(SCREEN_LEFT + margin);
        fonts_Print(font_id, TextResource_GetText(TEXT_NO_CONTROLLER), layer_num, x, 190);
        fonts_SetLayerColor(font_id, layer_num, GoldColor);
        fonts_SetLayerScale(font_id, layer_num, scale);
        if (small) {
            text_layer->scale_y *= 1.2f;
        }
        fonts_SetLayerAlpha(font_id, layer_num, MENU_ALPHA);
    } else {
        fonts_SetLayerAlpha(font_id, layer_num, 0);
    }
}

/* Not in the original. How much wider than 4 to 3 the view is: 1 on a 4 to 3 screen, 1.33 on one of 16 to 9. Never less
   than 1. */
static float title_GetExtraWidth(void)
{
    float extra = View.width / (SCREEN_WIDTH * hal_layer_scale_x);

    return extra > 1.001f ? extra : 1.0f;
}

/* Runs the tally screen after a mission, until the player leaves it. The heading for mode
   (TALLY_MODE_COMPLETE, 1 and 2 for failed, TALLY_MODE_GAME_OVER) fades in over the turning medal, or the
   Rebel logo where the level has none, and gives way to the texts title_SetupTally makes of stats at a
   button, or by itself some time after the mode's song. The next button blacks the screen out.
   title_SetupTally also enters the result in the player's progress. Returns when all sound has ended. */
void __cdecl title_RunTally(uchar player, level_stats *stats, uchar level, uchar mode)
{
    bool done = false;
    uint mode_songs[NUM_TALLY_MODES] = { SONG_JINGLE01, SONG_JINGLE02, SONG_JINGLE02, SONG_JINGLE03 };
    float object_fade = 0.0f;
    float object_dir;
    char name[12];
    uint medal;
    float text_fade;
    float heading_fade;
    float leave_fade;
    float song_wait;
    float state_time;
    float dt;
    float scale;
    bool cue_done;
    bool song_done;
    uint state;
    hal_node *nodes;
    float extra_width; /* not in the original */

    title_InitScreen();
    title_InitTallySound();
    title_LoadMedal(&View);
    sprintf(name, "back%d", rand() % 7 + 1);
    Background = backdrop_LoadJpeg(name, HAL_FORMAT_RGB16, 64, 32, 0, game_thread_id);
    layer_util_AddLayer(BackPool, backdrop_GetLayer(Background), 10);
    layer_util_SetLayerVisible(BackPool, backdrop_GetLayer(Background), true);
    backdrop_SetPos(Background, SCREEN_LEFT, -240);
    /* not in the original: on a wide screen the picture, which is 4 to 3, is enlarged until it reaches the sides. Its upper
       and lower parts are then outside the view */
    extra_width = title_GetExtraWidth();
    if (extra_width > 1.0f) {
        backdrop_GetLayer(Background)->scale_x = extra_width;
        backdrop_GetLayer(Background)->scale_y = extra_width;
        backdrop_GetLayer(Background)->x = SCREEN_LEFT * extra_width;
        backdrop_GetLayer(Background)->y = -240.0f * extra_width;
    }
    title_LoadTallyHeading(mode);
    medals_LoadRequirements();
    medal = title_SetupTally(stats, level, mode);
    title_SetMedalColors(Medal, (uchar)medal);
    object_dir = 1.0f;
    title_LoadTallyShadows(medal == 0);
    title_SetTallyAlpha(0.0f, 0.0f);
    if (mode >= NUM_TALLY_MODES) {
        _assert("mode < NUM_TALLY_MODES", TITLE_C_FILE, 5414);
    }
    SongSeq = sndSeqPlay(SOUND_GROUP_JINGLES, (ushort)mode_songs[mode],
                         audio_GetSongData((int)mode_songs[mode]), NULL);
    text_fade = 0.0f;
    ScreenTime = 0.0f;
    cue_done = false;
    leave_fade = 0.0f;
    song_wait = 1.0f;
    heading_fade = 0.0f;
    state_time = 0.0f;
    song_done = false;
    state = TALLY_FADE_HEADING;

    for (;;) {
        dt = main_frontend_GetFrameTime();
        gsys_ReadInput();
        buttons_Poll();
        ScreenTime += dt * 30.0f;
        rand();
        FUN_00573d40();
        hal_BeginFrame();
        View.nodes = NULL;

        switch (state) {
        case TALLY_FADE_HEADING:
            if (object_fade == 1.0f) {
                heading_fade += dt;
                if (heading_fade > 1.0f) {
                    heading_fade = 1.0f;
                }
                TallyHeading->a = (uchar)(int)(heading_fade * 255.0f);
                if (heading_fade == 1.0f) {
                    state = TALLY_SHOW_HEADING;
                }
            }
            break;
        case TALLY_SHOW_HEADING:
            if ((buttons_GetPressed(player) & (BUTTONS_ACCEPT | BUTTON_CANCEL)) != 0 || song_done) {
                state = TALLY_FADE_TEXTS;
            }
            break;
        case TALLY_FADE_TEXTS:
            text_fade += dt;
            if (text_fade > 1.0f) {
                text_fade = 1.0f;
            }
            title_SetTallyAlpha(text_fade, dt);
            TallyHeading->a = (uchar)(int)((1.0f - text_fade) * 255.0f);
            if (text_fade == 1.0f) {
                layer_util_SetLayerVisible(LayerPool, TallyHeading, false);
                state = TALLY_SHOW_TEXTS;
            }
            break;
        case TALLY_SHOW_TEXTS:
            state_time += dt;
            /* note: nothing else reads cue_done, so this does nothing */
            if (!cue_done && state_time > 1.5f && mode == TALLY_MODE_COMPLETE) {
                cue_done = true;
            }
            if ((buttons_GetPressed(player) & (BUTTONS_ACCEPT | BUTTON_CANCEL)) != 0) {
                /* note: VoiceQueue is always NULL on this screen, as title_InitScreen clears it and nothing
                   here sets it: neither this nor the update below ever has a queue */
                if (VoiceQueue != NULL) {
                    queue_Stop(VoiceQueue);
                }
                sndFXStart(FX_YACHT_DISABLED, 110, SND_PAN_CENTER);
                sndSeqVolume(0, 1750, SongSeq, SND_SEQVOL_STOP);
                /* note: the program loads 8 into ECX before this call, which the stub does not read */
                FUN_00573d40();
                state = TALLY_LEAVE;
            }
            title_SetTallyAlpha(text_fade, dt);
            break;
        case TALLY_LEAVE:
            leave_fade += dt / 2.0f;
            if (leave_fade > 1.0f) {
                leave_fade = 1.0f;
                done = true;
            }
            FadeLayer->scale_x = math_utility_EaseInOut(leave_fade) * 5.0f * extra_width; /* 5.0f in the original */
            FadeLayer->scale_y = math_utility_EaseInOut(leave_fade) * 5.0f * extra_width;
            FadeLayer->x = -128.0f * FadeLayer->scale_x;
            FadeLayer->y = -128.0f * FadeLayer->scale_y;
            layer_util_SetLayerVisible(LayerPool, FadeLayer, true);
            break;
        }

        /* the waiting song starts once no song has played for a second in all */
        if (!sndSeqGetValid(SongSeq)) {
            song_wait -= dt;
            if (song_wait < 0.0f) {
                SongSeq = sndSeqPlay(SOUND_GROUP_TALLY_WAIT, SONG_C2L5_THEME,
                                     audio_GetSongData(SONG_C2L5_THEME), NULL);
                song_done = true;
            }
        }
        if (VoiceQueue != NULL && queue_Update(VoiceQueue, dt) == true) {
            sndSeqVolume(120, 500, SongSeq, SND_SEQVOL_CONTINUE);
            VoiceQueue = NULL;
        }

        /* note: object_dir is always 1, so the medal or logo only grows */
        if (object_dir > 0.0f) {
            object_fade += dt / 2.0f;
            if (object_fade > 1.0f) {
                object_fade = 1.0f;
            }
        } else {
            object_fade -= dt;
            if (object_fade < 0.0f) {
                object_fade = 0.0f;
            }
        }
        if (medal != 0) {
            scale = math_utility_EaseInOut(object_fade);
            title_DrawMedal(&View, scale, ScreenTime, 0.0f);
            title_UpdateTallyShadow(scale, false);
        } else {
            scale = math_utility_EaseInOut(object_fade);
            title_DrawRebelLogo(&View, scale, ScreenTime);
            title_UpdateTallyShadow(scale, true);
        }

        /* the background first, then the object and the texts over it */
        nodes = View.nodes;
        View.nodes = NULL;
        View.back_layers = layer_util_LinkVisibleLayers(BackPool);
        View.front_layers = NULL;
        hal_DrawView(&View);
        hal_FlushLists();
        View.front_layers = layer_util_LinkVisibleLayers(LayerPool);
        View.back_layers = NULL;
        View.nodes = nodes;
        hal_DrawView(&View);
        hal_EndFrame();
        hal_RenderFrame();
        if (done == true) {
            break;
        }
        CheckSnapKey();
    }

    hal_WaitIdle();
    title_ExitScreen(true);
    sndSilence();
    while (!sndIsIdle()) {
    }
}

#ifndef TEXT_STAT_TIME
#define TEXT_STAT_TIME 201 /* five: what the player reached */
#define TEXT_STAT_KILLS 202
#define TEXT_STAT_ACCURACY 203
#define TEXT_STAT_FRIENDLIES 204
#define TEXT_STAT_BONUS 205
#endif
#ifndef TEXT_REQUIRED_TIME
#define TEXT_REQUIRED_TIME 206 /* five: what the medal asks for */
#define TEXT_REQUIRED_KILLS 207
#define TEXT_REQUIRED_ACCURACY 208
#define TEXT_REQUIRED_FRIENDLIES 209
#define TEXT_REQUIRED_BONUS 210
#endif
#ifndef TEXT_LIVES_LEFT
#define TEXT_LIVES_LEFT 211
#endif
#ifndef TEXT_ONE_LIFE_LEFT
#define TEXT_ONE_LIFE_LEFT 212
#endif
#ifndef TEXT_NEW_MEDAL
#define TEXT_NEW_MEDAL 215 /* takes the medal's name */
#endif
#ifndef TEXT_NO_NEW_MEDAL
#define TEXT_NO_NEW_MEDAL 216
#endif
#ifndef TEXT_NEW_RANK
#define TEXT_NEW_RANK 217 /* takes the sentence on the medal */
#endif
#ifndef TEXT_SAME_RANK
#define TEXT_SAME_RANK 218 /* takes the sentence on the medal */
#endif

/* Turns the Rebel logo to where it is at time, with its lights and its reflection, and puts it into
   the view, which gets LogoLights as its lights. scale, 0 to 1, is how far the logo has come: its
   size, and one turn about Z. At 0.05 or less nothing happens. title_LoadRebelLogo has to have found
   the reflecting face. */
void __cdecl title_DrawRebelLogo(hal_view *view, float scale, float time)
{
    hal_vec3 eye;

    if (scale > 0.05f) {
        LogoLights[1].dir.x = (float)sin(time / 45.0f);
        LogoLights[1].dir.y = (float)cos(time / 45.0f);
        LogoLights[1].dir.z = 0.0f;
        hal_vec_Normalize(&LogoLights[1].dir);

        eye.x = (float)(cos(time * 1.1f * PI / 180.0f) * 0.4f);
        eye.y = (float)(sin(time * 1.3f * PI / 180.0f) * 0.4f);
        eye.z = (float)(sin(time * PI / 180.0f) * 0.1f + 8.0);
        /* note: the reflection is worked out with the matrix of the call before */
        craft_fx_SetViewCoords(RebelRefFaceNode->fn, &RebelLogo[0]->parts[0].matrix, &eye);

        hal_mtx_SetScale(&RebelLogo[0]->parts[0].matrix, scale * 1.65f * 1.075f, scale * 1.65f * 1.075f,
                         scale * 1.65f * 1.075f);
        hal_mtx_RotateX(&RebelLogo[0]->parts[0].matrix,
                        (float)(sin(time / 39.0f) * 2.5 + 180.0 + sin(time / 67.0f) * 1.2f));
        hal_mtx_RotateY(&RebelLogo[0]->parts[0].matrix,
                        (float)(sin(time / 47.0f) * 2.5 + sin(time / 53.0f) * 1.1f));
        hal_mtx_RotateZ(&RebelLogo[0]->parts[0].matrix, math_utility_EaseInOut(scale) * 360.0f + 180.0f);
        hal_mtx_Translate(&RebelLogo[0]->parts[0].matrix, 0.0f, -0.10000001f, 15.0f);

        view->lights = LogoLights;
        object_SetMeshFormat(RebelLogo[0], NULL, HAL_MESH_DYNAMIC, HAL_MESH_UNLIT);

        RebelLogo[0]->parts[0].next = view->nodes;
        if (RebelLogo[0]->parts[0].next != NULL) {
            RebelLogo[0]->parts[0].next->prev = &RebelLogo[0]->parts[0];
        }
        RebelLogo[0]->parts[0].prev = NULL;
        view->nodes = &RebelLogo[0]->parts[0];
    }
}

/* Loads the tally screen's two sound groups and four songs and sets the volumes of effects and
   music. */
void __cdecl title_InitTallySound(void)
{
    audio_PushGroup(SOUND_GROUP_TALLY_WAIT);
    audio_PushGroup(SOUND_GROUP_JINGLES);
    audio_LoadSong(game_thread_id, SONG_C2L5_THEME);
    audio_LoadSong(game_thread_id, SONG_JINGLE01);
    audio_LoadSong(game_thread_id, SONG_JINGLE02);
    audio_LoadSong(game_thread_id, SONG_JINGLE03);
    sndVolume(MAX_VOLUME, 50, SND_FX_VOLGROUPS);
    sndVolume(120, 50, SND_MUSIC_VOLGROUPS);
}

/* Loads the medal and gives its three layers the reflection map as their material, then loads the
   Rebel logo, which the tally screen shows for a level that has no medal. view is not used. */
void __cdecl title_LoadMedal(hal_view *view)
{
    char node_name[16];
    uchar layer_num;
    hal_node *tn;

    object_LoadHMTAndHOB("frontend/medal/medal", NULL, 0, 0);
    Medal = object_CreateInstance("medal");
    if (Medal == NULL) {
        _assert("Medal", TITLE_C_FILE, 5638);
    }
    object_SetMeshFormat(Medal, NULL,
                         4 << HAL_MESH_DITHER_SHIFT | HAL_MESH_NO_DEPTH_TEST | HAL_MESH_NO_DEPTH_WRITE, 0);

    for (layer_num = 0; layer_num < 3; layer_num++) {
        sprintf(node_name, "layer_%d", layer_num);
        tn = object_FindTNode(Medal, node_name, NULL);
        if (tn == NULL) {
            _assert("tn", TITLE_C_FILE, 5646);
        }
        MedalFaces[layer_num] = tn->meshes->instance_of;
        MedalFaces[layer_num]->format &= ~HAL_MESH_CACHE;
        object_ReplaceFaceMaterial(MedalFaces[layer_num], OBJECT_ANY_MATERIAL, RefMat);
    }

    title_LoadRebelLogo(false, true);
}

/* Loads the Rebel logo and makes one instance of it, or three with for_slots, which also sets bit
   0x200000 of their meshes' format. With reflect the logo's mesh "wnd_a" gets the reflection map as
   its material and is kept in RebelRefFaceNode, which is NULL otherwise. The program's one call is
   for a single, reflecting logo. */
void __cdecl title_LoadRebelLogo(bool for_slots, bool reflect)
{
    uchar i;

    object_LoadHMTAndHOB("gnrc_stuff/r_logo_ref", NULL, 0, 0);
    for (i = 0; i < (for_slots ? 3 : 1); i++) {
        RebelLogo[i] = object_CreateInstance("r_logo_ref");
        if (RebelLogo[i] == NULL) {
            _assert("RebelLogo[i]", TITLE_C_FILE, 3084);
        }
        object_SetMeshFormat(RebelLogo[i], NULL,
                             1 << HAL_MESH_DITHER_SHIFT | HAL_MESH_NO_DEPTH_TEST | HAL_MESH_NO_DEPTH_WRITE |
                                 HAL_MESH_CACHE,
                             0);
        if (for_slots) {
            object_SetMeshFormat(RebelLogo[i], NULL, 0x200000, 0);
        }
    }

    if (reflect) {
        RebelRefFaceNode = object_FindSNode(RebelLogo[0], "wnd_a");
        if (RebelRefFaceNode == NULL) {
            _assert("RebelRefFaceNode", TITLE_C_FILE, 3093);
        }
        RebelRefFaceNode->fn->format &= ~HAL_MESH_CACHE;
        RebelRefFaceNode->fn->format |= 4 << HAL_MESH_DITHER_SHIFT;
        object_ReplaceFaceMaterial(RebelRefFaceNode->fn, OBJECT_ANY_MATERIAL, RefMat);
    } else {
        RebelRefFaceNode = NULL;
    }
}

/* Turns the medal to where it is at time, with its lights and the reflections on its three layers,
   and puts the layers into the view, layer_0 first; the view gets MedalLights as its lights. scale,
   0 to 1, is how far the medal has come: its size, and one turn about Z. wobble, 0 to 1, takes it
   through one more turn, smaller in the middle of it. At a scale of 0.05 or less nothing happens. */
void __cdecl title_DrawMedal(hal_view *view, float scale, float time, float wobble)
{
    hal_matrix mtx;
    hal_node *tn;
    float pulse;
    uchar layer_num;
    hal_vec3 eye;
    char node_name[12];

    if (scale > 0.05f) {
        MedalLights[0].dir.z = 0.5f;
        MedalLights[1].dir.x = (float)sin(time / 45.0f);
        MedalLights[1].dir.y = (float)cos(time / 45.0f);
        MedalLights[1].dir.z = 0.5f;
        hal_vec_Normalize(&MedalLights[0].dir);
        hal_vec_Normalize(&MedalLights[1].dir);
        view->lights = MedalLights;
        object_SetMeshFormat(Medal, NULL, HAL_MESH_DYNAMIC, HAL_MESH_UNLIT);

        eye.x = (float)(cos(time * 1.1f * PI / 180.0f) * 0.9f);
        eye.y = (float)(sin(time * 1.3f * PI / 180.0f) * 0.8f);
        eye.z = (float)(sin(time * PI / 180.0f) * 0.5 + 6.0);
        /* note: the reflections are worked out with the matrix the medal's first node has here, before
           the layers get theirs below */
        title_MapReflection(MedalFaces[0], &Medal->parts[0].matrix, &eye, 0.5f);
        title_MapReflection(MedalFaces[1], &Medal->parts[0].matrix, &eye, 2.5f);
        title_MapReflection(MedalFaces[2], &Medal->parts[0].matrix, &eye, 1.0f);

        hal_mtx_SetScale(&mtx, scale * 1.54f, scale * 1.54f, scale * 1.54f);
        pulse = math_utility_EaseInOut(wobble);
        if (pulse > 0.5f) {
            pulse = 1.0f - pulse;
        }
        pulse = 1.0f - pulse / 1.4f;
        hal_mtx_Scale(&mtx, pulse, pulse, pulse);
        hal_mtx_RotateX(&mtx, (float)(sin(time / 29.0f) * 2.5 + 180.0));
        hal_mtx_RotateY(&mtx, (float)(sin(time / 37.0f) * 2.5));
        hal_mtx_RotateZ(&mtx, math_utility_EaseInOut(scale) * 360.0f + 180.0f);
        hal_mtx_RotateZ(&mtx, math_utility_EaseInOut(wobble) * 360.0f);
        hal_mtx_Translate(&mtx, 0.0f, 0.0f, 15.0f);

        /* each layer goes before those already in the view */
        for (layer_num = 0; layer_num < 3; layer_num++) {
            sprintf(node_name, "layer_%d", 2 - layer_num);
            tn = object_FindTNode(Medal, node_name, NULL);
            if (tn == NULL) {
                _assert("tn", TITLE_C_FILE, 5704);
            }
            tn->matrix = mtx;

            tn->next = view->nodes;
            if (tn->next != NULL) {
                tn->next->prev = tn;
            }
            tn->prev = NULL;
            view->nodes = tn;
        }
    }
}

/* Sets the colors of the lights for the level's medal, the best one so far: those of the medal, or, for
   MEDAL_NONE, those of the Rebel logo shown in its place. medal is not used. */
void __cdecl title_SetMedalColors(object_inst *medal, uchar medal_type)
{
    switch (medal_type) {
    case MEDAL_NONE:
        LogoLights[0].color[0] = 0.20769233f;
        LogoLights[0].color[1] = 0.2f;
        LogoLights[0].color[2] = 0.1923077f;
        LogoLights[1].color[0] = 1.4f;
        LogoLights[1].color[1] = 1.344f;
        LogoLights[1].color[2] = 1.316f;
        break;
    case MEDAL_BRONZE:
        MedalLights[0].color[0] = 0.1f;
        MedalLights[0].color[1] = 0.078f;
        MedalLights[0].color[2] = 0.078f;
        MedalLights[1].color[0] = 1.17f;
        MedalLights[1].color[1] = 0.7f;
        MedalLights[1].color[2] = 0.49f;
        break;
    case MEDAL_SILVER:
        MedalLights[0].color[0] = 0.1f;
        MedalLights[0].color[1] = 0.1f;
        MedalLights[0].color[2] = 0.1f;
        MedalLights[1].color[0] = 1.4f;
        MedalLights[1].color[1] = 1.4f;
        MedalLights[1].color[2] = 1.4f;
        break;
    case MEDAL_GOLD:
        MedalLights[0].color[0] = 0.0f;
        MedalLights[0].color[1] = 0.0f;
        MedalLights[0].color[2] = 0.0f;
        MedalLights[1].color[0] = 1.7f;
        MedalLights[1].color[1] = 1.19f;
        MedalLights[1].color[2] = 0.0f;
        break;
    }
}

/* Loads the shadow of the Rebel logo, or of the medal, into TallyShadow and TallyShadowLayer, and the
   medal's shadow once more, in black, as FadeLayer. Both layers start hidden. */
void __cdecl title_LoadTallyShadows(bool rebel)
{
    TallyShadow = backdrop_Load(rebel ? "rebel_sh" : "medal_sh", 64, 64, true);
    TallyShadowLayer = backdrop_GetLayer(TallyShadow);
    TallyShadowLayer->flags |= 0x8c00000 | LAYER_COLORED | LAYER_TRANSLUCENT;
    TallyShadowLayer->r = 10;
    TallyShadowLayer->g = 0;
    TallyShadowLayer->b = 0;
    TallyShadowLayer->a = rebel ? 255 : 200;
    layer_util_AddLayer(BackPool, TallyShadowLayer, 15);

    FadeLayer = backdrop_GetLayer(backdrop_Load("medal_sh", 64, 64, true));
    FadeLayer->flags |= 0x2400000 | LAYER_COLORED | LAYER_TRANSLUCENT;
    FadeLayer->r = 0;
    FadeLayer->g = 0;
    FadeLayer->b = 0;
    FadeLayer->a = 255;
    layer_util_AddLayer(LayerPool, FadeLayer, 15);
}

/* Scales the shadow with the medal or the Rebel logo, for which it is a little larger, and places it
   at (14, 18) less 128 times its scale. At a scale of 0.05 or less, where neither
   is drawn, the shadow is hidden. */
void __cdecl title_UpdateTallyShadow(float scale, bool rebel)
{
    if (scale > 0.05f) {
        TallyShadowLayer->scale_x = scale * 1.675f * 512.0f / 640.0f * (rebel ? 1.075f : 1.0f);
        TallyShadowLayer->scale_y = scale * 1.675f * (rebel ? 1.075f : 1.0f);
        backdrop_SetPos(TallyShadow, (short)(-128.0f * TallyShadowLayer->scale_x + 14.0f),
                        (short)(-128.0f * TallyShadowLayer->scale_y + 18.0f));
    }
    layer_util_SetLayerVisible(BackPool, TallyShadowLayer, scale > 0.05f);
}

/* Loads the heading's image for the mode, in the player's language unless the mode is
   TALLY_MODE_GAME_OVER, and shows it as TallyHeading, still with an alpha of 0. */
void __cdecl title_LoadTallyHeading(uchar mode)
{
    char *images[NUM_TALLY_MODES] = { "ty_complete", "ty_failed", "ty_failed", "ty_over" };
    float scales[NUM_TALLY_MODES] = { 1.0f, 1.0f, 1.0f, 1.0f };
    char image_name[32];
    char *lang_id;

    strcpy(image_name, images[mode]);
    if (mode != TALLY_MODE_GAME_OVER) {
        if (current_game.Language == LANGUAGE_GERMAN) {
            sprintf(image_name, "%s_d", images[mode]);
        }
        if (current_game.Language == LANGUAGE_FRENCH) {
            sprintf(image_name, "%s_f", images[mode]);
        }
        if (current_game.Language == LANGUAGE_ITALIAN) {
            sprintf(image_name, "%s_i", images[mode]);
        }
        if (current_game.Language == LANGUAGE_SPANISH) {
            sprintf(image_name, "%s_s", images[mode]);
        }

        /* a translation table in one of the four languages goes before current_game.Language */
        lang_id = lngm_Translate("\\LANGID\\en");
        if (strcmp(lang_id, "de") == 0) {
            sprintf(image_name, "%s_d", images[mode]);
        } else if (strcmp(lang_id, "fr") == 0) {
            sprintf(image_name, "%s_f", images[mode]);
        } else if (strcmp(lang_id, "sp") == 0) {
            sprintf(image_name, "%s_s", images[mode]);
        } else if (strcmp(lang_id, "it") == 0) {
            sprintf(image_name, "%s_i", images[mode]);
        }
    }

    TallyHeading = backdrop_GetLayer(backdrop_Load(image_name, 64, 64, true));
    TallyHeading->flags |= 0x6c00000 | LAYER_COLORED | LAYER_TRANSLUCENT;
    memcpy(&TallyHeading->r, AmberColor, sizeof(AmberColor)); /* r, g, b and a */
    TallyHeading->a = 0;
    TallyHeading->scale_x = scales[mode];
    TallyHeading->scale_y = scales[mode];
    TallyHeading->x = -224.0f * TallyHeading->scale_x;
    TallyHeading->y = -96.0f * TallyHeading->scale_y;
    layer_util_AddLayer(LayerPool, TallyHeading, 15);
    layer_util_SetLayerVisible(LayerPool, TallyHeading, true);
}

/* Enters the level's result in the player's progress, saves the game, and prints the tally's texts.
   In mode TALLY_MODE_COMPLETE the level's medal goes up to the one the stats earn, and the level's
   upgrade is awarded; in the others stats->Time is set to 0. The rank, the all-mission bonuses and the saved
   game are brought up to date in every mode. Returns the level's medal, the best one so far: 0 for
   none. */
uchar __cdecl title_SetupTally(level_stats *stats, uchar level, uchar mode)
{
    char text[256];
    char alt_text[256];
    ushort tabs[3];
    ushort text_len;
    ushort alt_len;
    ushort i;
    uchar met_mask;
    uchar rank;
    uchar old_rank;
    uchar accuracy;
    uchar next_medal;
    uchar new_medal;
    uchar new_best;
    medal_requirements *reqs;
    char *bonus_text;
    char *format;
    char *name;
    char *dst;

    tabs[0] = 192;
    tabs[1] = 284;
    tabs[2] = 294;
    new_best = false;
    old_rank = current_progress.rank[0];

    if (mode != TALLY_MODE_COMPLETE) {
        stats->Time = 0;
    }
    if (mode == TALLY_MODE_COMPLETE) {
        new_medal = medals_GetMedal(level, stats);
        if (new_medal > current_progress.level_medals[level]) {
            current_progress.level_medals[level] = new_medal;
            load_save_UpdateHighScores(level);
            new_best = true;
        }
        load_save_AwardLevelUpgrade(level);
    }

    /* the medal to win next; the gold one stays */
    next_medal = (uchar)(current_progress.level_medals[level] == MEDAL_GOLD
                             ? MEDAL_GOLD
                             : current_progress.level_medals[level] + 1);
    reqs = medals_GetRequirements(level, next_medal);
    met_mask = medals_CheckRequirements(reqs, stats);
    accuracy = medals_GetAccuracy(stats);
    rank = medals_GetRank(current_progress.level_medals);
    bonus_text = mode == TALLY_MODE_COMPLETE ? load_save_GetUpgradeText(level) : NULL;
    current_progress.rank[0] = rank;
    FUN_0043b48e();
    main_frontend_AwardMedalBonuses(current_progress.level_medals);
    load_save_SaveGame(current_game.SlotId);
    FUN_0043b482(4);

    /* the mode's text and the level's name */
    fonts_Print(TEXT_FONT, TextResource_GetText(TallyModeText[mode]), 14, SCREEN_LEFT, -100);
    fonts_Print(TEXT_FONT, TextResource_GetText(TallyModeText[mode]), 15, SCREEN_LEFT + 1, -98);
    fonts_Print(MENU_FONT, TextResource_GetText(level), 0, SCREEN_LEFT, -140);
    fonts_Print(MENU_FONT, TextResource_GetText(level), 1, SCREEN_LEFT + 1, -138);

    /* the lives left after a failure, or the upgrade won */
    if (current_progress.lives[0] > 0 && mode != TALLY_MODE_COMPLETE) {
        format = TextResource_GetText(current_progress.lives[0] != 1 ? TEXT_LIVES_LEFT : TEXT_ONE_LIFE_LEFT);
        sprintf(text, format, current_progress.lives[0]);
    } else {
        text[0] = '\0';
    }
    if (bonus_text != NULL) {
        strcpy(text, bonus_text);
    }
    fonts_Print(TEXT_FONT, text, 2, SCREEN_LEFT, -72);
    fonts_Print(TEXT_FONT, text, 3, SCREEN_LEFT + 1, -70);

    /* the next medal, and the titles of the stats */
    name = TextResource_GetText(next_medal + TEXT_MEDAL_NAMES);
    format = TextResource_GetText(TEXT_NEXT_MEDAL);
    sprintf(text, format, name);
    fonts_Print(TEXT_FONT, text, 4, -212, (short)((level != LEVEL_BRONZE_BONUS ? -28 : 0) - 22));
    fonts_Print(TEXT_FONT, text, 5, -211, (short)((level != LEVEL_BRONZE_BONUS ? -28 : 0) - 20));
    fonts_SetTabStops(TEXT_FONT, tabs, 3);
    fonts_SetFormat(FONTS_FORMAT_LEFT, 0, 0);
    fonts_Print(TEXT_FONT,
                TextResource_GetText(level == LEVEL_BRONZE_BONUS ? TEXT_BRONZE_BONUS_TITLES : TEXT_STATS_TITLES),
                6, -202, -15);
    fonts_Print(TEXT_FONT,
                TextResource_GetText(level == LEVEL_BRONZE_BONUS ? TEXT_BRONZE_BONUS_TITLES : TEXT_STATS_TITLES),
                7, -201, -13);

    if (level == LEVEL_BRONZE_BONUS) {
        /* this level has one result, its medal, which medals_GetMedal takes from stats->FriendliesSaved */
        ushort medal_texts[4];

        medal_texts[0] = 99;
        medal_texts[1] = 99;
        medal_texts[2] = 98;
        medal_texts[3] = 97;
        if (current_progress.level_medals[level] != MEDAL_GOLD) {
            sprintf(text, "\n\n\t\t\t%s", TextResource_GetText(medal_texts[next_medal]));
            sprintf(alt_text, "\n\n\t%s",
                    TextResource_GetText(medal_texts[current_progress.level_medals[level]]));
        } else {
            name = TextResource_GetText(medal_texts[3]);
            format = TextResource_GetText(medal_texts[3]);
            sprintf(text, "\n\n\t%s\t\t%s", format, name);
            alt_text[0] = '\0';
        }
    } else {
        /* a line for each stat: in text where the requirement is met, else in alt_text, which lies
           over it in another color; the requirement itself is always in text */
        alt_text[0] = '\0';
        text[0] = alt_text[0];
        alt_len = 0;
        text_len = alt_len;
        for (i = 0; i < 5; i++) {
            dst = met_mask & 1 << i ? &text[text_len] : &alt_text[alt_len];
            switch (i) {
            case 0:
                sprintf(dst, TextResource_GetText(TEXT_STAT_TIME), stats->Time / 60, stats->Time % 60);
                sprintf(text + strlen(text), TextResource_GetText(TEXT_REQUIRED_TIME), reqs->MaxTime / 60,
                        reqs->MaxTime % 60);
                break;
            case 1:
                sprintf(dst, TextResource_GetText(TEXT_STAT_KILLS), stats->Kills);
                sprintf(text + strlen(text), TextResource_GetText(TEXT_REQUIRED_KILLS), reqs->MinKills);
                break;
            case 2:
                sprintf(dst, TextResource_GetText(TEXT_STAT_ACCURACY), accuracy);
                sprintf(text + strlen(text), TextResource_GetText(TEXT_REQUIRED_ACCURACY), reqs->MinAccuracy);
                break;
            case 3:
                sprintf(dst, TextResource_GetText(TEXT_STAT_FRIENDLIES), stats->FriendliesSaved);
                sprintf(text + strlen(text), TextResource_GetText(TEXT_REQUIRED_FRIENDLIES),
                        reqs->MinFriendliesSaved);
                break;
            case 4:
                sprintf(dst, TextResource_GetText(TEXT_STAT_BONUS), stats->Bonus);
                sprintf(text + strlen(text), TextResource_GetText(TEXT_REQUIRED_BONUS), reqs->MinBonus);
                break;
            }
            sprintf(alt_text + strlen(alt_text), "\n");
            text_len = (ushort)strlen(text);
            alt_len = (ushort)strlen(alt_text);
        }
    }
    fonts_Print(TEXT_FONT, text, 8, -202, -15);
    fonts_Print(TEXT_FONT, text, 9, -201, -13);
    fonts_Print(TEXT_FONT, alt_text, 10, -202, -15);
    fonts_Print(TEXT_FONT, alt_text, 11, -201, -13);
    fonts_ClearTabStops(TEXT_FONT);
    fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);

    /* the medal won now, and the rank */
    if (new_best == true) {
        name = TextResource_GetText(current_progress.level_medals[level] + TEXT_MEDAL_NAMES);
        format = TextResource_GetText(TEXT_NEW_MEDAL);
        sprintf(alt_text, format, name);
    } else {
        sprintf(alt_text, TextResource_GetText(TEXT_NO_NEW_MEDAL));
    }
    if (rank != old_rank) {
        sprintf(text, TextResource_GetText(TEXT_NEW_RANK), alt_text);
    } else {
        sprintf(text, TextResource_GetText(TEXT_SAME_RANK), alt_text);
    }
    fonts_Print(TEXT_FONT, text, 12, SCREEN_LEFT, 80);
    fonts_Print(TEXT_FONT, text, 13, SCREEN_LEFT + 1, 82);
    fonts_Print(MENU_FONT, TextResource_GetText(rank + TEXT_RANK_NAMES), 2, SCREEN_LEFT,
                (short)((new_best ? 18 : 0) + 132));
    fonts_Print(MENU_FONT, TextResource_GetText(rank + TEXT_RANK_NAMES), 3, SCREEN_LEFT + 1,
                (short)((new_best ? 18 : 0) + 134));

    for (i = 2; i <= 15; i++) {
        fonts_SetLayerScale(TEXT_FONT, i, 1.0f);
        fonts_SetLayerColor(TEXT_FONT, i, BlackColor);
        if (i & 1) {
            layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(TEXT_FONT, i), 25);
        }
    }
    fonts_SetLayerColor(TEXT_FONT, 2, OffWhiteColor);
    fonts_SetLayerScale(TEXT_FONT, 2, 1.1f);
    fonts_SetLayerScale(TEXT_FONT, 3, 1.1f);
    fonts_SetLayerColor(TEXT_FONT, 4, GoldColor);
    fonts_SetLayerColor(TEXT_FONT, 6, GoldColor);
    fonts_SetLayerColor(TEXT_FONT, 8, GreenColor);
    fonts_SetLayerColor(TEXT_FONT, 10, LightRedColor);
    fonts_SetLayerColor(TEXT_FONT, 12, OffWhiteColor);
    fonts_SetLayerColor(TEXT_FONT, 14, GoldColor);

    for (i = 0; i < 4; i++) {
        if (i & 1) {
            fonts_SetLayerColor(MENU_FONT, i, BlackColor);
            layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(MENU_FONT, i), 25);
        } else {
            fonts_SetLayerColor(MENU_FONT, i, OffWhiteColor);
        }
        fonts_SetLayerScale(MENU_FONT, i, i < 2 ? 0.8f : 0.75f);
    }

    /* note: nothing reads these three */
    SHORT_006492e4 = 0;
    FLOAT_006492e0 = 5.0f;
    SHORT_0064985c = 0;
    return current_progress.level_medals[level];
}

/* Sets the alpha, 0 to 1, of all the texts title_SetupTally prints; 1 gives a layer 254, not 255. dt
   is not used. */
void __cdecl title_SetTallyAlpha(float alpha, float dt)
{
    uchar layer_alpha;
    uchar layer_num;

    layer_alpha = (uchar)(alpha * 254.0f);
    for (layer_num = 0; layer_num < 4; layer_num++) {
        fonts_SetLayerAlpha(MENU_FONT, layer_num, layer_alpha);
    }
    for (layer_num = 2; layer_num < 16; layer_num++) {
        fonts_SetLayerAlpha(TEXT_FONT, layer_num, layer_alpha);
    }
}

/* Runs the credits screen, from its set-up to its tear-down. It ends when the script's last page has
   been shown or when the player presses accept or cancel; then it fades out and waits until all sound
   has stopped. */
void __cdecl title_RunCredits(uchar player)
{
    title_credits *c;
    float dt;
    float fade;
    float fade_in;
    float song_time;
    int state;
    bool song_started;
    bool done;

    title_InitCredits();
    Background = backdrop_LoadJpeg("credits", HAL_FORMAT_RGB16, 64, 30, 0, game_thread_id);
    title_InitCreditsSound();
    layer_util_AddLayer(LayerPool, backdrop_GetLayer(Background), 10);
    layer_util_SetLayerVisible(LayerPool, backdrop_GetLayer(Background), true);
    backdrop_SetPos(Background, -SCREEN_WIDTH / 2, -CREDITS_HEIGHT / 2);

    FadeLayer = backdrop_GetLayer(backdrop_Load("medal_sh", 64, 64, true));
    FadeLayer->flags |= 0x2400000 | LAYER_COLORED | LAYER_TRANSLUCENT;
    FadeLayer->r = 0;
    FadeLayer->g = 0;
    FadeLayer->b = 0;
    FadeLayer->a = 255;
    layer_util_AddLayer(BackPool, FadeLayer, 15);

    c = title_CreateCredits();
    ScreenTime = 0.0f;
    fade = 1.0f;
    song_time = 0.0f;
    song_started = false;
    done = false;
    state = 0;
    CreditsDone = false;
    fade_in = 1.0f;

    for (;;) {
        dt = main_frontend_GetFrameTime();
        dt *= 1.1843f;
        gsys_ReadInput();
        buttons_Poll();
        ScreenTime += dt * 30.0f;
        rand();
        song_time += dt;
        if (song_time > 0.5f && !song_started) {
            SongSeq = sndSeqPlay(SOUND_GROUP_CREDITS, SONG_CREDITS, audio_GetSongData(SONG_CREDITS), NULL);
            song_started = true;
        }
        View.nodes = NULL;

        switch (state) {
        case 0: /* the credits run */
            fade_in -= dt * 1.5f;
            if (fade_in < 0.0f) {
                fade_in = 0.0f;
            }
            title_UpdateCredits(c, fade, dt);
            if (CreditsDone || (buttons_GetPressed(player) & (BUTTONS_ACCEPT | BUTTON_CANCEL)) != 0) {
                state = 1;
            }
            break;
        case 1: /* they run on for a moment before the screen fades */
            fade -= dt;
            if (fade < 0.0f) {
                fade = 0.0f;
            }
            /* note: fade is not passed on, so the text does not fade with it */
            title_UpdateCredits(c, 1.0f, dt);
            if (fade == 0.0f && !backdrop_IsFading()) {
                backdrop_StartFade(BackPool, &View, 16.0f);
                sndSeqVolume(0, 400, SongSeq, SND_SEQVOL_STOP);
                state = 2;
            }
            break;
        case 2: /* the screen fades out */
            if (backdrop_UpdateFade(BackPool, &View, dt)) {
                done = true;
            }
            break;
        }

        /* The shadow that covers the screen at first shrinks to its centre. */
        if (fade_in > 0.05f) {
            FadeLayer->scale_x = math_utility_EaseInOut(fade_in) * 5.0f;
            FadeLayer->scale_y = math_utility_EaseInOut(fade_in) * 5.0f;
            FadeLayer->x = -128.0f * FadeLayer->scale_x;
            FadeLayer->y = -128.0f * FadeLayer->scale_y;
        }
        layer_util_SetLayerVisible(BackPool, FadeLayer, fade_in > 0.05f);
        if (done == true) {
            break;
        }

        FUN_00573d40();
        hal_BeginFrame();
        View.front_layers = layer_util_LinkVisibleLayers(LayerPool);
        hal_DrawView(&View);
        hal_FlushLists();
        View.front_layers = layer_util_LinkVisibleLayers(BackPool);
        hal_DrawView(&View);
        hal_EndFrame();
        hal_RenderFrame();
        CheckSnapKey();
    }

    hal_WaitIdle();
    backdrop_EndFade(BackPool, &View);
    title_ExitScreen(false);
    sndSilence();
    while (!sndIsIdle()) {
    }
    sndDeactivateReverb();
}

/* Sets up the credits screen's view, 640 x 300 about its centre, and creates its two layer pools:
   LayerPool for the picture and the text, BackPool for what is drawn over them. */
void __cdecl title_InitCredits(void)
{
    View.lights = NULL;
    View.front_layers = NULL;
    View.back_layers = NULL;
    View.width = SCREEN_WIDTH;
    View.height = CREDITS_HEIGHT;
    View.center_x = SCREEN_WIDTH / 2;
    View.center_y = CREDITS_HEIGHT / 2;
    View.fov = 45.0f;
    View.near_clip = 0.1171875f;
    View.far_clip = 93.75f;
    hal_EnableClear(false);
    hal_SetDitherMode(0);
    FUN_00573d40();
    hal_mtx_SetIdentity(&View.matrix);
    LayerPool = layer_util_CreatePool(64);
    BackPool = layer_util_CreatePool(8);
    game_frame_count = 0;
    backdrop_Init(5);
}

/* Switches the credits' reverb on, loads their sound group and song, and sets the volumes of effects
   and music. */
void __cdecl title_InitCreditsSound(void)
{
    CreditsReverb.buf_size = 160;
    CreditsReverb.ref_num = 1;
    CreditsReverb.ref_off[0] = 160;
    CreditsReverb.ref_vol[0] = 120;
    CreditsReverb.fb_vol = 50;
    CreditsReverb.filter = 1;
    CreditsReverb.filter_coef[0] = 1310;
    CreditsReverb.filter_coef[1] = 3932;
    CreditsReverb.filter_coef[2] = 6553;
    CreditsReverb.filter_coef[3] = 2048;
    sndActivateReverb(&CreditsReverb);
    audio_PushGroup(SOUND_GROUP_CREDITS);
    audio_LoadSong(game_thread_id, SONG_CREDITS);
    sndVolume(MAX_VOLUME, 50, SND_FX_VOLGROUPS);
    sndVolume(120, 50, SND_MUSIC_VOLGROUPS);
}

/* Allocates the state of the credits, set to the start of their script, and loads their font into
   LayerPool, which has to exist. */
title_credits *__cdecl title_CreateCredits(void)
{
    title_credits *c;
    uchar i;

    c = gsys_malloc(sizeof(title_credits), 0);
    if (c == NULL) {
        _assert("c", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6280);
    }
    memset(c, 0, sizeof(title_credits));
    fonts_LoadFont(LayerPool, CREDITS_FONT, CREDITS_FONT_LAYERS, 4096);
    fonts_AddLayersToPool(CREDITS_FONT, 20);
    for (i = 0; i < CREDITS_FONT_LAYERS; i++) {
        fonts_GetLayer(CREDITS_FONT, i); /* note: the result is not used */
        fonts_SetLayerColor(CREDITS_FONT, i, LightBlueColor);
    }
    c->Script = CreditsScript;
    c->Cur = c->Script;
    c->Mode = CREDITS_MODE_PAGES;
    c->State = CREDITS_NEXT_PAGE;
    c->Quit = false;
    return c;
}

/* Advances the credits by dt: prints the next page, fades it in, holds it and fades it out, or, in
   the script's column part, scrolls the columns. Then sets the alpha of the text layers in use to
   that of the page times fade, 0 to 1. Every page is held for 6 of dt's units, whatever the script
   says. Sets CreditsDone, and goes no further, when that time of a page with "#q" is over. */
void __cdecl title_UpdateCredits(title_credits *c, float fade, float dt)
{
    uchar i;
    uchar alpha;

    switch (c->State) {
    case CREDITS_NEXT_PAGE:
        c->LayerMask = title_PrintCreditsPage(c);
        if (c->LayerMask != 0) {
            for (i = 0; i < CREDIT_NUM_LAYERS; i++) {
                if ((c->LayerMask & (1 << i)) == 0) {
                    layer_util_SetLayerVisible(LayerPool, fonts_GetLayer(CREDITS_FONT, i), false);
                }
            }
            c->Fade = 0.0f;
            c->State = CREDITS_FADE_IN;
        } else if (c->Mode == CREDITS_MODE_COLUMNS) {
            title_AllocCreditColumns(c);
            c->Fade = 0.0f;
            c->State = CREDITS_SCROLL;
            break;
        }
        /* fall through */
    case CREDITS_FADE_IN:
        c->Fade += dt * 3.0f;
        if (c->Fade > 1.0f) {
            /* note: this replaces the time that title_PrintCreditsPage read from the script */
            c->Hold = 6.0f;
            c->Fade = 1.0f;
            c->State = CREDITS_HOLD;
        }
        break;
    case CREDITS_HOLD:
        c->Hold -= dt;
        if (c->Hold < 0.0f) {
            if (c->Quit) {
                CreditsDone = true;
            } else {
                c->State = CREDITS_FADE_OUT;
            }
        }
        break;
    case CREDITS_FADE_OUT:
        c->Fade -= dt * 3.0f;
        if (c->Fade < 0.0f) {
            c->Fade = 0.0f;
            c->State = CREDITS_NEXT_PAGE;
        }
        break;
    case CREDITS_SCROLL:
        c->Fade += dt / 3.0f;
        if (c->Fade > 1.0f) {
            c->Fade = 1.0f;
        }
        if (title_ScrollCreditColumns(c, dt)) {
            while (*c->Cur++ != '~') {
            }
            c->Fade = 0.0f;
            c->State = CREDITS_NEXT_PAGE;
        }
        break;
    }

    alpha = (uchar)(c->Fade * fade * 254.0f);
    for (i = 0; i < CREDIT_NUM_LAYERS; i++) {
        if ((c->LayerMask & (1 << i)) != 0) {
            fonts_SetLayerAlpha(CREDITS_FONT, i, alpha);
        }
    }
}

/* Prints the next page of the script, one text layer for each piece of text, moves the page up by
   half its height and returns the mask of the layers it took. The script is text with these codes:
     #s:N        prints the text so far and starts a new one, in size N (0 to 2)
     #l #c #r    aligns the text left, centered, right, and leaves the group's columns
     #g:N        starts a group of N columns (1 to 3) here
     #e:N        goes on in column N of the group, at its top
     #p:N        leaves a gap of N times half the font's height
     #m:N        sets Mode; 1 ends the call at once with the result 0, the columns' text comes next
     #q          sets Quit: this page is the last
     ##:N        prints the text and ends the page; Hold is N, until title_UpdateCredits sets its own
   The end of the script ends the page too, without its last text, and starts over from the top. */
uint __cdecl title_PrintCreditsPage(title_credits *c)
{
    float size_scales[16] = {0.75f, 0.5f, 0.4f};
    char line[CREDIT_LINE_SIZE];
    layer *l;
    uint curr_layer;
    uint mask;
    uint hold;
    uint i;
    int size;
    int line_size;
    int line_len;
    short curr_groupsize;
    short grp;
    short gap;
    float x;
    float y;
    float group_y;
    float dy;
    float top;
    float bottom;
    float edge;
    char chr;
    bool page_done;

    size = 0;
    group_y = 0.0f;
    y = 0.0f;
    page_done = false;
    curr_layer = CREDIT_NO_LAYER;
    line_len = -1; /* note: text before the first "#s" would be written from line[-1] on */
    curr_groupsize = -1;
    grp = 0;
    fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);

    while (!page_done) {
        chr = *c->Cur++;
        if (chr == '\0') {
            c->Cur = c->Script;
            c->Hold = 5.0f;
            break;
        }
        if (chr == '#') {
            chr = *c->Cur++;
            switch (chr) {
            case 's':
                line_size = size;
                chr = *c->Cur++;
                if (chr != ':') {
                    _assert("chr == ':'", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6427);
                }
                size = *c->Cur++ - '0';
            print_line:
                if (curr_layer != CREDIT_NO_LAYER) {
                    x = SCREEN_LEFT;
                    if (curr_groupsize == 2 && grp == 1) {
                        x -= 128.0f;
                    }
                    if (curr_groupsize == 2 && grp == 2) {
                        x += 128.0f;
                    }
                    if (curr_groupsize == 3 && grp == 1) {
                        x -= 213.0f;
                    }
                    if (curr_groupsize == 3 && grp == 3) {
                        x += 213.0f;
                    }
                    fonts_Print(CREDITS_FONT, line, (ushort)curr_layer, (short)x, (short)y);
                    dy = fonts_SetLayerScale(CREDITS_FONT, (ushort)curr_layer, size_scales[line_size]);
                    l = fonts_GetLayer(CREDITS_FONT, (ushort)curr_layer);
                    l->y -= dy;
                    y = (l->offsets[l->width - 1].y + fonts_GetHeight(CREDITS_FONT)) * l->scale_y + l->y;
                    y += 5.0f;
                }
                curr_layer++;
                line_len = 0;
                if (curr_layer >= CREDIT_NUM_LAYERS) {
                    _assert("curr_layer < CREDIT_NUM_LAYERS",
                            "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6453);
                }
                break;
            case 'p':
                chr = *c->Cur++;
                if (chr != ':') {
                    _assert("chr == ':'", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6458);
                }
                gap = *c->Cur++ - '0';
                if (gap > 9) {
                    _assert("gap <= 9", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6460);
                }
                y += gap * fonts_GetHeight(CREDITS_FONT) / 2.0f;
                break;
            case 'g':
                chr = *c->Cur++;
                if (chr != ':') {
                    _assert("chr == ':'", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6466);
                }
                curr_groupsize = *c->Cur++ - '0';
                if (curr_groupsize < 1 || curr_groupsize > 3) {
                    _assert("curr_groupsize >= 1 && curr_groupsize <= 3",
                            "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6468);
                }
                group_y = y;
                break;
            case 'e':
                chr = *c->Cur++;
                if (chr != ':') {
                    _assert("chr == ':'", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6474);
                }
                grp = *c->Cur++ - '0';
                if (grp < 1 || grp > curr_groupsize) {
                    _assert("grp >= 1 && grp <= curr_groupsize",
                            "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6476);
                }
                y = group_y;
                break;
            case 'l':
                fonts_SetFormat(FONTS_FORMAT_LEFT, SCREEN_WIDTH, 0);
                grp = 0;
                break;
            case 'r':
                fonts_SetFormat(FONTS_FORMAT_RIGHT, SCREEN_WIDTH, 0);
                grp = 0;
                break;
            case 'q':
                c->Quit = true;
                break;
            case 'c':
                fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
                grp = 0;
                break;
            case 'm':
                chr = *c->Cur++;
                if (chr != ':') {
                    _assert("chr == ':'", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6501);
                }
                c->Mode = (uchar)(*c->Cur - '0');
                c->Cur++;
                if (c->Mode == CREDITS_MODE_COLUMNS) {
                    return 0;
                }
                break;
            case '#':
                chr = *c->Cur++;
                if (chr != ':') {
                    _assert("chr == ':'", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6512);
                }
                hold = 0;
                for (;;) {
                    chr = *c->Cur++;
                    if (chr < '0' || chr > '9') {
                        c->Cur--;
                        break;
                    }
                    hold = hold * 10 + (uchar)(chr - '0');
                }
                c->Hold = (float)hold;
                page_done = true;
                line_size = size;
                goto print_line;
            default:
                _assert("FALSE", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6531);
                break;
            }
        } else {
            line[line_len] = chr;
            line_len++;
            line[line_len] = '\0';
        }
    }

    mask = curr_layer != 0 && curr_layer != CREDIT_NO_LAYER ? (1 << curr_layer) - 1 : 0;

    top = 2000.0f;
    bottom = 0.0f;
    for (i = 0; i < CREDIT_NUM_LAYERS; i++) {
        if ((mask & (1 << i)) != 0) {
            l = fonts_GetLayer(CREDITS_FONT, (ushort)i);
            edge = l->y;
            top = top < edge ? top : edge;
            edge = (l->offsets[l->width - 1].y + fonts_GetHeight(CREDITS_FONT)) * l->scale_y + l->y;
            bottom = bottom > edge ? bottom : edge;
        }
    }
    for (i = 0; i < CREDIT_NUM_LAYERS; i++) {
        if ((mask & (1 << i)) != 0) {
            l = fonts_GetLayer(CREDITS_FONT, (ushort)i);
            l->y -= (bottom - top) / 2.0f;
        }
    }
    return mask;
}

/* Allocates the text buffers of the scrolling columns and sets the scroll to its start.
   title_FreeCreditColumns frees them. */
void __cdecl title_AllocCreditColumns(title_credits *c)
{
    uchar i;

    for (i = 0; i < CREDIT_NUM_LAYERS; i++) {
        if (i >= CREDIT_NUM_COLUMNS) {
            c->Mid[i - CREDIT_NUM_COLUMNS] = gsys_malloc(CREDIT_LINE_SIZE, 0);
            if (c->Mid[i - CREDIT_NUM_COLUMNS] == NULL) {
                _assert("c->Mid[i-2]", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6584);
            }
        }
    }
    c->Left = gsys_malloc(CREDIT_COLUMN_SIZE, 0);
    c->Right = gsys_malloc(CREDIT_COLUMN_SIZE, 0);
    if (c->Left == NULL || c->Right == NULL) {
        _assert("c->Left && c->Right", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6590);
    }
    c->Scroll = 0.0f;
    c->ScrollSpeed = 18.5f;
}

/* Prints the lines of the script's column part that lie in the window about the screen's centre, and
   scrolls on by dt. Each line of the script starts in the left column, a tab leads to the right one,
   and a '#' makes the rest of the line a centered line of its own. c->Cur stays at the start of the
   part. Returns true, prints nothing and frees the buffers when the '~' that ends the part comes into
   reach, before a line below the window does; false otherwise. */
bool __cdecl title_ScrollCreditColumns(title_credits *c, float dt)
{
    char *bufs[CREDIT_NUM_LAYERS];
    ushort lens[CREDIT_NUM_LAYERS];
    float mid_y[CREDIT_NUM_LAYERS];
    char *cur;
    layer *l;
    float y;
    float first_y;
    uchar column;
    uchar curr_mid_layer;
    uchar num_layers;
    uchar i;
    char chr;
    bool within_window;
    bool have_first;
    bool past_end;

    first_y = 0.0f;
    bufs[0] = c->Left;
    bufs[1] = c->Right;
    for (i = CREDIT_NUM_COLUMNS; i < CREDIT_NUM_LAYERS; i++) {
        bufs[i] = c->Mid[i - CREDIT_NUM_COLUMNS];
    }
    for (i = 0; i < CREDIT_NUM_LAYERS; i++) {
        layer_util_SetLayerVisible(LayerPool, fonts_GetLayer(CREDITS_FONT, i), false);
        *bufs[i] = '\0';
        lens[i] = 0;
    }

    column = 0;
    num_layers = CREDIT_NUM_COLUMNS;
    curr_mid_layer = CREDIT_NUM_COLUMNS;
    cur = c->Cur;
    y = -c->Scroll - CREDITS_WINDOW;
    within_window = false;
    have_first = false;
    past_end = false;
    while (!past_end) {
        chr = *cur;
        cur++;
        if (chr == '\0') {
            break;
        }
        if (chr == '~') {
            c->Mode = CREDITS_MODE_PAGES;
            title_FreeCreditColumns(c);
            return true;
        }
        if (chr == '\t') {
            column = 1;
        } else if (chr == '#') {
            if (curr_mid_layer >= CREDIT_NUM_LAYERS) {
                _assert("curr_mid_layer<16", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6648);
            }
            column = curr_mid_layer;
            if (within_window == true) {
                curr_mid_layer++;
                num_layers = curr_mid_layer;
            }
            mid_y[column] = y;
        } else if (chr == '\n') {
            if (within_window == true) {
                for (i = 0; i < CREDIT_NUM_COLUMNS; i++) {
                    bufs[i][lens[i]] = '\n';
                    lens[i]++;
                    bufs[i][lens[i]] = '\0';
                }
            }
            column = 0;
            y += fonts_GetLineHeight(CREDITS_FONT) * 0.5f;
            if (y >= -CREDITS_WINDOW && y <= CREDITS_WINDOW) {
                if (!have_first) {
                    first_y = y;
                    have_first = true;
                }
                within_window = true;
            } else {
                within_window = false;
                if (y > CREDITS_WINDOW) {
                    past_end = true;
                }
            }
        } else if (within_window == true) {
            bufs[column][lens[column]] = chr;
            lens[column]++;
            bufs[column][lens[column]] = '\0';
        }
    }

    fonts_SetFormat(FONTS_FORMAT_RIGHT, 0, 0);
    fonts_Print(CREDITS_FONT, c->Left, 0, -7, (short)first_y);
    if (strlen(c->Left) >= 4000) {
        _assert("strlen(c->Left) < 4000", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6689);
    }
    l = fonts_GetLayer(CREDITS_FONT, 0);
    l->scale_y = 0.5f;
    l->scale_x = 0.5f;

    fonts_SetFormat(FONTS_FORMAT_LEFT, 0, 0);
    fonts_Print(CREDITS_FONT, c->Right, 1, 7, (short)first_y);
    if (strlen(c->Right) >= 4000) {
        _assert("strlen(c->Right) < 4000", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c", 6696);
    }
    l = fonts_GetLayer(CREDITS_FONT, 1);
    l->scale_y = 0.5f;
    l->scale_x = 0.5f;

    fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
    for (i = CREDIT_NUM_COLUMNS; i < curr_mid_layer; i++) {
        fonts_Print(CREDITS_FONT, c->Mid[i - CREDIT_NUM_COLUMNS], i, -SCREEN_WIDTH / 2, (short)mid_y[i]);
        if (strlen(c->Mid[i - CREDIT_NUM_COLUMNS]) >= CREDIT_LINE_SIZE) {
            _assert("strlen(c->Mid[i-2]) < 128", "D:\\Scoundrel\\Code\\RoguePC\\src\\frontend\\title.c",
                    6705);
        }
        fonts_SetLayerScale(CREDITS_FONT, i, 0.6f);
    }
    c->LayerMask = (1 << num_layers) - 1;
    c->Scroll += dt * c->ScrollSpeed * 1.007813f;
    return false;
}

/* Frees the text buffers of the scrolling columns; c keeps the pointers. */
void __cdecl title_FreeCreditColumns(title_credits *c)
{
    uchar i;

    gsys_free(c->Left);
    gsys_free(c->Right);
    for (i = CREDIT_NUM_COLUMNS; i < CREDIT_NUM_LAYERS; i++) {
        gsys_free(c->Mid[i - CREDIT_NUM_COLUMNS]);
    }
}

/* Sets the texture coordinates of the textured faces in the mesh's first group from the direction eye
   to vertex, reflected off the surface the vertex's normal stands on; matrix turns the normals and
   transforms the vertices first. The reflected direction's x and z, 1 to -1, give 0 to 2 times scale
   textures. RefNormals and RefTags keep turned normals, for this call only. */
void __cdecl title_MapReflection(hal_mesh *mesh, hal_matrix *matrix, hal_vec3 *eye, float scale)
{
    hal_quad *face;
    hal_vec3s *normal;
    hal_vec3s *vertex;
    ushort *normal_idx;
    ushort *vertex_idx;
    short *uv;
    hal_vec3 *n;
    hal_vec3 vec;
    hal_vec3 ray;
    float dot;
    int faces_left;
    int corner;
    int i;

    for (i = 0; i < REF_CACHE_SIZE; i++) {
        RefTags[i] = 0xffff;
    }
    face = mesh->list.face->faces;
    normal = mesh->normals;
    for (faces_left = mesh->list.face->face_num; faces_left > 0; faces_left--) {
        normal_idx = (ushort *)((char *)face + ((face->mode & HAL_FACE_MODE_NORMALS) >> 4));
        vertex_idx = (ushort *)((char *)face + ((face->mode & HAL_FACE_MODE_VERTICES) >> 16));
        uv = (short *)((uint *)face + (face->mode & HAL_FACE_MODE_UV));
        if ((face->flags & HAL_FACE_TEXTURED) != 0) {
            for (corner = ((face->flags & HAL_FACE_QUAD) != 0) + 2; corner >= 0; corner--) {
                i = *normal_idx;
                normal_idx++;
                n = &RefNormals[i & (REF_CACHE_SIZE - 1)];
                if (RefTags[i & (REF_CACHE_SIZE - 1)] != i) {
                    RefTags[i & (REF_CACHE_SIZE - 1)] = (ushort)i;
                    normal = (hal_vec3s *)mesh->normals + i;
                    vec.x = normal->x;
                    vec.y = normal->y;
                    vec.z = normal->z;
                    hal_mtx_TransformVector(matrix, &vec, n);
                    hal_vec_Normalize(n);
                }

                vertex = (hal_vec3s *)mesh->vertices + *vertex_idx;
                vertex_idx++;
                vec.x = vertex->x / VERTEX_SCALE;
                vec.y = vertex->y / VERTEX_SCALE;
                vec.z = vertex->z / VERTEX_SCALE;
                hal_mtx_TransformPoint(matrix, &vec, &ray);
                ray.x -= eye->x;
                ray.y -= eye->y;
                ray.z -= eye->z;
                hal_vec_Normalize(&ray);

                dot = (n->x * ray.x + n->y * ray.y + n->z * ray.z) * 2.0f;
                ray.x -= dot * n->x;
                ray.y -= dot * n->y;
                ray.z -= dot * n->z;
                uv[0] = (short)((1.0f - ray.x) * scale * TEXCOORD_ONE);
                uv[1] = (short)((1.0f - ray.z) * scale * TEXCOORD_ONE);
                uv += 2;
            }
        }
        face = (hal_quad *)((char *)face + ((face->mode & HAL_FACE_MODE_SIZE) >> 22));
    }
}

/* Returns the name of a pilot's rank, 0 the first, in the current language. */
char *__cdecl title_GetRankName(int rank)
{
    return TextResource_GetText(rank + TEXT_RANK_NAMES);
}

#ifndef EFFECT_MESH_FORMAT
/* hal_mesh.format of an effect's mesh: entry 4 of hal_dither_modes, and 4 in the field 0xe000000 */
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)
#endif

/* the states of the legal screen */
#ifndef LEGAL_FADE_IN
#define LEGAL_FADE_IN 0
#endif
#ifndef LEGAL_HOLD
#define LEGAL_HOLD 1
#endif
#ifndef LEGAL_FADE_OUT
#define LEGAL_FADE_OUT 2
#endif
#ifndef LEGAL_NUM_LINES
#define LEGAL_NUM_LINES 10
#endif
#ifndef LEGAL_LINE_FX
#define LEGAL_LINE_FX 8 /* "FX", in the gap of line 7, "Presented in MOsys     Surround" */
#endif
#ifndef LEGAL_LINE_EXPANSION_PAK
#define LEGAL_LINE_EXPANSION_PAK 9 /* "Expansion Pak enhanced" */
#endif

/* the states of the showroom */
#ifndef SHOWROOM_FADE_IN
#define SHOWROOM_FADE_IN 0
#endif
#ifndef SHOWROOM_MENU
#define SHOWROOM_MENU 1
#endif
#ifndef SHOWROOM_CHANGE_MENU
#define SHOWROOM_CHANGE_MENU 2 /* the menu fades out, then the next one takes its place */
#endif
#ifndef SHOWROOM_FADE_OUT
#define SHOWROOM_FADE_OUT 3
#endif

/* the states of the showroom's music */
#ifndef SONG_STATE_IDLE
#define SONG_STATE_IDLE 0 /* a song that is asked for can be taken */
#endif
#ifndef SONG_STATE_LOADING
#define SONG_STATE_LOADING 1 /* never set */
#endif
#ifndef SONG_STATE_STOPPING
#define SONG_STATE_STOPPING 2 /* the old song fades out */
#endif
#ifndef NO_SONG
#define NO_SONG (-1)
#endif
#ifndef ALL_SONGS
#define ALL_SONGS (-1)
#endif
#ifndef SONG_JINGLE07
#define SONG_JINGLE07 59 /* its name in song_names */
#endif
#ifndef NUM_SONG_GROUPS
#define NUM_SONG_GROUPS 94
#endif

/* game_state.Flags: game_start_part2 plays the cutscenes of the levels one after another */
#ifndef GAME_FLAG_PLAY_MOVIES
#define GAME_FLAG_PLAY_MOVIES 0x400
#endif

#ifndef HAL_MESH_BILLBOARDS
#define HAL_MESH_BILLBOARDS 0x40000000
#endif

/* title_craft_show.State */
#ifndef CRAFT_SHOW_FADE_IN
#define CRAFT_SHOW_FADE_IN 0
#endif
#ifndef CRAFT_SHOW_HOLD
#define CRAFT_SHOW_HOLD 1
#endif
#ifndef CRAFT_SHOW_FADE_OUT
#define CRAFT_SHOW_FADE_OUT 2
#endif
#ifndef NUM_SHOW_CRAFTS
#define NUM_SHOW_CRAFTS 18
#endif
#ifndef GLOW_NONE
#define GLOW_NONE 0xff
#endif

#ifndef TEXT_CONTROL_SETS
#define TEXT_CONTROL_SETS 127 /* Text strings: the first of the control sets' names. */
#endif
#ifndef TEXT_SETTINGS
#define TEXT_SETTINGS 180
#endif

/* Runs the screen of copyright and trademark lines until it is over: it fades in for half a second,
   holds for 2 seconds, or for 3 where current_game.expansion_pak is set, fades out as fast, and stays
   for some more frames. No button ends it earlier. Returns when all sound has ended. player is not
   used. */
/* note: the program never sets logo_obj, which the branch for current_game.expansion_pak below reads: this
   build has no model to turn there. The strict build's check of a local used before it is set (C4700) is off
   for this function alone, which has no other such read */
#pragma warning(push)
#pragma warning(disable: 4700)
void __cdecl title_RunLegal(uchar player)
{
    object_inst *logo_obj;
    hal_matrix *mtx;
    float frame_dt;
    float fade;
    float hold_time;
    float hold;
    float logo_fade;
    float logo_scale;
    uchar exit_frames;
    uchar state;
    uchar i;
    bool done;

    exit_frames = 6;
    title_InitLegal();
    title_PrintLegal();
    fade = 0.0f;
    hold_time = 0.0f;
    done = false;
    ScreenTime = 0.0f;
    state = LEGAL_FADE_IN;
    logo_fade = 1.0f;
    hold = current_game.expansion_pak != 0 ? 3.0f : 2.0f;

    while (true) {
        frame_dt = main_frontend_GetFrameTime();
        gsys_ReadInput();
        buttons_Poll();
        ScreenTime += frame_dt;
        View.nodes = NULL;

        switch (state) {
        case LEGAL_FADE_IN:
            fade += frame_dt * 2.0f;
            if (fade > 1.0f) {
                fade = 1.0f;
            }
            for (i = 0; i < LEGAL_NUM_LINES; i++) {
                fonts_SetLayerAlpha(CREDITS_FONT, i, (uchar)(int)(fade * 254.0f));
            }
            if (fade == 1.0f) {
                state = LEGAL_HOLD;
            }
            break;
        case LEGAL_HOLD:
            hold_time += frame_dt;
            if (hold_time > hold) {
                hold_time = hold;
                state = LEGAL_FADE_OUT;
            }
            break;
        case LEGAL_FADE_OUT:
            fade -= frame_dt * 2.0f;
            if (fade < 0.0f) {
                fade = 0.0f;
                exit_frames--;
            }
            for (i = 0; i < LEGAL_NUM_LINES; i++) {
                fonts_SetLayerAlpha(CREDITS_FONT, i, (uchar)(int)(fade * 254.0f));
            }
            if (fade == 0.0f && exit_frames == 0) {
                done = true;
            }
            break;
        }
        title_PrintNoController(true);

        if (state >= LEGAL_HOLD) {
            if (current_game.expansion_pak == 0) {
                layer_util_SetLayerVisible(LayerPool, fonts_GetLayer(CREDITS_FONT, LEGAL_LINE_EXPANSION_PAK), 0);
            } else {
                logo_scale = (float)(sin(ScreenTime * 10.0f) * logo_fade * 0.3f + 1.0);
                if (ScreenTime > 1.0f) {
                    logo_fade -= frame_dt * 2.0f;
                    if (logo_fade < 0.0f) {
                        logo_fade = 0.0f;
                    }
                }
                if (ScreenTime >= 0.5f && ScreenTime <= 1.0f) {
                    logo_scale = (math_utility_EaseInOut((ScreenTime - 0.5f) * 2.0f) * 0.95f + 0.05f) * logo_scale;
                }
                if (state == LEGAL_FADE_OUT) {
                    logo_scale *= fade;
                }
                logo_scale *= 0.018f;
                if (logo_scale > 0.005f) {
                    mtx = &logo_obj->parts[0].matrix;
                    hal_mtx_SetScale(mtx, logo_scale, logo_scale, logo_scale);
                    hal_mtx_RotateX(mtx, -5.0f);
                    hal_mtx_RotateY(mtx, (float)(sin(ScreenTime * 1.2f) * 45.0 + 180.0));
                    hal_mtx_Translate(mtx, 0.0f, 0.5f, 2.41421f);
                    logo_obj->parts[0].next = View.nodes;
                    if (View.nodes != NULL) {
                        logo_obj->parts[0].next->prev = &logo_obj->parts[0];
                    }
                    logo_obj->parts[0].prev = NULL;
                    View.nodes = &logo_obj->parts[0];
                }
            }
        }
        if (done == true) {
            break;
        }

        FUN_00573d40();
        hal_BeginFrame();
        View.front_layers = layer_util_LinkVisibleLayers(LayerPool);
        View.back_layers = NULL;
        hal_DrawView(&View);
        hal_EndFrame();
        hal_RenderFrame();
    }

    hal_WaitIdle();
    sndSilence();
    while (!sndIsIdle()) {
    }
}
#pragma warning(pop)

/* Sets up the legal screen's view on black, its layer pool and its font, and starts the
   screen's time and the frame counter at 0. */
void __cdecl title_InitLegal(void)
{
    View.lights = NULL;
    View.front_layers = NULL;
    View.back_layers = NULL;
    View.width = game_boot_config.display.width; /* always 640 by 480 in the original */
    View.height = game_boot_config.display.height;
    View.center_x = game_boot_config.display.width / 2;
    View.center_y = game_boot_config.display.height / 2;
    View.fov = 45.0f;
    View.near_clip = 0.1171875f;
    View.far_clip = 93.75f;
    hal_EnableClear(true);
    hal_EnableColorClear(true);
    hal_EnableDepthClear(true);
    hal_SetClearColor(0, 0, 0);
    hal_SetDitherMode(0);
    FUN_00573d40();
    hal_mtx_SetIdentity(&View.matrix);
    ScreenTime = 0.0f;
    game_frame_count = 0;
    LayerPool = layer_util_CreatePool(16);
    fonts_LoadFont(LayerPool, CREDITS_FONT, 11, 128);
    fonts_AddLayersToPool(CREDITS_FONT, 20);
}

/* Prints the ten copyright and trademark lines, each in the layer of its number, with its own height
   and scale; all of them stand 80 pixels higher where current_game.expansion_pak is set. The second
   set of texts is for PAL, which load_save_IsPAL never reports on the PC. */
void __cdecl title_PrintLegal(void)
{
    float scales[LEGAL_NUM_LINES];
    short ys[LEGAL_NUM_LINES];
    short y_offset;
    short x;
    uchar variant;
    uchar line;

    scales[0] = 0.84f;
    scales[1] = 0.5f;
    scales[2] = 0.5f;
    scales[3] = 0.5f;
    scales[4] = 0.5f;
    scales[5] = 0.5f;
    scales[6] = 0.5f;
    scales[7] = 0.475f;
    scales[8] = 0.375f;
    scales[9] = 0.5f;
    ys[0] = -32;
    ys[1] = 25;
    ys[2] = 42;
    ys[3] = 59;
    ys[4] = 89;
    ys[5] = 106;
    ys[6] = 123;
    ys[7] = 155;
    ys[8] = 151;
    ys[9] = 292;
    y_offset = (current_game.expansion_pak != 0 ? 80 : 0) + 20;
    variant = load_save_IsPAL() ? 1 : 0;
    fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
    for (line = 0; line < LEGAL_NUM_LINES; line++) {
        x = line == LEGAL_LINE_FX ? 37 : 0;
        fonts_Print(CREDITS_FONT, LegalText[variant][line], line, x + SCREEN_LEFT, ys[line] - 20 - y_offset);
        fonts_SetLayerColor(CREDITS_FONT, line, OffWhiteColor);
        fonts_SetLayerScale(CREDITS_FONT, line, scales[line]);
    }
}

/* Runs the showroom until the player leaves it: a show of turning crafts behind a menu that leads to
   the concert hall, where the player picks one of Songs to hear, and to the movies, each only with
   its cheat. Choosing the movies sets GAME_FLAG_PLAY_MOVIES and leaves. With CHEAT_SHOWROOM there
   is only a picture, which any of the accept and cancel buttons ends. The first time no song has been
   playing for a second in all, because the showroom's own or one the player picked is over, Songs[0]
   starts by itself, or Songs[18] with that cheat; this happens once. player is the controller that is
   read; the craft show always reads controller 0. */
void __cdecl title_RunShowroom(uchar player)
{
    title_menu *menu;
    title_craft_show *mb;
    layer *bg_layer;
    hal_node *scene;
    gsys_msg *msg;
    float dt;
    float fade;
    float menu_fade;
    float prev_menu_fade;
    float bg_fade;
    float song_wait;
    uint state;
    uint next_menu;
    uint i;
    int song_state;
    int play_song;
    int song;
    int group;
    int unused;
    short red;
    short green;
    short blue;
    uchar title_color[3];
    uchar prev_sel;
    bool auto_played;
    bool bg_lit;
    bool done;

    group = 0;
    song = 0;
    prev_menu_fade = 0.0f;
    SongSel = SongPlaying = 0;
    title_InitShowroom();
    title_InitShowroomSound();

    Background = backdrop_LoadJpeg((current_game.Cheats[0] & CHEAT_SHOWROOM) != 0 ? "team" : "music",
                                   HAL_FORMAT_RGB16, 64, 30, 0, game_thread_id);
    layer_util_AddLayer(BackPool, backdrop_GetLayer(Background), 10);
    layer_util_SetLayerVisible(BackPool, backdrop_GetLayer(Background), 1);
    backdrop_SetPos(Background, SCREEN_LEFT, -150);

    FadeLayer = backdrop_GetLayer(backdrop_Load("medal_sh", 64, 64, true));
    FadeLayer->flags |= 0x2400000 | LAYER_COLORED | LAYER_TRANSLUCENT;
    FadeLayer->r = 0;
    FadeLayer->g = 0;
    FadeLayer->b = 0;
    FadeLayer->a = 255;
    layer_util_AddLayer(LayerPool, FadeLayer, 15);

    menu = title_SetupMenuData(MENU_SHOWROOM, player, 0);
    mb = title_CreateCraftShow();
    SongSeq = sndSeqPlay(SOUND_GROUP_JINGLES, SONG_JINGLE07, audio_GetSongData(SONG_JINGLE07), NULL);
    title_EnterShowroom(5);
    play_song = NO_SONG;
    song_state = SONG_STATE_IDLE;
    menu_fade = 0.0f;
    ScreenTime = 0.0f;
    fade = 1.0f;
    song_wait = 1.0f;
    unused = 0; /* note: nothing reads it */
    (void)unused;
    auto_played = false;
    done = false;
    next_menu = 0;
    bg_lit = false;
    bg_fade = 0.0f;
    state = SHOWROOM_FADE_IN;

    while (true) {
        dt = main_frontend_GetFrameTime();
        gsys_ReadInput();
        buttons_Poll();
        ScreenTime += dt;

        if (!bg_lit) {
            bg_fade += dt * 3.0f;
            if (bg_fade > 1.0f) {
                bg_fade = 1.0f;
            }
            bg_layer = backdrop_GetLayer(Background);
            bg_layer->flags |= LAYER_COLORED;
            bg_layer->r = (uchar)(int)(bg_fade * 255.0f);
            bg_layer->g = (uchar)(int)(bg_fade * 255.0f);
            bg_layer->b = (uchar)(int)(bg_fade * 255.0f);
            bg_layer->a = 255;
            if (bg_fade == 1.0f) {
                bg_lit = true;
            }
        }
        View.nodes = NULL;

        switch (state) {
        case SHOWROOM_FADE_IN:
            fade -= dt / 2.0f;
            if (fade < 0.0f) {
                fade = 0.0f;
                state = SHOWROOM_MENU;
            }
            break;

        case SHOWROOM_MENU:
            if ((current_game.Cheats[0] & CHEAT_SHOWROOM) != 0) {
                if ((buttons_GetPressed(player) & (BUTTONS_ACCEPT | BUTTON_CANCEL)) != 0) {
                    sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                    state = SHOWROOM_FADE_OUT;
                }
                break;
            }
            prev_menu_fade = menu_fade;
            menu_fade += dt;
            if (menu_fade > 1.0f) {
                prev_sel = menu->Selected;
                menu_fade = 1.0f;
                if ((buttons_GetPressed(player) & (BUTTONS_RIGHT | BUTTONS_DOWN)) != 0) {
                    do {
                        menu->Selected++;
                        if (menu->Selected == menu->NumEntries) {
                            menu->Selected = 0;
                        }
                    } while ((menu->Enabled & (1 << menu->Selected)) == 0
                             || menu->Action[menu->Selected] == MENU_ACTION_NONE
                             || menu->Action[menu->Selected] == MENU_ACTION_ERASE_PROMPT);
                }
                if ((buttons_GetPressed(player) & (BUTTONS_LEFT | BUTTONS_UP)) != 0) {
                    do {
                        menu->Selected--;
                        if (menu->Selected == 255) {
                            menu->Selected = menu->NumEntries - 1;
                        }
                    } while ((menu->Enabled & (1 << menu->Selected)) == 0
                             || menu->Action[menu->Selected] == MENU_ACTION_NONE
                             || menu->Action[menu->Selected] == MENU_ACTION_ERASE_PROMPT);
                }
                if (menu->Selected != prev_sel) {
                    sndFXStart(FX_HANGAR_MOVE, 63, SND_PAN_CENTER);
                    menu->HiliteOffset = 0.0f;
                    menu->Pulse = 0.5f;
                }
                if ((buttons_GetPressed(player) & BUTTON_CANCEL) != 0) {
                    if (menu->Id == MENU_SHOWROOM) {
                        goto leave;
                    }
                    sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                    next_menu = menu->Back;
                    state = SHOWROOM_CHANGE_MENU;
                }
                if ((buttons_GetPressed(player) & BUTTONS_ACCEPT) != 0) {
                    switch (menu->Action[menu->Selected]) {
                    case MENU_ACTION_OPEN_MENU:
                        next_menu = menu->EntryArg[menu->Selected];
                        if ((next_menu == MENU_CONCERT_HALL
                                && (current_game.Cheats[0] & CHEAT_CONCERT_HALL) == 0)
                            || (next_menu == MENU_AT_THE_MOVIES
                                && (current_game.Cheats[0] & CHEAT_AT_THE_MOVIES) == 0)) {
                            sndFXStart(FX_HANGAR_REFUSE, 100, SND_PAN_CENTER);
                        } else if (next_menu == MENU_AT_THE_MOVIES) {
                            sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                            current_game.Flags |= GAME_FLAG_PLAY_MOVIES;
                            state = SHOWROOM_FADE_OUT;
                        } else {
                            sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                            state = SHOWROOM_CHANGE_MENU;
                        }
                        break;
                    case MENU_ACTION_FADE_OUT: /* no entry of the showroom's menus has it */
                        sndFXStart(FX_YACHT_DISABLED, 110, SND_PAN_CENTER);
                        sndSeqVolume(0, 1750, SongSeq, SND_SEQVOL_STOP);
                        FUN_00573d40();
                        state = SHOWROOM_FADE_OUT;
                        break;
                    case MENU_ACTION_BACK:
                    leave:
                        sndFXStart(FX_HANGAR_ACCEPT, 110, SND_PAN_CENTER);
                        sndSeqVolume(0, 1000, SongSeq, SND_SEQVOL_STOP);
                        state = SHOWROOM_FADE_OUT;
                        break;
                    case MENU_ACTION_NEXT_SONG:
                        sndFXStart(FX_MENU_BACK, 55, SND_PAN_CENTER);
                        SongSel++;
                        if (*Songs[SongSel].Name == '\0') {
                            SongSel = 0;
                        }
                        goto print_song;
                    case MENU_ACTION_PREV_SONG:
                        sndFXStart(FX_MENU_BACK, 55, SND_PAN_CENTER);
                        if (SongSel == 0) {
                            /* on to the last song: an empty name ends the table */
                            while (true) {
                                SongSel++;
                                if (*Songs[SongSel].Name == '\0') {
                                    SongSel--;
                                    break;
                                }
                            }
                        } else {
                            SongSel--;
                        }
                    print_song:
                        strcpy(menu->Entry[1], Songs[SongSel].Name);
                        title_PrintMenuEntries(menu, 1 << 1, false);
                        break;
                    case MENU_ACTION_PLAY_SONG:
                        sndFXStart(FX_MENU_BACK, 55, SND_PAN_CENTER);
                        if (song_state == SONG_STATE_IDLE) {
                            play_song = SongSel;
                            SongPlaying = (uchar)play_song;
                        }
                        break;
                    default:
                        _assert("FALSE", TITLE_C_FILE, 7226);
                        break;
                    }
                }
            }
            break;

        case SHOWROOM_CHANGE_MENU:
            menu_fade -= dt;
            if (menu_fade < 0.0f) {
                menu_fade = 0.0f;
                title_SetupMenuData((uchar)next_menu, player, 0);
                state = SHOWROOM_MENU;
            }
            break;

        case SHOWROOM_FADE_OUT:
            fade += dt / 2.0f;
            if (fade > 1.0f) {
                fade = 1.0f;
                done = true;
            }
            break;
        }

        switch (song_state) {
        case SONG_STATE_IDLE:
            if (play_song != NO_SONG) {
                sndSeqVolume(0, 2000, SongSeq, SND_SEQVOL_STOP);
                song_state = SONG_STATE_STOPPING;
            }
            break;
        case SONG_STATE_STOPPING:
            if (!sndSeqGetValid(SongSeq)) {
                sndSeqStop(SongSeq);
                group = -1;
                song = Songs[play_song].Song;
                for (i = 0; i < NUM_SONG_GROUPS; i++) {
                    if (SongGroups[i].Song == song) {
                        group = SongGroups[i].Group;
                        break;
                    }
                }
                if (group == -1) {
                    _assert("group != -1L", TITLE_C_FILE, 7288);
                }
                audio_UnloadSong(ALL_SONGS);
                sndPopGroup();
                audio_PushGroup(group);
                audio_LoadSong(game_thread_id, song);
                SongSeq = sndSeqPlay((ushort)group, (ushort)song, audio_GetSongData(song), NULL);
                sndSeqVolume(120, 10, SongSeq, SND_SEQVOL_CONTINUE);
                play_song = NO_SONG;
                song_state = SONG_STATE_IDLE;
            }
            break;
        case SONG_STATE_LOADING:
            msg = gsys_GetMsg(game_thread_id);
            if (msg != NULL) {
                SongSeq = sndSeqPlay((ushort)group, (ushort)song, audio_GetSongData(song), NULL);
                sndSeqVolume(120, 10, SongSeq, SND_SEQVOL_CONTINUE);
                play_song = NO_SONG;
                song_state = SONG_STATE_IDLE;
            }
            break;
        }

        title_UpdateMenu(menu, dt, (current_game.Cheats[0] & CHEAT_SHOWROOM) != 0 ? 0.0f : menu_fade,
                         menu_fade != prev_menu_fade, true);
        if (menu->Id == MENU_CONCERT_HALL && menu->Selected != 1 && SongPlaying == SongSel) {
            /* the name of the song that was chosen last, Songs[0] before any choice, pulses while it is
               shown and not selected */
            red = (short)(OffWhiteColor[0] - 10.0f + sin(menu->Pulse * PI + PI) * 10.0 - 10.0);
            green = (short)(OffWhiteColor[1] - 10.0f + sin(menu->Pulse * PI + PI) * 10.0 - 10.0);
            blue = (short)(OffWhiteColor[2] - 10.0f + sin(menu->Pulse * PI + PI) * 25.0 - 25.0);
            red = red < 0 ? 0 : red > 255 ? 255 : red;
            green = green < 0 ? 0 : green > 255 ? 255 : green;
            blue = blue < 0 ? 0 : blue > 255 ? 255 : blue;
            title_color[0] = (uchar)red;
            title_color[1] = (uchar)green;
            title_color[2] = (uchar)blue;
            fonts_SetLayerColor(MENU_FONT, 1, title_color);
        }

        if (fade > 0.05f) {
            FadeLayer->scale_x = math_utility_EaseInOut(fade) * 5.0f;
            FadeLayer->scale_y = math_utility_EaseInOut(fade) * 5.0f;
            FadeLayer->x = -128.0f * FadeLayer->scale_x;
            FadeLayer->y = -128.0f * FadeLayer->scale_y;
        }
        layer_util_SetLayerVisible(LayerPool, FadeLayer, fade > 0.05f);

        if (!auto_played && !sndSeqGetValid(SongSeq)) {
            song_wait -= dt;
            if (song_wait < 0.0f) {
                play_song = 0;
                if ((current_game.Cheats[0] & CHEAT_SHOWROOM) != 0) {
                    play_song = 18;
                }
                auto_played = true;
            }
        }

        if ((current_game.Cheats[0] & CHEAT_SHOWROOM) == 0) {
            title_UpdateCraftShow(&View, mb, 1.0f - fade, dt);
            ShowNode.next = View.nodes;
            if (ShowNode.next != NULL) {
                ShowNode.next->prev = &ShowNode;
            }
            ShowNode.prev = NULL;
            View.nodes = &ShowNode;
        }
        if (done == true) {
            break;
        }

        /* the backdrop first, then the crafts and the texts over it */
        FUN_00573d40();
        hal_BeginFrame();
        scene = View.nodes;
        View.nodes = NULL;
        View.back_layers = layer_util_LinkVisibleLayers(BackPool);
        View.front_layers = NULL;
        hal_DrawView(&View);
        hal_FlushLists();
        View.front_layers = layer_util_LinkVisibleLayers(LayerPool);
        View.back_layers = NULL;
        View.nodes = scene;
        hal_DrawView(&View);
        hal_EndFrame();
        hal_RenderFrame();
    }

    sndSilence();
    while (!sndIsIdle()) {
    }
    hal_WaitIdle();
    title_ExitScreen(true);
    title_LeaveShowroom();
}

/* Installs the showroom's sound group, loads its song, fades the effects to full volume and the music
   to 120 in 50 ms, and switches the reverb on. */
void __cdecl title_InitShowroomSound(void)
{
    audio_PushGroup(SOUND_GROUP_JINGLES);
    audio_LoadSong(game_thread_id, SONG_JINGLE07);
    sndVolume(MAX_VOLUME, 50, SND_FX_VOLGROUPS);
    sndVolume(120, 50, SND_MUSIC_VOLGROUPS);
    ShowroomReverb.buf_size = 160;
    ShowroomReverb.ref_num = 1;
    ShowroomReverb.ref_off[0] = 155;
    ShowroomReverb.ref_vol[0] = 120;
    ShowroomReverb.fb_vol = 65;
    ShowroomReverb.filter = 1;
    ShowroomReverb.filter_coef[0] = 0x51e;
    ShowroomReverb.filter_coef[1] = 0xf5c;
    ShowroomReverb.filter_coef[2] = 0x1999;
    ShowroomReverb.filter_coef[3] = 0x800;
    sndActivateReverb(&ShowroomReverb);
}

/* Sets up the showroom's 640x300 view, which clears only the depth buffer, its two layer pools and the
   menus' font, and brings up what the craft show needs: objects, texture animations, the crafts'
   reflection map, messages, groups and particles; and the speech package. */
void __cdecl title_InitShowroom(void)
{
    View.lights = NULL;
    View.front_layers = NULL;
    View.back_layers = NULL;
    View.width = SCREEN_WIDTH;
    View.height = 300;
    View.center_x = SCREEN_WIDTH / 2;
    View.center_y = 150;
    View.fov = 45.0f;
    View.near_clip = 0.1171875f;
    View.far_clip = 93.75f;
    hal_EnableClear(true);
    hal_EnableColorClear(false);
    hal_EnableDepthClear(true);
    hal_SetDitherMode(1);
    FUN_00573d40();
    hal_mtx_SetIdentity(&View.matrix);
    LayerPool = layer_util_CreatePool(16);
    BackPool = layer_util_CreatePool(16);
    game_frame_count = 0;
    fonts_LoadFont(LayerPool, MENU_FONT, 13, 128);
    fonts_SetFormat(FONTS_FORMAT_CENTER, SCREEN_WIDTH, 0);
    fonts_AddLayersToPool(MENU_FONT, 20);
    layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(MENU_FONT, MENU_LAYER_ENTRY_SHADOW), 25);
    layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(MENU_FONT, MENU_LAYER_TITLE_SHADOW), 25);
    layer_util_SetLayerPriority(LayerPool, fonts_GetLayer(MENU_FONT, MENU_LAYER_NEW_TITLE_SHADOW), 25);
    object_Init();
    SpeechLoadPackage(0, current_game.Volumes[VOICE_VOLUME]);
    backdrop_Init(5);
    tex_anim_Init(32);
    craft_fx_LoadReflectionMap("level/lv_5/ref_TM");
    message_InitNodes();
    message_InitObjects();
    group_AllocIds();
    particle_Init();
}

/* Loads the models of all crafts of the show and the special effects, and allocates the show's state,
   which the showroom does not free: it goes with all temporary memory at the next
   boot_ResetHALAndSound. The show starts with no craft, at the end of a fade out, so that the first
   title_UpdateCraftShow brings the first one: one or two places after the random one set here. */
title_craft_show * __cdecl title_CreateCraftShow(void)
{
    title_craft_show *mb;
    uchar i;

    mb = gsys_malloc(sizeof(title_craft_show), 0);
    if (mb == NULL) {
        _assert("mb", TITLE_C_FILE, 7503);
    }
    memset(mb, 0, sizeof(title_craft_show));
    for (i = 0; i < NUM_SHOW_CRAFTS; i++) {
        object_LoadHMTAndHOB(ShowCrafts[i].Path, NULL, 0, 0);
    }
    sfx_obj_Init();
    mb->State = CRAFT_SHOW_FADE_OUT;
    mb->Craft = (uchar)(rand() % NUM_SHOW_CRAFTS);
    mb->Time = 0.0f;
    mb->Fade = 0.0f;
    mb->Instance = NULL;
    return mb;
}

/* Advances the show of turning crafts by dt seconds and puts the craft at the head of view's nodes. A
   craft grows for a second, stays for 15, or until button 0x2000 of controller 0, and shrinks for a
   second; then the next but one or the next craft of ShowCrafts takes its place. fade, 0 to 1, scales
   the craft along with the screen; one that is as good as invisible is not put into the view. Also
   sets up ShowNode anew, the node whose mesh takes the sprites of the craft's glows: the caller adds it
   to the view. */
void __cdecl title_UpdateCraftShow(hal_view *view, title_craft_show *mb, float fade, float dt)
{
    hob_tnode *wing_a_tmpl;
    hob_tnode *wing_b_tmpl;
    hal_node *wing_a;
    hal_node *wing_b;
    hal_matrix cam_mtx;
    hal_matrix *craft_mtx;
    hal_vec3 eye;
    float scale;
    uchar craft;
    uchar i;

    for (i = 0; i < 4; i++) {
        ShowLists[i] = NULL;
        ShowDrawMsg.lists[i] = &ShowLists[i];
    }
    ShowDrawMsg.view = view;
    ShowDrawMsg.sprites = &ShowMesh;
    hal_mtx_SetIdentity(&cam_mtx);
    obj_common_SetFromMatrix(&ShowDrawMsg.camera, &cam_mtx);

    ShowNode.next = ShowNode.prev = ShowNode.parent = ShowNode.child = NULL;
    ShowNode.field_0x14 = 0;
    ShowNode.meshes = &ShowMesh;
    hal_mtx_SetTranslate(&ShowNode.matrix, ShowDrawMsg.camera.pos.x, ShowDrawMsg.camera.pos.y,
                         ShowDrawMsg.camera.pos.z);
    ShowMesh.next = ShowMesh.prev = ShowMesh.instance_of = NULL;
    ShowMesh.format = HAL_MESH_BILLBOARDS | EFFECT_MESH_FORMAT;
    ShowMesh.lights = NULL;
    ShowMesh.vertex_num = ShowMesh.num_normals = 0;
    ShowMesh.list.sprite = NULL;
    hal_InitMesh(&ShowMesh);

    switch (mb->State) {
    case CRAFT_SHOW_FADE_IN:
        mb->Fade += dt;
        if (mb->Fade > 1.0f) {
            mb->Fade = 1.0f;
            mb->State = CRAFT_SHOW_HOLD;
        }
        break;

    case CRAFT_SHOW_HOLD:
        if (mb->CraftFX != NULL) {
            eye.x = (float)(cos(ScreenTime * 1.1f * PI / 180.0f) * 0.4f);
            eye.y = (float)(sin(ScreenTime * 1.3f * PI / 180.0f) * 0.4f);
            eye.z = (float)(sin(ScreenTime * PI / 180.0f) * 0.1f + 8.0);
            craft_fx_Update(mb->CraftFX, &eye, 3.0f);
        }
        if (mb->Sfx.kind != GLOW_NONE) {
            sfx_holger_UpdateGlows(&mb->Sfx, mb->Instance, dt);
            sfx_holger_DrawGlows(&mb->Sfx, mb->Instance, &ShowDrawMsg);
        }
        mb->Time += dt;
        if (mb->Time > 15.0f || (buttons_GetPressed(0) & 0x2000) != 0) {
            mb->State = CRAFT_SHOW_FADE_OUT;
        }
        break;

    case CRAFT_SHOW_FADE_OUT:
        mb->Fade -= dt;
        if (mb->Fade < 0.0f) {
            if (mb->Instance != NULL) {
                object_FreeInstance(mb->Instance);
            }
            if (mb->CraftFX != NULL) {
                gsys_free(mb->CraftFX);
                mb->CraftFX = NULL;
            }
            mb->Craft += (rand() & 1) + 1;
            mb->Craft %= NUM_SHOW_CRAFTS;
            mb->Instance = object_CreateInstance(ShowCrafts[mb->Craft].Name);
            if (mb->Instance == NULL) {
                _assert("mb->Instance", TITLE_C_FILE, 7600);
            }
            mb->CraftFX = craft_fx_Create(mb->Instance);
            /* note: craft_fx_Create's NULL for no memory is not tested */
            if (mb->CraftFX->craft_type < 0) {
                gsys_free(mb->CraftFX);
                mb->CraftFX = NULL;
            }
            sfx_holger_InitGlows(&mb->Sfx, mb->Instance);
            if (strcmp("imp_shuttle", ShowCrafts[mb->Craft].Name) == 0) {
                wing_a = object_FindTNode(mb->Instance, "wngrot_a", &wing_a_tmpl);
                wing_b = object_FindTNode(mb->Instance, "wngrot_b", &wing_b_tmpl);
                select_craft_SetWingAngle(wing_a, wing_b, wing_a_tmpl, wing_b_tmpl, 115.0f);
            }
            mb->Fade = 0.0f;
            mb->Time = 0.0f;
            mb->State = CRAFT_SHOW_FADE_IN;
        }
        break;
    }

    mb->Spin += dt * 30.0f;
    if (mb->Fade * fade > 0.05f) {
        craft = mb->Craft;
        scale = math_utility_EaseInOut(mb->Fade) * ShowCrafts[craft].Scale * 0.2f * fade;
        craft_mtx = &mb->Instance->parts[0].matrix;
        hal_mtx_SetScale(craft_mtx, scale, scale, scale);
        hal_mtx_RotateY(craft_mtx, mb->Spin);
        hal_mtx_RotateX(craft_mtx, (float)(sin(ScreenTime) * 10.0 + 5.0));
        hal_mtx_RotateZ(craft_mtx, (float)(sin(ScreenTime / 2.0f) * 2.5));
        hal_mtx_Translate(craft_mtx, 0.0f, 0.1f + ShowCrafts[mb->Craft].Y, 7.0f);
        mb->Instance->parts[0].next = view->nodes;
        if (mb->Instance->parts[0].next != NULL) {
            mb->Instance->parts[0].next->prev = &mb->Instance->parts[0];
        }
        mb->Instance->parts[0].prev = NULL;
        view->nodes = &mb->Instance->parts[0];
    }
}

/* Does nothing in this build. title_RunShowroom calls it with 5 once its song has been started. */
void __cdecl title_EnterShowroom(int param)
{
}

/* Does nothing in this build. title_RunShowroom calls it last. */
void __cdecl title_LeaveShowroom(void)
{
}

/* Writes the heading of the controls menu into heading: the current control set's name and the word
   for settings, the other way round in French. */
void __cdecl title_BuildControlsHeading(char *heading)
{
    char *set_name;
    char *settings;

    if (current_game.Language == LANGUAGE_FRENCH) {
        set_name = TextResource_GetText(current_game.ControlSet + TEXT_CONTROL_SETS);
        settings = TextResource_GetText(TEXT_SETTINGS);
        sprintf(heading, "%s %s", settings, set_name);
    } else {
        settings = TextResource_GetText(TEXT_SETTINGS);
        set_name = TextResource_GetText(current_game.ControlSet + TEXT_CONTROL_SETS);
        sprintf(heading, "%s %s", set_name, settings);
    }
}
