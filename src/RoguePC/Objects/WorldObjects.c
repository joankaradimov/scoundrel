#include "rs3d_decls.h"

/* worldobjects.c: the way from the records of a level (l3d.dat) to the objects of the game. When a level is
   loaded it loads the models and animations that the level's records need; during play l3d.c has it create
   the object of a record, with the handler of the record's base type, once the game flag and the counter the
   record waits for allow it and, for a record on the map grid, once the player's craft, or the camera of a
   cut scene, comes near. It also makes the copies for object generators, and changes the game flags and
   counters when an object is destroyed or disabled, an item is picked up or a trigger is entered or left,
   which is how the objects drive a level's events. */

#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif

#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif

/* where an object's variables come from */
#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif
#ifndef OBJ_UMEM_LARGE
#define OBJ_UMEM_LARGE 0x2
#endif
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4 /* no slot: data is left to the handler */
#endif
#ifndef OBJ_CLONE
#define OBJ_CLONE 0x20 /* made by worldobjects_CreateClone for an object generator */
#endif
#ifndef OBJ_SIDE_SHIFT
#define OBJ_SIDE_SHIFT 6 /* message_obj.flags: the two bits from here on hold 3 - the object's side */
#endif

#ifndef L3D_CAT_TYPE_GEOMETRY
#define L3D_CAT_TYPE_GEOMETRY 0
#endif

/* the BaseType of a level record */
#ifndef L3D_TYPE_STATIC
#define L3D_TYPE_STATIC 0x0
#endif
#ifndef L3D_TYPE_TIE_FIGHTER
#define L3D_TYPE_TIE_FIGHTER 0xc
#endif
#ifndef L3D_TYPE_GTURRET_TWIN_LASER
#define L3D_TYPE_GTURRET_TWIN_LASER 0xd
#endif
#ifndef L3D_TYPE_PROBE_DROID
#define L3D_TYPE_PROBE_DROID 0xe
#endif
#ifndef L3D_TYPE_ATAT
#define L3D_TYPE_ATAT 0xf
#endif
#ifndef L3D_TYPE_SOUNDBOX
#define L3D_TYPE_SOUNDBOX 0x10
#endif
#ifndef L3D_TYPE_TIE_INTERCEPTOR
#define L3D_TYPE_TIE_INTERCEPTOR 0x12
#endif
#ifndef L3D_TYPE_TIE_BOMBER
#define L3D_TYPE_TIE_BOMBER 0x13
#endif
#ifndef L3D_TYPE_GENERIC_DESTROYABLE
#define L3D_TYPE_GENERIC_DESTROYABLE 0x14
#endif
#ifndef L3D_TYPE_TRIGGER
#define L3D_TYPE_TRIGGER 0x18
#endif
#ifndef L3D_TYPE_OBJECT_GENERATOR
#define L3D_TYPE_OBJECT_GENERATOR 0x19
#endif
#ifndef L3D_TYPE_GTURRET_MISSILE
#define L3D_TYPE_GTURRET_MISSILE 0x1e
#endif
#ifndef L3D_TYPE_ATST
#define L3D_TYPE_ATST 0x1f
#endif
#ifndef L3D_TYPE_YACHT
#define L3D_TYPE_YACHT 0x21
#endif
#ifndef L3D_TYPE_SHUTTLE_IMPERIAL
#define L3D_TYPE_SHUTTLE_IMPERIAL 0x24
#endif
#ifndef L3D_TYPE_TANK_DROID
#define L3D_TYPE_TANK_DROID 0x25
#endif
#ifndef L3D_TYPE_WINGMAN
#define L3D_TYPE_WINGMAN 0x27
#endif
#ifndef L3D_TYPE_GTURRET_MEGA
#define L3D_TYPE_GTURRET_MEGA 0x28
#endif
#ifndef L3D_TYPE_TIE_D
#define L3D_TYPE_TIE_D 0x29
#endif
#ifndef L3D_TYPE_RADAR_DISH
#define L3D_TYPE_RADAR_DISH 0x2a
#endif
#ifndef L3D_TYPE_CONVOY_TRANSPORT
#define L3D_TYPE_CONVOY_TRANSPORT 0x2b
#endif
#ifndef L3D_TYPE_SHUTTLE_HLS
#define L3D_TYPE_SHUTTLE_HLS 0x2c
#endif
#ifndef L3D_TYPE_CONVOY_CARGO
#define L3D_TYPE_CONVOY_CARGO 0x2d
#endif
#ifndef L3D_TYPE_CONVOY_COMBAT
#define L3D_TYPE_CONVOY_COMBAT 0x2e
#endif
#ifndef L3D_TYPE_TRAIN_ENGINE
#define L3D_TYPE_TRAIN_ENGINE 0x2f
#endif
#ifndef L3D_TYPE_TRAIN_DEFENSE
#define L3D_TYPE_TRAIN_DEFENSE 0x30
#endif
#ifndef L3D_TYPE_TRAIN_CONTAINER
#define L3D_TYPE_TRAIN_CONTAINER 0x31
#endif
#ifndef L3D_TYPE_SHIELD
#define L3D_TYPE_SHIELD 0x32
#endif
#ifndef L3D_TYPE_TRAIN_PILLAR
#define L3D_TYPE_TRAIN_PILLAR 0x33 /* loads "train_pil" */
#endif
#ifndef L3D_TYPE_TRAIN_REBEL_ENGINE
#define L3D_TYPE_TRAIN_REBEL_ENGINE 0x34
#endif
#ifndef L3D_TYPE_TRAIN_REBEL_CARGO
#define L3D_TYPE_TRAIN_REBEL_CARGO 0x35
#endif
#ifndef L3D_TYPE_TRAIN_REBEL_PILLAR
#define L3D_TYPE_TRAIN_REBEL_PILLAR 0x36 /* loads "r_tr_pil" */
#endif
#ifndef L3D_TYPE_WORLD_DEVASTATOR
#define L3D_TYPE_WORLD_DEVASTATOR 0x37
#endif
#ifndef L3D_TYPE_STORMTROOPER
#define L3D_TYPE_STORMTROOPER 0x3b
#endif
#ifndef L3D_TYPE_REBEL_PILOT
#define L3D_TYPE_REBEL_PILOT 0x3c
#endif
#ifndef L3D_TYPE_CIVILIAN
#define L3D_TYPE_CIVILIAN 0x3d
#endif
#ifndef L3D_TYPE_ASSAULT_BOAT
#define L3D_TYPE_ASSAULT_BOAT 0x3e
#endif
#ifndef L3D_TYPE_WAVESKIMMER
#define L3D_TYPE_WAVESKIMMER 0x40
#endif
#ifndef L3D_TYPE_GTURRET_SINGLE_LASER
#define L3D_TYPE_GTURRET_SINGLE_LASER 0x41
#endif
#ifndef L3D_TYPE_GTURRET_LASER_OR_MISSILE
#define L3D_TYPE_GTURRET_LASER_OR_MISSILE 0x42
#endif
#ifndef L3D_TYPE_TIE_TCC
#define L3D_TYPE_TIE_TCC 0x43 /* the cloud car */
#endif
#ifndef L3D_TYPE_LANDING_PLATFORM
#define L3D_TYPE_LANDING_PLATFORM 0x44 /* loads "lplatform" */
#endif
#ifndef L3D_TYPE_GENERIC_VEHICLE
#define L3D_TYPE_GENERIC_VEHICLE 0x46
#endif
#ifndef L3D_TYPE_ATPT
#define L3D_TYPE_ATPT 0x47
#endif
#ifndef L3D_TYPE_SHUTTLE_MSHUTTLE
#define L3D_TYPE_SHUTTLE_MSHUTTLE 0x48
#endif
#ifndef L3D_TYPE_POWER_GENERATOR
#define L3D_TYPE_POWER_GENERATOR 0x4a
#endif
#ifndef L3D_TYPE_TECHNOLOGY_ITEM
#define L3D_TYPE_TECHNOLOGY_ITEM 0x4c
#endif
#ifndef L3D_TYPE_SHUTTLE_RAPTOR
#define L3D_TYPE_SHUTTLE_RAPTOR 0x4d
#endif
#ifndef L3D_TYPE_TORPEDO_TARGET
#define L3D_TYPE_TORPEDO_TARGET 0x4f /* a building of the enemy whose record's DestroyEvent a torpedo's hit sets off */
#endif
#ifndef L3D_TYPE_BLACK_SOLDIER
#define L3D_TYPE_BLACK_SOLDIER 0x50
#endif

/* what worldobjects_GetGridPlacement answers */
#ifndef PLACE_ON_GRID
#define PLACE_ON_GRID 1
#endif
#ifndef PLACE_IN_LIST
#define PLACE_IN_LIST 2
#endif

/* game_level, which counts the program's list of level names ("5 : Gerrard V") from 0 */
#ifndef LEVEL_GERRARD_V
#define LEVEL_GERRARD_V 4
#endif
#ifndef LEVEL_JADE_MOON
#define LEVEL_JADE_MOON 5
#endif
#ifndef LEVEL_CONSTRUCTION_YARDS
#define LEVEL_CONSTRUCTION_YARDS 6
#endif
#ifndef LEVEL_KESSEL_2
#define LEVEL_KESSEL_2 9 /* the second of the two levels called Kessel */
#endif
#ifndef LEVEL_FEST
#define LEVEL_FEST 11
#endif
#ifndef LEVEL_SULLUST
#define LEVEL_SULLUST 13
#endif
#ifndef LEVEL_MOFF_SEERDON
#define LEVEL_MOFF_SEERDON 14
#endif
#ifndef LEVEL_CALAMARI
#define LEVEL_CALAMARI 15
#endif
#ifndef LEVEL_SILVER_BONUS
#define LEVEL_SILVER_BONUS 17 /* the second bonus level */
#endif

/* l3d_wingman.CraftType */
#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef CRAFT_AWING
#define CRAFT_AWING 2
#endif
#ifndef CRAFT_VWING
#define CRAFT_VWING 3
#endif
#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
#endif
#ifndef CRAFT_FALCON
#define CRAFT_FALCON 5
#endif
#ifndef CRAFT_TIE_INTER
#define CRAFT_TIE_INTER 6
#endif
#ifndef CRAFT_T16
#define CRAFT_T16 7
#endif

/* the shadow images that are loaded here */
#ifndef SHADOW_TYPE_AWING
#define SHADOW_TYPE_AWING 0
#endif
#ifndef SHADOW_TYPE_VWING
#define SHADOW_TYPE_VWING 1
#endif
#ifndef SHADOW_TYPE_XWING
#define SHADOW_TYPE_XWING 2
#endif
#ifndef SHADOW_TYPE_YWING
#define SHADOW_TYPE_YWING 3
#endif
#ifndef SHADOW_TYPE_SPEEDER
#define SHADOW_TYPE_SPEEDER 4
#endif
#ifndef SHADOW_TYPE_FALCON
#define SHADOW_TYPE_FALCON 5
#endif
#ifndef SHADOW_TYPE_T16
#define SHADOW_TYPE_T16 6
#endif
#ifndef SHADOW_TYPE_TIE_INTER
#define SHADOW_TYPE_TIE_INTER 7
#endif
#ifndef SHADOW_TYPE_TIE_BOMBER
#define SHADOW_TYPE_TIE_BOMBER 13
#endif

#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
#endif

/* indexes into worldobjects_tex_anims: a walking person's running animation is at twice its
   TROOPER_ number, and the stormtrooper's shooting one behind its running one */
#ifndef STORMTROOPER_RUN_ANIM
#define STORMTROOPER_RUN_ANIM 0
#endif
#ifndef STORMTROOPER_SHOOT_ANIM
#define STORMTROOPER_SHOOT_ANIM 1
#endif
#ifndef TROOPER_REBEL_PILOT
#define TROOPER_REBEL_PILOT 1
#endif
#ifndef TROOPER_CIVILIAN
#define TROOPER_CIVILIAN 2
#endif
#ifndef TROOPER_BLACK_SOLDIER
#define TROOPER_BLACK_SOLDIER 3
#endif

#ifndef MAX_GAME_FLAGS
#define MAX_GAME_FLAGS 128
#endif
#ifndef MAX_GAME_COUNTERS
#define MAX_GAME_COUNTERS 128
#endif

/* the time step of an object's first update */
#ifndef FIRST_TIME_STEP
#define FIRST_TIME_STEP (1.0f / 30.0f)
#endif

/* Loads what the objects of the current level (l3d.dat) need: for each base type, at its first record,
   the model files and the walkers' animations, for each wingman the model and the shadow of its craft,
   then the lamps, the shield's palette and the running and shooting animations of the walking people
   where the level has a use for them. Types without a case here are passed over. Also sets every entry
   of turret_active to 1. Always returns true. */
bool __cdecl worldobjects_LoadDatFileAssets(void)
{
    float *color_scale;
    l3d_object *record;
    l3d_wingman *wingman;
    l3d_shield *shield;
    char path[40];
    char *dir;
    char *model;
    int type;
    int shadow;
    uint i;
    bool set_flag;

    model = NULL;
    color_scale = NULL;
    memset(turret_active, 1, sizeof(turret_active));
    memset(worldobjects_type_loaded, 0, sizeof(worldobjects_type_loaded));
    memset(worldobjects_tex_anims, 0xff, sizeof(worldobjects_tex_anims));

    for (i = 0; i < l3d.dat->lists[L3D_CAT_TYPE_GEOMETRY].count; i++) {
        /* note: the program has a disabled test of the record's byte 3 here, which would pass over the
           records that have it set */
        color_scale = NULL;
        record = l3d.dat->lists[L3D_CAT_TYPE_GEOMETRY].items[i];
        type = record->BaseType;
        dir = "";
        set_flag = true;
        /* note: in a cut scene l3d_LoadDatFile has given the records of all but some base types the type
           0xffff, for which this reads, and sets, a byte far behind the array */
        if (worldobjects_type_loaded[type]) {
            continue;
        }
        worldobjects_type_loaded[type] = 1;
        switch (type) {
        case L3D_TYPE_TIE_FIGHTER:
            dir = "imp_stuff/";
            model = "tiefighter";
            break;
        case L3D_TYPE_TIE_INTERCEPTOR:
            dir = "imp_stuff/";
            model = "tieinter";
            break;
        case L3D_TYPE_TIE_BOMBER:
            shadows_Load(SHADOW_TYPE_TIE_BOMBER);
            dir = "imp_stuff/";
            model = "tiebomber";
            break;
        case L3D_TYPE_TIE_D:
            dir = "imp_stuff/";
            model = "tie_d";
            break;
        case L3D_TYPE_GTURRET_TWIN_LASER:
            dir = "imp_stuff/";
            model = params_GetModelVariant(4) ? "gun_turretl" : "gun_turret";
            break;
        case L3D_TYPE_PROBE_DROID:
            dir = "imp_stuff/";
            model = "prbdroid";
            break;
        case L3D_TYPE_GTURRET_MISSILE:
            dir = "imp_stuff/";
            /* note: the other way round than the gun turret, whose name with the l goes with a variant
               that is not 0 */
            model = params_GetModelVariant(4) ? "mis_turret" : "mis_turretl";
            break;
        case L3D_TYPE_GENERIC_DESTROYABLE:
            dir = "gnrc_stuff/";
            model = "destbuild";
            break;
        case L3D_TYPE_RADAR_DISH:
            dir = "gnrc_stuff/";
            model = "radardish";
            break;
        case L3D_TYPE_SHUTTLE_IMPERIAL:
            dir = "imp_stuff/";
            model = "shuttle";
            break;
        case L3D_TYPE_TANK_DROID:
            dir = "imp_stuff/";
            model = "tankdroid";
            break;
        case L3D_TYPE_CONVOY_TRANSPORT:
            dir = "reb_stuff/";
            model = "r_transp";
            break;
        case L3D_TYPE_CONVOY_CARGO:
            dir = "imp_stuff/";
            model = "cargo01";
            break;
        case L3D_TYPE_ASSAULT_BOAT:
            dir = "imp_stuff/";
            model = "assboat";
            break;
        case L3D_TYPE_WAVESKIMMER:
            dir = "imp_stuff/";
            model = "wskimmer";
            break;
        case L3D_TYPE_CONVOY_COMBAT:
            dir = "reb_stuff/";
            model = "r_combat";
            break;
        case L3D_TYPE_SHIELD:
            /* note: the first shield's file serves all the shields of the level */
            dir = "gnrc_stuff/";
            shield = l3d.dat->lists[L3D_CAT_TYPE_GEOMETRY].items[i];
            model = shield->AltModel != 0 ? "shield_h" : "shield";
            set_flag = false;
            break;
        case L3D_TYPE_WORLD_DEVASTATOR:
            object_LoadHMTAndHOB("imp_stuff/wrld_dvfx", color_scale, 0, 0);
            dir = "imp_stuff/";
            model = "wrld_dvstr";
            break;
        case L3D_TYPE_STORMTROOPER:
            dir = "imp_stuff/";
            model = "trooper";
            break;
        case L3D_TYPE_BLACK_SOLDIER:
            dir = "imp_stuff/";
            model = "bsoldier";
            break;
        case L3D_TYPE_REBEL_PILOT:
            dir = "reb_stuff/";
            model = "r_pilot";
            break;
        case L3D_TYPE_CIVILIAN:
            dir = "gnrc_stuff/";
            model = "civilian";
            break;
        case L3D_TYPE_GTURRET_SINGLE_LASER:
            dir = "reb_stuff/";
            model = "r_turret";
            break;
        case L3D_TYPE_GTURRET_LASER_OR_MISSILE:
            dir = "imp_stuff/";
            model = "tal_turret";
            break;
        case L3D_TYPE_TIE_TCC:
            dir = "gnrc_stuff/";
            model = "cloudcar";
            break;
        case L3D_TYPE_LANDING_PLATFORM:
            object_LoadHMTAndHOB(params_GetModelVariant(3) ? "imp_stuff/lplatformlo" : "imp_stuff/lplatform",
                                 color_scale, 1, HAL_MESH_NO_FOG);
            continue;
        case L3D_TYPE_POWER_GENERATOR:
            dir = "imp_stuff/";
            model = "pwrgen";
            break;
        case L3D_TYPE_TECHNOLOGY_ITEM:
            dir = "gnrc_stuff/";
            model = "powerup";
            set_flag = false;
            break;
        case L3D_TYPE_SHUTTLE_RAPTOR:
            dir = "imp_stuff/";
            model = "raptor";
            break;
        case L3D_TYPE_SHUTTLE_HLS:
            dir = "imp_stuff/";
            model = "hvyshut";
            break;
        case L3D_TYPE_SHUTTLE_MSHUTTLE:
            dir = "imp_stuff/";
            model = "bosshut";
            break;
        case L3D_TYPE_ATAT:
            dir = "imp_stuff/";
            model = "atat";
            switch (game_level) {
            case LEVEL_CONSTRUCTION_YARDS:
                color_scale = worldobjects_walker_color_scale;
                break;
            }
            anim_Load("imp_stuff/atat_walk");
            anim_Load("imp_stuff/atat_die");
            break;
        case L3D_TYPE_ATST:
            dir = "imp_stuff/";
            model = params_GetModelVariant(1) ? "atst_hi" : "atst";
            switch (game_level) {
            case LEVEL_CONSTRUCTION_YARDS:
                color_scale = worldobjects_walker_color_scale;
                break;
            }
            anim_Load("imp_stuff/atst_walk");
            anim_Load("imp_stuff/atst_start");
            anim_Load("imp_stuff/atst_stop");
            break;
        case L3D_TYPE_ATPT:
            dir = "reb_stuff/";
            model = "atpt_i_hi";
            anim_Load("reb_stuff/atpt_walk");
            anim_Load("reb_stuff/atpt_start");
            anim_Load("reb_stuff/atpt_stop");
            break;
        case L3D_TYPE_GTURRET_MEGA:
            dir = "imp_stuff/";
            switch (game_level) {
            case LEVEL_GERRARD_V:
                model = "g5turret";
                break;
            case LEVEL_SILVER_BONUS:
                model = "dsturret";
                break;
            default:
                model = "megaturret";
                break;
            }
            break;
        case L3D_TYPE_TRAIN_ENGINE:
        case L3D_TYPE_TRAIN_DEFENSE:
        case L3D_TYPE_TRAIN_CONTAINER:
            worldobjects_type_loaded[L3D_TYPE_TRAIN_ENGINE] = worldobjects_type_loaded[L3D_TYPE_TRAIN_DEFENSE] =
                worldobjects_type_loaded[L3D_TYPE_TRAIN_CONTAINER] = 1;
            dir = "imp_stuff/";
            model = "train";
            break;
        case 0x45:
            /* note: model would still be that of an earlier record */
            _assert("0", "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 249);
            break;
        case L3D_TYPE_TRAIN_PILLAR:
            dir = "imp_stuff/";
            model = "train_pil";
            break;
        case L3D_TYPE_TRAIN_REBEL_ENGINE:
        case L3D_TYPE_TRAIN_REBEL_CARGO:
            worldobjects_type_loaded[L3D_TYPE_TRAIN_REBEL_ENGINE] =
                worldobjects_type_loaded[L3D_TYPE_TRAIN_REBEL_CARGO] = 1;
            dir = "reb_stuff/";
            model = "r_train";
            break;
        case L3D_TYPE_TRAIN_REBEL_PILLAR:
            dir = "reb_stuff/";
            model = "r_tr_pil";
            break;
        case L3D_TYPE_WINGMAN:
            /* the next wingman can have another craft */
            worldobjects_type_loaded[type] = 0;
            wingman = l3d.dat->lists[L3D_CAT_TYPE_GEOMETRY].items[i];
            switch (wingman->CraftType) {
            default:
                model = "wmxwng";
                shadow = SHADOW_TYPE_XWING;
                break;
            case CRAFT_YWING:
                model = "wmywng";
                shadow = SHADOW_TYPE_YWING;
                break;
            case CRAFT_AWING:
                model = "wmawng";
                shadow = SHADOW_TYPE_AWING;
                break;
            case CRAFT_VWING:
                model = "wmvwng";
                shadow = SHADOW_TYPE_VWING;
                break;
            case CRAFT_SPEEDER:
                model = "wmspdr";
                shadow = SHADOW_TYPE_SPEEDER;
                break;
            case CRAFT_FALCON:
                model = "wmfalc";
                shadow = SHADOW_TYPE_FALCON;
                break;
            case CRAFT_TIE_INTER:
                model = "tie";
                shadow = SHADOW_TYPE_TIE_INTER;
                break;
            case CRAFT_T16:
                model = "t16";
                shadow = SHADOW_TYPE_T16;
                break;
            }
            if (!object_IsLoaded(model)) {
                sprintf(path, "pl_crafts/%s", model);
                object_LoadHMTAndHOB(path, color_scale, 1, 0);
            }
            shadows_Load(shadow);
            continue;
        default:
            model = NULL;
            break;
        }

        if (model != NULL) {
            sprintf(path, "%s%s", dir, model);
            /* note: object_LoadHMTAndHOB does not test the flag 0x1, so both calls load alike */
            if (set_flag) {
                object_LoadHMTAndHOB(path, color_scale, 1, 0);
            } else {
                object_LoadHMTAndHOB(path, color_scale, 0, 0);
            }
        }
    }

    switch (game_level) {
    case LEVEL_JADE_MOON:
    case LEVEL_CONSTRUCTION_YARDS:
    case LEVEL_KESSEL_2:
    case LEVEL_FEST:
    case LEVEL_SULLUST:
    case LEVEL_MOFF_SEERDON:
        /* note: color_scale is what the last record of the level left, so in the construction yards the
           lamps get the walkers' colours if that one is an AT-AT or an AT-ST, the first of its type */
        object_LoadHMTAndHOB("gnrc_stuff/lamps", color_scale, 1, HAL_MESH_NO_FOG);
        break;
    }
    if (worldobjects_type_loaded[L3D_TYPE_SHIELD] || game_level == LEVEL_CALAMARI) {
        shield_LoadPalette();
    }

    /* note: behind each of the next four loads the program has a second branch that is never taken: it
       loads the same animation from a resource whose name ends in "_lo" and runs it at 2.4 frames a
       second, for the stormtrooper without a shooting animation */
    if (worldobjects_type_loaded[L3D_TYPE_STORMTROOPER]) {
        dir = "imp_stuff/";
        model = "trooper"; /* not read again, as in the next three */
        sprintf(path, "%strp_anm_run", dir);
        worldobjects_tex_anims[STORMTROOPER_RUN_ANIM] = tex_anim_Load("st_run", path);
        sprintf(path, "%strp_anm_sht", dir);
        worldobjects_tex_anims[STORMTROOPER_SHOOT_ANIM] = tex_anim_Load("st_sht", path);
        tex_anim_Start(worldobjects_tex_anims[STORMTROOPER_RUN_ANIM], 12.0f, 0);
        tex_anim_Start(worldobjects_tex_anims[STORMTROOPER_SHOOT_ANIM], 12.0f, 0);
    }
    if (worldobjects_type_loaded[L3D_TYPE_REBEL_PILOT]) {
        dir = "reb_stuff/";
        model = "r_pilot";
        sprintf(path, "%sr_pilot_anm", dir);
        worldobjects_tex_anims[TROOPER_REBEL_PILOT * 2] = tex_anim_Load("rp_run", path);
        tex_anim_Start(worldobjects_tex_anims[TROOPER_REBEL_PILOT * 2], 12.0f, 0);
    }
    if (worldobjects_type_loaded[L3D_TYPE_CIVILIAN]) {
        dir = "gnrc_stuff/";
        model = "civilian";
        sprintf(path, "%sciv_anm_run", dir);
        worldobjects_tex_anims[TROOPER_CIVILIAN * 2] = tex_anim_Load("civ_run", path);
        tex_anim_Start(worldobjects_tex_anims[TROOPER_CIVILIAN * 2], 12.0f, 0);
    }
    if (worldobjects_type_loaded[L3D_TYPE_BLACK_SOLDIER]) {
        dir = "imp_stuff/";
        model = "trooper";
        sprintf(path, "%sblk_anm_run", dir);
        worldobjects_tex_anims[TROOPER_BLACK_SOLDIER * 2] = tex_anim_Load("ibu_run", path);
        tex_anim_Start(worldobjects_tex_anims[TROOPER_BLACK_SOLDIER * 2], 12.0f, 0);
    }
    return true;
}

/* The counterpart of worldobjects_LoadDatFileAssets when a level is left: frees nothing and returns
   true. */
bool __cdecl worldobjects_FreeDatFileAssets(void)
{
    return true;
}

/* Creates the game object of a level record (param; also a sound box's), with the handler that goes with
   its base type, or as a static object for a type that has none. The object gets the record as the data
   of its MSG_NEW and one update of a thirtieth of a second, and the record keeps its id. Returns the id,
   or NODE_NIL when the object got none. */
ushort __cdecl worldobjects_CreateObject(void *param)
{
    l3d_object *record;
    l3d_gend *generic;
    ushort id;
    ushort flags;
    float time_step;

    record = param;
    id = NODE_NIL;
    switch (record->BaseType) {
    case L3D_TYPE_GENERIC_DESTROYABLE:
        generic = param;
        flags = OBJ_UMEM_SMALL;
        flags |= (3 - generic->Side) << OBJ_SIDE_SHIFT;
        id = message_CreateObject(genericdestroyable_Handler, param, flags, 40);
        break;
    case L3D_TYPE_TIE_FIGHTER:
    case L3D_TYPE_TIE_INTERCEPTOR:
    case L3D_TYPE_TIE_BOMBER:
    case L3D_TYPE_TIE_D:
    case L3D_TYPE_TIE_TCC:
        id = message_CreateObject(tie_fighter_Handler, param, OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_GTURRET_TWIN_LASER:
    case L3D_TYPE_GTURRET_MISSILE:
    case L3D_TYPE_GTURRET_MEGA:
    case L3D_TYPE_GTURRET_SINGLE_LASER:
    case L3D_TYPE_GTURRET_LASER_OR_MISSILE:
        id = message_CreateObject(gunturret_Handler, param, OBJ_UMEM_LARGE, 80);
        break;
    case L3D_TYPE_PROBE_DROID:
        id = message_CreateObject(probedroid_Handler, param, OBJ_UMEM_OWN, 85);
        break;
    case L3D_TYPE_ATAT:
        id = message_CreateObject(atat_Handler, param, OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_ATST:
        id = message_CreateObject(atst_Handler, param, OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_ATPT:
        id = message_CreateObject(atpt_Handler, param, OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_YACHT:
        id = message_CreateObject(yachts_Handler, param, OBJ_UMEM_OWN, 85);
        break;
    case L3D_TYPE_SHUTTLE_IMPERIAL:
    case L3D_TYPE_SHUTTLE_HLS:
    case L3D_TYPE_SHUTTLE_MSHUTTLE:
    case L3D_TYPE_SHUTTLE_RAPTOR:
        id = message_CreateObject(shuttle_Handler, param, OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_TANK_DROID:
        id = message_CreateObject(tankdroid_Handler, param, OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_STORMTROOPER:
    case L3D_TYPE_REBEL_PILOT:
    case L3D_TYPE_CIVILIAN:
    case L3D_TYPE_BLACK_SOLDIER:
        id = message_CreateObject(stormtrooper_Handler, param, OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_WINGMAN:
        id = message_CreateObject(wingmen_Handler, param, OBJ_UMEM_LARGE, 90);
        break;
    case L3D_TYPE_RADAR_DISH:
        id = message_CreateObject(radardish_Handler, param, OBJ_UMEM_LARGE, 90);
        break;
    case L3D_TYPE_CONVOY_TRANSPORT:
    case L3D_TYPE_CONVOY_CARGO:
    case L3D_TYPE_CONVOY_COMBAT:
        id = message_CreateObject(convoy_Handler, param, OBJ_UMEM_LARGE, 90);
        break;
    case L3D_TYPE_SOUNDBOX:
        id = message_CreateObject(soundboxes_Handler, param, OBJ_UMEM_SMALL, 100);
        break;
    case L3D_TYPE_OBJECT_GENERATOR:
        id = message_CreateObject(objgenerator_Handler, param, OBJ_UMEM_SMALL, 100);
        break;
    case L3D_TYPE_TRAIN_ENGINE:
    case L3D_TYPE_TRAIN_DEFENSE:
    case L3D_TYPE_TRAIN_CONTAINER:
    case L3D_TYPE_TRAIN_REBEL_ENGINE:
    case L3D_TYPE_TRAIN_REBEL_CARGO:
        id = message_CreateObject(train_Handler, param, OBJ_UMEM_LARGE, 100);
        break;
    case L3D_TYPE_SHIELD:
        id = message_CreateObject(shield_Handler, param, OBJ_UMEM_OWN, 100);
        break;
    case L3D_TYPE_TRAIN_PILLAR:
    case L3D_TYPE_TRAIN_REBEL_PILLAR:
    case L3D_TYPE_LANDING_PLATFORM:
    case 0x4b:
    case L3D_TYPE_TORPEDO_TARGET:
        id = message_CreateObject(nondestructibles_Handler, param, OBJ_UMEM_SMALL, 40);
        break;
    case L3D_TYPE_ASSAULT_BOAT:
        id = message_CreateObject(attackcraft_Handler, param, OBJ_UMEM_OWN, 85);
        break;
    case L3D_TYPE_WAVESKIMMER:
        id = message_CreateObject(attackcraft_Handler, param, OBJ_UMEM_OWN, 90);
        break;
    case L3D_TYPE_WORLD_DEVASTATOR:
        id = message_CreateObject(worlddevastator_Handler, param, OBJ_UMEM_OWN, 85);
        break;
    case L3D_TYPE_GENERIC_VEHICLE:
        id = message_CreateObject(genericvehicle_Handler, param, OBJ_UMEM_LARGE, 40);
        break;
    case L3D_TYPE_POWER_GENERATOR:
        id = message_CreateObject(powergenerator_Handler, param, OBJ_UMEM_OWN, 100);
        break;
    case L3D_TYPE_TECHNOLOGY_ITEM:
        id = message_CreateObject(technologyitem_Handler, param, OBJ_UMEM_SMALL, 100);
        break;
    default:
        id = message_CreateObject(l3d_StaticHandler, param, OBJ_UMEM_SMALL, 40);
        break;
    }

    time_step = FIRST_TIME_STEP;
    if (id != NODE_NIL) {
        record->ID = id;
        message_Send(id, MSG_UPDATE, &time_step);
    }
    return id;
}

/* Creates the object an object generator makes, of the base type of the level record nm->l3dCloneParam:
   a TIE, a cloud car, an AT-ST, a yacht, a shuttle or a walking person. Its handler gets nm as the data of
   MSG_NEW_CLONE, then an update of a thirtieth of a second, and the level record keeps the id of the
   last object made from it. Returns the id, or NODE_NIL for another base type or when the object got
   none. */
ushort __cdecl worldobjects_CreateClone(OBJGEN_NEW_MSG *nm)
{
    l3d_object *record;
    ushort id;
    float time_step;

    id = NODE_NIL;
    record = nm->l3dCloneParam;
    switch (record->BaseType) {
    case L3D_TYPE_TIE_FIGHTER:
    case L3D_TYPE_TIE_INTERCEPTOR:
    case L3D_TYPE_TIE_BOMBER:
    case L3D_TYPE_TIE_D:
    case L3D_TYPE_TIE_TCC:
        id = message_CreateClone(tie_fighter_Handler, nm, OBJ_CLONE | OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_SHUTTLE_IMPERIAL:
    case L3D_TYPE_SHUTTLE_HLS:
    case L3D_TYPE_SHUTTLE_MSHUTTLE:
    case L3D_TYPE_SHUTTLE_RAPTOR:
        id = message_CreateClone(shuttle_Handler, nm, OBJ_CLONE | OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_YACHT:
        /* note: worldobjects_CreateObject has OBJ_UMEM_OWN here. yachts_Handler puts a block of its own
           in obj->data, which message_FreeUmem then takes for the slot when the yacht is deleted */
        id = message_CreateClone(yachts_Handler, nm, OBJ_CLONE | OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_ATST:
        id = message_CreateClone(atst_Handler, nm, OBJ_CLONE | OBJ_UMEM_LARGE, 85);
        break;
    case L3D_TYPE_STORMTROOPER:
    case L3D_TYPE_REBEL_PILOT:
    case L3D_TYPE_CIVILIAN:
    case L3D_TYPE_BLACK_SOLDIER:
        id = message_CreateClone(stormtrooper_Handler, nm, OBJ_CLONE | OBJ_UMEM_LARGE, 85);
        break;
    }

    time_step = FIRST_TIME_STEP;
    if (id != NODE_NIL) {
        record = nm->l3dCloneParam;
        record->ID = id;
        message_Send(id, MSG_UPDATE, &time_step);
    }
    return id;
}

/* Says where the level record p waits for its game object to be created: PLACE_ON_GRID for the map grid,
   PLACE_IN_LIST for NonGridObjects, 0 for neither. Most types have a member that chooses between the
   two; some are always on the grid. l3d_LoadDatFile does not ask this for a trigger or an object
   generator, which never get into NonGridObjects: for those trigger_BuildSphereLists asks, and passes
   over one that is not PLACE_ON_GRID. difficulty is not read. */
int __cdecl worldobjects_GetGridPlacement(void *p, int difficulty)
{
    l3d_object *record;
    l3d_genv *object;
    l3d_shield *shield;
    l3d_obstacle *obstacle;
    l3d_objgen *generator;

    /* note: a disabled test comes first here, which would return 0 */
    record = p;
    switch (record->BaseType) {
    case L3D_TYPE_STATIC:
    case 0x52:
        return PLACE_ON_GRID;
    case L3D_TYPE_GENERIC_DESTROYABLE:
        return PLACE_ON_GRID;
    case L3D_TYPE_TIE_FIGHTER:
    case L3D_TYPE_GTURRET_TWIN_LASER:
    case L3D_TYPE_PROBE_DROID:
    case L3D_TYPE_ATAT:
    case L3D_TYPE_TIE_INTERCEPTOR:
    case L3D_TYPE_TIE_BOMBER:
    case L3D_TYPE_GTURRET_MISSILE:
    case L3D_TYPE_ATST:
    case L3D_TYPE_YACHT:
    case L3D_TYPE_SHUTTLE_IMPERIAL:
    case L3D_TYPE_TANK_DROID:
    case L3D_TYPE_WINGMAN:
    case L3D_TYPE_GTURRET_MEGA:
    case L3D_TYPE_TIE_D:
    case L3D_TYPE_RADAR_DISH:
    case L3D_TYPE_CONVOY_TRANSPORT:
    case L3D_TYPE_SHUTTLE_HLS:
    case L3D_TYPE_CONVOY_CARGO:
    case L3D_TYPE_CONVOY_COMBAT:
    case L3D_TYPE_TRAIN_ENGINE:
    case L3D_TYPE_TRAIN_DEFENSE:
    case L3D_TYPE_TRAIN_CONTAINER:
    case L3D_TYPE_TRAIN_REBEL_ENGINE:
    case L3D_TYPE_TRAIN_REBEL_CARGO:
    case L3D_TYPE_WORLD_DEVASTATOR:
    case L3D_TYPE_STORMTROOPER:
    case L3D_TYPE_REBEL_PILOT:
    case L3D_TYPE_CIVILIAN:
    case L3D_TYPE_ASSAULT_BOAT:
    case L3D_TYPE_WAVESKIMMER:
    case L3D_TYPE_GTURRET_SINGLE_LASER:
    case L3D_TYPE_GTURRET_LASER_OR_MISSILE:
    case L3D_TYPE_TIE_TCC:
    case L3D_TYPE_GENERIC_VEHICLE:
    case L3D_TYPE_ATPT:
    case L3D_TYPE_SHUTTLE_MSHUTTLE:
    case L3D_TYPE_POWER_GENERATOR:
    case L3D_TYPE_SHUTTLE_RAPTOR:
    case L3D_TYPE_BLACK_SOLDIER:
        object = p; /* the records of all these types have OnMapGrid in the same place */
        return object->OnMapGrid != 0 ? PLACE_ON_GRID : PLACE_IN_LIST;
    case L3D_TYPE_SHIELD:
        shield = p;
        return shield->OnMapGrid != 0 ? PLACE_ON_GRID : PLACE_IN_LIST;
    case L3D_TYPE_TECHNOLOGY_ITEM:
        return PLACE_ON_GRID;
    case L3D_TYPE_TRAIN_PILLAR:
    case L3D_TYPE_TRAIN_REBEL_PILLAR:
    case L3D_TYPE_LANDING_PLATFORM:
    case 0x4b:
    case L3D_TYPE_TORPEDO_TARGET:
        obstacle = p;
        return obstacle->OnMapGrid != 0 ? PLACE_ON_GRID : PLACE_IN_LIST;
    case L3D_TYPE_OBJECT_GENERATOR:
        generator = p;
        return generator->OnMapGrid != 0 ? PLACE_ON_GRID : PLACE_IN_LIST;
    case L3D_TYPE_TRIGGER:
        return PLACE_ON_GRID;
    default:
        return 0;
    }
}

/* Returns whether the game object of the level record param may be created now: 0 while the game flag
   ValidateFlag is not set or the game counter ValidateCounter is below ValidateCount, else 1. A
   ValidateFlag or a ValidateCounter of 0 asks for nothing, and a base type without a case here is always
   valid. */
int __cdecl worldobjects_Validate(void *param)
{
    l3d_object *record;

    record = param;
    switch (record->BaseType) {
    case L3D_TYPE_TIE_FIGHTER:
    case L3D_TYPE_GTURRET_TWIN_LASER:
    case L3D_TYPE_PROBE_DROID:
    case L3D_TYPE_ATAT:
    case L3D_TYPE_TIE_INTERCEPTOR:
    case L3D_TYPE_TIE_BOMBER:
    case L3D_TYPE_GENERIC_DESTROYABLE:
    case L3D_TYPE_GTURRET_MISSILE:
    case L3D_TYPE_ATST:
    case L3D_TYPE_YACHT:
    case L3D_TYPE_SHUTTLE_IMPERIAL:
    case L3D_TYPE_TANK_DROID:
    case L3D_TYPE_WINGMAN:
    case L3D_TYPE_GTURRET_MEGA:
    case L3D_TYPE_TIE_D:
    case L3D_TYPE_RADAR_DISH:
    case L3D_TYPE_CONVOY_TRANSPORT:
    case L3D_TYPE_SHUTTLE_HLS:
    case L3D_TYPE_CONVOY_CARGO:
    case L3D_TYPE_CONVOY_COMBAT:
    case L3D_TYPE_TRAIN_ENGINE:
    case L3D_TYPE_TRAIN_DEFENSE:
    case L3D_TYPE_TRAIN_CONTAINER:
    case L3D_TYPE_SHIELD:
    case L3D_TYPE_TRAIN_REBEL_ENGINE:
    case L3D_TYPE_TRAIN_REBEL_CARGO:
    case L3D_TYPE_WORLD_DEVASTATOR:
    case L3D_TYPE_STORMTROOPER:
    case L3D_TYPE_REBEL_PILOT:
    case L3D_TYPE_CIVILIAN:
    case L3D_TYPE_ASSAULT_BOAT:
    case L3D_TYPE_WAVESKIMMER:
    case L3D_TYPE_GTURRET_SINGLE_LASER:
    case L3D_TYPE_GTURRET_LASER_OR_MISSILE:
    case L3D_TYPE_TIE_TCC:
    case L3D_TYPE_GENERIC_VEHICLE:
    case L3D_TYPE_ATPT:
    case L3D_TYPE_SHUTTLE_MSHUTTLE:
    case L3D_TYPE_POWER_GENERATOR:
    case L3D_TYPE_SHUTTLE_RAPTOR:
    case L3D_TYPE_BLACK_SOLDIER:
    case 0x52: {
        l3d_object *p = param;

        if (p->ValidateFlag != 0) {
            if (!(p->ValidateFlag > 0 && p->ValidateFlag <= MAX_GAME_FLAGS)) {
                _assert("p->ValidateFlag > 0 && p->ValidateFlag <= MAX_GAME_FLAGS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 893);
            }
            if (!game_flags[p->ValidateFlag]) {
                return 0;
            }
        }
        if (p->ValidateCounter != 0) {
            if (!(p->ValidateCounter > 0 && p->ValidateCounter <= MAX_GAME_COUNTERS)) {
                _assert("p->ValidateCounter > 0 && p->ValidateCounter <= MAX_GAME_COUNTERS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 899);
            }
            if (game_counters[p->ValidateCounter] < p->ValidateCount) {
                return 0;
            }
        }
        return 1;
    }

    case L3D_TYPE_TRAIN_PILLAR:
    case L3D_TYPE_TRAIN_REBEL_PILLAR:
    case L3D_TYPE_LANDING_PLATFORM:
    case 0x4b:
    case L3D_TYPE_TECHNOLOGY_ITEM:
    case L3D_TYPE_TORPEDO_TARGET: {
        l3d_obstacle *p = param;

        if (p->ValidateFlag != 0) {
            if (!(p->ValidateFlag > 0 && p->ValidateFlag <= MAX_GAME_FLAGS)) {
                _assert("p->ValidateFlag > 0 && p->ValidateFlag <= MAX_GAME_FLAGS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 916);
            }
            if (!game_flags[p->ValidateFlag]) {
                return 0;
            }
        }
        if (p->ValidateCounter != 0) {
            if (!(p->ValidateCounter > 0 && p->ValidateCounter <= MAX_GAME_COUNTERS)) {
                _assert("p->ValidateCounter > 0 && p->ValidateCounter <= MAX_GAME_COUNTERS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 922);
            }
            if (game_counters[p->ValidateCounter] < p->ValidateCount) {
                return 0;
            }
        }
        return 1;
    }

    case L3D_TYPE_OBJECT_GENERATOR: {
        l3d_objgen *p = param;

        if (p->ValidateFlag != 0) {
            if (!(p->ValidateFlag > 0 && p->ValidateFlag <= MAX_GAME_FLAGS)) {
                _assert("p->ValidateFlag > 0 && p->ValidateFlag <= MAX_GAME_FLAGS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 934);
            }
            if (!game_flags[p->ValidateFlag]) {
                return 0;
            }
        }
        if (p->ValidateCounter != 0) {
            if (!(p->ValidateCounter > 0 && p->ValidateCounter <= MAX_GAME_COUNTERS)) {
                _assert("p->ValidateCounter > 0 && p->ValidateCounter <= MAX_GAME_COUNTERS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 940);
            }
            if (game_counters[p->ValidateCounter] < p->ValidateCount) {
                return 0;
            }
        }
        return 1;
    }

    default:
        return 1;
    }
}

/* Sets game flag Flag to State (0 or 1) and adds Amount to game counter Counter and Amount2 to game
   counter Counter2. A Flag, Counter or Counter2 of 0 stands for none; the others are numbers from 1 to
   128. */
void __cdecl worldobjects_SetFlagAndModCounters(int Flag, int State, int Counter, int Amount, int Counter2,
                                                int Amount2)
{
    if (Flag != 0) {
        if (!(Flag > 0 && Flag <= MAX_GAME_FLAGS)) {
            _assert("(Flag > 0) && (Flag <= MAX_GAME_FLAGS)",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 972);
        }
        if (!(State == 0 || State == 1)) {
            _assert("(State == 0) || (State == 1)",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 973);
        }
        game_flags[Flag] = (byte)State;
    }
    if (Counter != 0) {
        if (!(Counter > 0 && Counter <= MAX_GAME_COUNTERS)) {
            _assert("(Counter > 0) && (Counter <= MAX_GAME_COUNTERS)",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 979);
        }
        game_counters[Counter] += Amount;
    }
    if (Counter2 != 0) {
        if (!(Counter2 > 0 && Counter2 <= MAX_GAME_COUNTERS)) {
            _assert("(Counter2 > 0) && (Counter2 <= MAX_GAME_COUNTERS)",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 985);
        }
        game_counters[Counter2] += Amount2;
    }
}

/* Applies the event of a trigger or of an object generator (sphere is its level record) that an object
   enters or, with enter false, leaves: adds ModAmount to the game counter ModCount and sets the game flag
   SetFlag to SetFlag_to, each unless its number is 0. Nothing happens for a trigger while its game flag
   ValidateFlag is not set or its game counter ValidateCounter is below ValidateCount; a generator's event
   is not held back so. Any other base type does nothing. */
void __cdecl worldobjects_ApplyTriggerEvent(void *sphere, bool enter)
{
    l3d_object *record;
    l3d_objgen *generator;
    l3d_modify *events;
    l3d_modify *param;

    record = sphere;
    switch (record->BaseType) {
    case L3D_TYPE_TRIGGER: {
        l3d_trigger *p = sphere;

        events = p->EnterLeaveEvent;
        if (p->ValidateFlag != 0) {
            if (!(p->ValidateFlag > 0 && p->ValidateFlag <= MAX_GAME_FLAGS)) {
                _assert("p->ValidateFlag > 0 && p->ValidateFlag <= MAX_GAME_FLAGS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 1033);
            }
            if (!game_flags[p->ValidateFlag]) {
                return;
            }
        }
        if (p->ValidateCounter != 0) {
            if (!(p->ValidateCounter > 0 && p->ValidateCounter <= MAX_GAME_COUNTERS)) {
                _assert("p->ValidateCounter > 0 && p->ValidateCounter <= MAX_GAME_COUNTERS",
                        "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 1040);
            }
            if (game_counters[p->ValidateCounter] < p->ValidateCount) {
                return;
            }
        }
        break;
    }
    case L3D_TYPE_OBJECT_GENERATOR:
        generator = sphere;
        events = generator->EnterLeaveEvent;
        break;
    default:
        return;
    }

    if (enter == true) {
        param = &events[0];
    } else {
        param = &events[1];
    }
    if (param->ModCount != 0) {
        if (!(param->ModCount > 0 && param->ModCount <= MAX_GAME_COUNTERS)) {
            _assert("(param->ModCount > 0) && (param->ModCount <= MAX_GAME_COUNTERS)",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 1062);
        }
        game_counters[param->ModCount] += param->ModAmount;
    }
    if (param->SetFlag != 0) {
        if (!(param->SetFlag > 0 && param->SetFlag <= MAX_GAME_FLAGS)) {
            _assert("(param->SetFlag > 0) && (param->SetFlag <= MAX_GAME_FLAGS)",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 1067);
        }
        if (!(param->SetFlag_to == 0 || param->SetFlag_to == 1)) {
            _assert("(param->SetFlag_to == 0) || (param->SetFlag_to == 1)",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\Objects\\WorldObjects.c", 1068);
        }
        game_flags[param->SetFlag] = (byte)param->SetFlag_to;
    }
}
