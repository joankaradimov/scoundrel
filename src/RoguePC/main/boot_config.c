#include "rs3d_decls.h"

/* boot_config: the game's part in the start of the program: it reads the command line's options, takes the
   display device by the name the registry has for it where they name none, turns the sound off when the
   registry says that there is no sound card, and puts what it has found into game_boot_config, from which
   the system layer starts the display and the sound. WinMain has the command line read first, and then calls
   FindD3DDevice with the list of devices it has found. */

/* boot_device_list.driver */
#ifndef DEVICE_DRIVER_GLIDE
#define DEVICE_DRIVER_GLIDE 1
#endif
#ifndef DEVICE_DRIVER_D3D
#define DEVICE_DRIVER_D3D 2
#endif
/* selected_device: the first Glide device; below it, no device was asked for */
#ifndef SELECT_GLIDE
#define SELECT_GLIDE (-1)
#endif
/* game_boot_config.hal.device: the list of devices is empty */
#ifndef NO_DEVICE
#define NO_DEVICE 0xff
#endif
/* boot_sound_config.flags */
#ifndef SOUND_CONFIG_2_CHANNELS
#define SOUND_CONFIG_2_CHANNELS 0x1
#endif
#ifndef SOUND_CONFIG_NO_INTERPOLATION
#define SOUND_CONFIG_NO_INTERPOLATION 0x2
#endif
/* the size of the buffers for the registry's values */
#ifndef REGISTRY_VALUE_SIZE
#define REGISTRY_VALUE_SIZE 64
#endif
#ifndef MAX_TOKEN_SIZE
#define MAX_TOKEN_SIZE 512
#endif

/* Chooses the display device of the game from devices and stores its number in
   game_boot_config.hal.device; the first call also keeps the list in d3d_devices. By selected_device:
   - below SELECT_GLIDE (no -d on the command line): the first device with the name the registry has as
     VDEVICE, else the last one, or NO_DEVICE when there is none. note: only the first call reads the registry;
     a later one looks for an empty name;
   - SELECT_GLIDE: the first Glide device, the one choice that is not logged, else the last device;
   - a device's number: that device, or the last one when there are fewer.
   With an empty list the last two leave the number as it is. */
void __stdcall FindD3DDevice(boot_device_list *devices)
{
    char vdevice[REGISTRY_VALUE_SIZE] = "";
    char driver_name[REGISTRY_VALUE_SIZE] = "";
    int driver = DEVICE_DRIVER_D3D;
    uchar dev;

    if (vdevice_registry_pending) {
        vdevice_registry_pending = false;
        d3d_devices = devices;
        ReadRegistryValue(vdevice, "VDEVICE", REGISTRY_VALUE_SIZE);
        /* note: nothing uses the driver's name */
        ReadRegistryValue(driver_name, "Driver", REGISTRY_VALUE_SIZE);
    }

    if (selected_device < SELECT_GLIDE) {
        for (dev = 0; dev < devices->count; dev++) {
            if (strcmp(vdevice, devices->name[dev]) == 0) {
                game_boot_config.hal.device = dev;
                log_printf("Found requested device and driver! # %i  (%s)\n", game_boot_config.hal.device,
                           devices->name[game_boot_config.hal.device]);
                return;
            }
        }
        if (devices->count != 0) {
            game_boot_config.hal.device = (uchar)(devices->count - 1);
        } else {
            game_boot_config.hal.device = NO_DEVICE;
        }
        /* note: with NO_DEVICE the name lies far behind the list */
        log_printf("Didn't find exact device and driver requested.  Using the following instead: # %i  (%s)\n",
                   game_boot_config.hal.device, devices->name[game_boot_config.hal.device]);
    } else {
        if (selected_device < 0) {
            driver = DEVICE_DRIVER_GLIDE;
        } else {
            driver = DEVICE_DRIVER_D3D;
        }
        for (dev = 0; dev < devices->count; dev++) {
            if (driver == DEVICE_DRIVER_GLIDE && devices->driver[dev] == driver) {
                game_boot_config.hal.device = dev;
                return;
            }
            game_boot_config.hal.device = dev;
            if (selected_device == dev) {
                break;
            }
        }
        log_printf("Found (and using) D3D device # %i  (%s)\n", game_boot_config.hal.device,
                   devices->name[game_boot_config.hal.device]);
    }
}

/* Reads the command line's options into the game's globals and game_boot_config, logs what they do, and
   returns game_boot_config:
   -d N  display device N; a negative number, or none while no device is selected, asks for Glide
   -f N  sound frequency: 4 is 44.1, 2 is 22.05 and 1 is 11.025 kHz
   -s N  sound level: 4 and above the best, 0 no sound; levels 1 to 3 only add flags
   -c    clears crap_enabled
   -l N  the terrain's level of detail, as SetDetailLevel takes it
   -i    clears idf_enabled, which pc_cifr_ClampAxes reads
   -o N  opkg_type, held to 0 or 1
   -a    sets all_fx_enabled, against the performance check
   A word that is no option is passed over without a message. Last, the sound is turned off when the
   registry's SoundCard value is FALSE. */
boot_config *__stdcall ParseCommandLine(LPSTR cmd_line)
{
    char *line;
    char token[MAX_TOKEN_SIZE];
    char sound_card[REGISTRY_VALUE_SIZE];

    opkg_type_set = false;
    all_fx_enabled = false;
    line = cmd_line;
    do {
        line = GetNextToken(line, token);
        if (token[0] == '-') {
            switch (token[1]) {
            case 'd':
                line = GetNextToken(line, token);
                if (token[0] != '\0') {
                    selected_device = atol(token);
                }
                if (selected_device < 0) {
                    selected_device = SELECT_GLIDE;
                    /* note: the text has no place for the number */
                    log_printf("GLIDE has been selected.  Go with Glide.\n", selected_device);
                } else {
                    log_printf("D3D device # %i has been selected.  Your fate is in the air...\n", selected_device);
                }
                break;
            case 'f':
                line = GetNextToken(line, token);
                if (token[0] != '\0') {
                    sound_frequency_level = atol(token);
                    if (sound_frequency_level == 4) {
                        game_boot_config.sound.frequency = 44100;
                        log_printf("Sound Playback Frequency:  44.1 Khz (best quality, most computations)\n");
                    } else if (sound_frequency_level == 2) {
                        game_boot_config.sound.frequency = 22050;
                        log_printf("Sound Playback Frequency:  22.05 Khz (default; midrange quality/computation)\n");
                    } else if (sound_frequency_level == 1) {
                        game_boot_config.sound.frequency = 11025;
                        log_printf("Sound Playback Frequency:  11.025 Khz (worst quality, least computation)\n");
                    } else {
                        log_printf("FREQUENCY...  '-f' usage:   -f  [1/2/4]\n");
                    }
                } else {
                    log_printf("FREQUENCY...  '-f' usage:   -f  [1/2/4]\n");
                }
                break;
            case 's':
                line = GetNextToken(line, token);
                if (token[0] != '\0') {
                    sound_level = atol(token);
                    if (sound_level > 3) {
                        game_boot_config.sound.flags = 0;
                        log_printf("Default sound (best):  4Ch, interpolated.\n");
                    } else if (sound_level == 3) {
                        game_boot_config.sound.flags |= SOUND_CONFIG_2_CHANNELS;
                        log_printf("Sound Level 3 (good):  2Ch, interpolated.\n");
                    } else if (sound_level == 2) {
                        game_boot_config.sound.flags |= SOUND_CONFIG_NO_INTERPOLATION;
                        log_printf("Sound Level 2 (fair):  4Ch, non-interpolated.\n");
                    } else if (sound_level == 1) {
                        game_boot_config.sound.flags |= SOUND_CONFIG_2_CHANNELS | SOUND_CONFIG_NO_INTERPOLATION;
                        log_printf("Sound Level 1 (poor):  2Ch, non-interpolated.\n");
                    } else if (sound_level == 0) {
                        game_boot_config.sound.voices = 0;
                        game_boot_config.sound.music = 0;
                        game_boot_config.sound.sfx = 0;
                        log_printf("Silence!  Sound turned off.\n");
                    }
                } else {
                    log_printf("SOUND...  '-s' usage:   -s  [0-4]\n");
                }
                break;
            case 'c':
                crap_enabled = false;
                log_printf("No Crap selected.\n");
                break;
            case 'l':
                line = GetNextToken(line, token);
                if (token[0] != '\0') {
                    lod_switch_level = atol(token);
                    if (SetDetailLevel(lod_switch_level)) {
                        log_printf("LOD switch level:  %i\n", lod_switch_level);
                    } else {
                        log_printf("LOD switch level out of range.\n");
                    }
                }
                break;
            case 'i':
                idf_enabled = false;
                log_printf("IDF turned OFF.\n");
                break;
            case 'o':
                line = GetNextToken(line, token);
                if (token[0] != '\0') {
                    opkg_type = atol(token);
                    if (opkg_type < 0) {
                        opkg_type = 0;
                    }
                    if (opkg_type > 1) {
                        opkg_type = 1;
                    }
                }
                log_printf("OPKG type is %i.\n", opkg_type);
                opkg_type_set = true;
                break;
            case 'a':
                log_printf("All FX are enabled (no performance check takes place).\n");
                all_fx_enabled = true;
                break;
            default:
                log_printf("*** Illegal option %s found on command line.\n", token);
                break;
            }
        }
    } while (*line != '\0');

    /* note: sound_card is not set before, and ReadRegistryValue can leave it alone */
    ReadRegistryValue(sound_card, "SoundCard", REGISTRY_VALUE_SIZE);
    if (_strcmpi(sound_card, "FALSE") == 0) {
        sound_level = 0;
        game_boot_config.sound.voices = 0;
        game_boot_config.sound.music = 0;
        game_boot_config.sound.sfx = 0;
        log_printf("NO SOUND CARD DETECTED.  Sound turned off.\n");
    }
    return &game_boot_config;
}

/* Copies the next word of line, up to a blank, a tab or the end, into token, which becomes empty when
   there is no word left, and returns the place in line behind it. The size of token is not tested. */
char *__cdecl GetNextToken(char *line, char *token)
{
    while (*line == ' ' || *line == '\t') {
        line++;
    }
    while (*line != ' ' && *line != '\t' && *line != '\0') {
        *token = *line;
        token++;
        line++;
    }
    *token = '\0';
    return line;
}

/* Does nothing. The game's start calls it before each of its parts: with 0 before a level, 1 before
   the front end and 2 before a cutscene. */
void __cdecl SetGamePhase(int phase)
{
    (void)phase;
}
