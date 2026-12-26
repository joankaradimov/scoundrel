#include "rs3d_decls.h"

/* gameloop.c: the running of a level: its set-up, its frame loop and its end, which game_start_part2 calls
   in this order. The loop is in one state at a time (game_loop_state: playing, paused, cut scene, restart
   after a lost life, failed, complete, exit). A pause, a cut scene, the mission's end or the exit is asked
   for by a bit in game_loop_pending, which other modules set too; the handler that game_loop_requests has
   for the bit makes the change when GameLoop_Run next comes to the requests, once a frame, after the input
   is read, and may leave the request pending until the state allows it. The objects are updated and drawn by
   messages to their groups, so the order of the message_Send calls is the order in which the kinds of objects
   take their turn. */

#ifndef GAMELOOP_C_FILE
#define GAMELOOP_C_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\GameLoop.c"
#endif
#ifndef MAX_PLAYERS
#define MAX_PLAYERS 1
#endif
#ifndef MAX_VIEWPORTS
#define MAX_VIEWPORTS 1
#endif
#ifndef MAX_GAME_FLAGS
#define MAX_GAME_FLAGS 128
#endif
#ifndef MAX_GAME_COUNTERS
#define MAX_GAME_COUNTERS 128
#endif
#ifndef NUM_MISSION_TIMERS
#define NUM_MISSION_TIMERS 8
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4
#endif
#ifndef PLAYER_PRIORITY
#define PLAYER_PRIORITY 100
#endif

/* messages */
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4 /* data: DRAW_MSG */
#endif
#ifndef MSG_RESTART
#define MSG_RESTART 12 /* to the player's craft: back to a start */
#endif

/* indexes into group_ids */
#ifndef GROUP_FRIENDLY_FLYERS
#define GROUP_FRIENDLY_FLYERS 0
#endif
#ifndef GROUP_PLAYER
#define GROUP_PLAYER 1
#endif
#ifndef GROUP_ENEMY_FLYERS
#define GROUP_ENEMY_FLYERS 5
#endif
#ifndef GROUP_ENEMY_BUILDINGS
#define GROUP_ENEMY_BUILDINGS 6
#endif
#ifndef GROUP_ENEMY_VEHICLES
#define GROUP_ENEMY_VEHICLES 7
#endif
#ifndef GROUP_FRIENDLY_BUILDINGS
#define GROUP_FRIENDLY_BUILDINGS 8
#endif
#ifndef GROUP_FRIENDLY_VEHICLES
#define GROUP_FRIENDLY_VEHICLES 9
#endif
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10
#endif
#ifndef GROUP_HUD
#define GROUP_HUD 11
#endif
#ifndef GROUP_DRAWN_ONLY
#define GROUP_DRAWN_ONLY 26
#endif
#ifndef GROUP_DLIGHTS
#define GROUP_DLIGHTS 27
#endif
#ifndef GROUP_ENGINE_SOUNDS
#define GROUP_ENGINE_SOUNDS 28
#endif
#ifndef GROUP_SOUNDBOXES
#define GROUP_SOUNDBOXES 30
#endif
#ifndef GROUP_ATTACHED
#define GROUP_ATTACHED 31
#endif

/* game_loop_flags */
#ifndef GAME_LOOP_FREEZE_GAME
#define GAME_LOOP_FREEZE_GAME 0x1
#endif
#ifndef GAME_LOOP_FREEZE_PLAYER
#define GAME_LOOP_FREEZE_PLAYER 0x4
#endif
#ifndef GAME_LOOP_VIEW_CUT_SCENE
#define GAME_LOOP_VIEW_CUT_SCENE 0x8 /* the view is at game_loop_cut_scene_pos */
#endif
#ifndef GAME_LOOP_LEAVE
#define GAME_LOOP_LEAVE 0x40 /* GameLoop_Run returns */
#endif
#ifndef GAME_LOOP_OVERLAYS_OFF
#define GAME_LOOP_OVERLAYS_OFF 0x80
#endif
#ifndef GAME_LOOP_NO_HUD
#define GAME_LOOP_NO_HUD 0x100
#endif
#ifndef GAME_LOOP_RADAR_REVERSED
#define GAME_LOOP_RADAR_REVERSED 0x200
#endif

/* game_loop_pending: bit n stands for request n of game_loop_requests */
#ifndef GAME_LOOP_REQUEST_EXIT
#define GAME_LOOP_REQUEST_EXIT 0x1
#endif
#ifndef GAME_LOOP_REQUEST_PLAYER_DEAD
#define GAME_LOOP_REQUEST_PLAYER_DEAD 0x2
#endif
#ifndef GAME_LOOP_REQUEST_FAIL
#define GAME_LOOP_REQUEST_FAIL 0x4
#endif
#ifndef GAME_LOOP_REQUEST_COMPLETE
#define GAME_LOOP_REQUEST_COMPLETE 0x8
#endif
#ifndef GAME_LOOP_REQUEST_PAUSE
#define GAME_LOOP_REQUEST_PAUSE 0x10
#endif

/* game_loop_request.id */
#ifndef REQUEST_ID_FAIL
#define REQUEST_ID_FAIL 2
#endif
#ifndef REQUEST_ID_COMPLETE
#define REQUEST_ID_COMPLETE 3
#endif
#ifndef REQUEST_ID_END
#define REQUEST_ID_END 0xff /* ends game_loop_requests */
#endif

/* game_loop_phase in the state GAME_LOOP_RESTART */
#ifndef RESTART_PHASE_JINGLE
#define RESTART_PHASE_JINGLE 0 /* the jingle plays */
#endif
#ifndef RESTART_PHASE_CRAFT
#define RESTART_PHASE_CRAFT 1 /* the craft is to be put back */
#endif
#ifndef RESTART_PHASE_RESUME
#define RESTART_PHASE_RESUME 2 /* the game goes on after a second */
#endif

/* game_progress.outcome */
#ifndef OUTCOME_COMPLETE
#define OUTCOME_COMPLETE 1
#endif
#ifndef OUTCOME_FAILED
#define OUTCOME_FAILED 2
#endif
#ifndef OUTCOME_GAME_OVER
#define OUTCOME_GAME_OVER 3
#endif
#ifndef OUTCOME_DEMO_ENDED
#define OUTCOME_DEMO_ENDED 4
#endif

/* current_game */
#ifndef GAME_FLAG_DEMO
#define GAME_FLAG_DEMO 0x20
#endif
#ifndef GAME_FLAG_RECORD_DEMO
#define GAME_FLAG_RECORD_DEMO 0x40 /* a level starts as for a demo, but the player steers: most likely to record one; nothing sets it */
#endif
#ifndef OPTION_OVERLAYS
#define OPTION_OVERLAYS 0x10
#endif
#ifndef OPTION_SHOW_POSITION
#define OPTION_SHOW_POSITION 0x8000000 /* the position of the player's craft as debug text */
#endif
#ifndef CHEAT_CAR
#define CHEAT_CAR 0x2 /* Cheats[0]: the car in the V-wing's place */
#endif
#ifndef CHEAT_UNLIMITED_LIVES
#define CHEAT_UNLIMITED_LIVES 0x400000 /* Cheats[0]: a lost life is given back */
#endif
#ifndef VOICE_VOLUME
#define VOICE_VOLUME 2
#endif
#ifndef LEVEL_TALORAAN
#define LEVEL_TALORAAN 10
#endif
#ifndef LEVEL_BRONZE_BONUS
#define LEVEL_BRONZE_BONUS 16
#endif

#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef CRAFT_VWING
#define CRAFT_VWING 3
#endif
#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
#endif
#ifndef CRAFT_TIE_INTER
#define CRAFT_TIE_INTER 6
#endif
#ifndef CRAFT_NABOO
#define CRAFT_NABOO 8
#endif
#ifndef PLAYER_CRAFT_CRASHING
#define PLAYER_CRAFT_CRASHING 0x8
#endif
#ifndef PLAYER_CRAFT_EXPLODING
#define PLAYER_CRAFT_EXPLODING 0x10
#endif
#ifndef PLAYER_CRAFT_DEAD
#define PLAYER_CRAFT_DEAD 0x20
#endif
#ifndef PLAYER_CRAFT_RESPAWNING
#define PLAYER_CRAFT_RESPAWNING 0x40
#endif

#ifndef CAM_LOOK_AT
#define CAM_LOOK_AT 2
#endif
#ifndef CAMERA_ACTIVE
#define CAMERA_ACTIVE 0x1
#endif

#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22
#endif
#ifndef HAL_MESH_BILLBOARDS
#define HAL_MESH_BILLBOARDS 0x40000000
#endif
#ifndef EFFECT_MESH_FORMAT
#define EFFECT_MESH_FORMAT ((4 << HAL_MESH_DITHER_SHIFT) | 0x8000000)
#endif

#ifndef MAX_VOLUME
#define MAX_VOLUME 127
#endif
#ifndef SND_MUSIC_VOLGROUPS
#define SND_MUSIC_VOLGROUPS 0xfd
#endif
#ifndef SND_FX_VOLGROUPS
#define SND_FX_VOLGROUPS 0xfe
#endif
#ifndef SND_ALL_VOLGROUPS
#define SND_ALL_VOLGROUPS 0xff
#endif
#ifndef JINGLE_GROUP
#define JINGLE_GROUP 29
#endif
#ifndef SONG_JINGLE03
#define SONG_JINGLE03 55 /* "jingle03" in song_names */
#endif

#ifndef BLACK_FRAMES
/* frames drawn black at a level's start, for each camera of a cut scene and when the game goes on after it */
#define BLACK_FRAMES 3
#endif
#ifndef EXIT_TIME
#define EXIT_TIME 1.1f /* seconds from the request to the end of the frame loop */
#endif
#ifndef EXIT_WIPE_TIME
#define EXIT_WIPE_TIME 0.5f /* the last part of them, in which the view is covered */
#endif

/* The picture of a cut scene is 340 of the 480 lines high, with the same width. */
#ifndef SCREEN_LINES
#define SCREEN_LINES 480
#endif
#ifndef CUT_SCENE_LINES
#define CUT_SCENE_LINES 340
#endif
#ifndef GAME_FOV
#define GAME_FOV 65.0f
#endif

/* Sets up the level current_game names, for GameLoop_Run: the message system, the pools and the sounds, the
   state, the flags and the counters of the game loop, the controls and the camera, the world, the player's
   craft with its cockpit, the HUD, the speech, the music and the level's script. A demo, and a
   game with flag 0x40, starts from a fixed random seed. */
void __cdecl GameLoop_InitLevel(void)
{
    l3d_pl_param *pl_param;
    int craft_ids[MAX_PLAYERS];
    camera_viewport *vp;
    camera *cam;
    int i;

    if ((current_game.Flags & GAME_FLAG_DEMO) || (current_game.Flags & GAME_FLAG_RECORD_DEMO)) {
        srand(1);
    }
    message_InitNodes();
    message_InitObjects();
    group_AllocIds();
    object_Init();
    hal_EnableFog(true);
    tex_anim_Init(16);
    tex_anim_ClearPaletteCycles();
    audio_LoadSndFiles();
    anim_Init();
    ai_sys_Init();
    GameEvents_Init();
    particle_Init();
    shadows_InitMaterials();
    hal_SetDitherMode(1);
    TextResource_LoadText("game_TXT");
    Subtitles_Init();
    Subtitles_SetPosition(current_game.Craft != CRAFT_SPEEDER ? 36 : 0, -10);

    game_difficulty = current_game.Difficulty;
    game_level = current_game.Level;
    game_loop_state = GAME_LOOP_PLAYING;
    game_loop_flags = 0;
    game_loop_pending = 0;
    game_loop_black_frames = 0;
    load_save_ResetLevelState();
    load_save_SetLevelUpgrades();
    if (game_level == LEVEL_TALORAAN) {
        game_loop_flags |= GAME_LOOP_RADAR_REVERSED;
    }
    if (current_game.Options[0] & OPTION_OVERLAYS) {
        game_loop_flags &= ~GAME_LOOP_OVERLAYS_OFF;
    } else {
        game_loop_flags |= GAME_LOOP_OVERLAYS_OFF;
    }
    game_loop_paused = false;
    UCHAR_00h_007051f4 = 0;
    game_loop_camera_hold = false;
    game_loop_free_camera = false;
    UCHAR_00h_00704ff6 = 0;
    UCHAR_00h_00705500 = 0;
    UCHAR_00h_00705130 = 0;
    game_loop_frames = 0;
    game_frame_count = game_loop_frames;
    /* flag 0 and counter 0 stand for none */
    memset(&game_counters[1], 0, MAX_GAME_COUNTERS * sizeof(int));
    memset(&game_flags[1], 0, MAX_GAME_FLAGS);

    ResetPlayers();
    controller_InitLevel();
    for (i = 0; i < MAX_PLAYERS; i++) {
        controller_LockButton(i, KEYFN_PAUSE);
        controller_LockButton(i, KEYFN_CAMERA_DROP);
        controller_LockButton(i, KEYFN_CAMERA_CYCLE);
        controller_LockButton(i, KEYFN_FIRE_MODE);
        if (current_game.Craft != CRAFT_YWING) {
            controller_LockButton(i, KEYFN_SPECIAL);
        }
    }
    controller_LockButton(i, KEYFN_33); /* note: behind the loop, so i is MAX_PLAYERS; the parameter is not used */

    camera_ResetViewportRecords();
    camera_Init();
    for (i = 0; i < MAX_VIEWPORTS; i++) {
        vp = &viewports[i];
        cam = &cameras[i][0];
        if (vp->active) {
            cam->flags &= ~CAMERA_ACTIVE;
            cam->target_matrix = &players[i].craft.matrix;
            camera_SetPosHpr(cam, &game_loop_zero_vec, &game_loop_zero_vec);
            cam->type = CAM_LOOK_AT;
        }
    }

    weapons_Init();
    world_LoadLevel(params_GetTilePoolSize());
    world_node_id = message_CreateObject(world_Handler, NULL, OBJ_UMEM_OWN, 100);
    if (world_node_id == NODE_NIL) {
        _assert("world_node_id != NODE_NIL", GAMELOOP_C_FILE, 286);
    }
    for (i = 0; i < MAX_PLAYERS; i++) {
        craft_ids[i] = current_game.Craft;
    }
    GameLoop_ChoosePlayerCraftAssets(craft_ids);
    score_CreateHud();
    SpeechLoadPackage(0, current_game.Volumes[VOICE_VOLUME]);
    audio_InitListener();
    sm_Init();
    sm_LoadLevel();
    sndVolume(122, 1000, SND_FX_VOLGROUPS);

    game_time = 0.0f;
    level_time = 0.0f;
    for (i = 0; i < NUM_MISSION_TIMERS; i++) {
        mission_timers[i] = 0.0f;
    }
    current_level_stats.Time = 0;
    current_level_stats.ShotsFired = 0;
    current_level_stats.ShotsHit = 0;
    current_level_stats.Kills = 0;
    current_level_stats.FriendliesSaved = 0;
    current_level_stats.Bonus = 0;
    score_ResetHud();
    pl_param = l3d_Find("player_StartPosition");
    if (pl_param == NULL) {
        _assert("pl_param != NULL", GAMELOOP_C_FILE, 336);
    }
    level_script_Init();
    sfx_obj_Init();
    if (game_level != LEVEL_TALORAAN) {
        FUN_004cf997(0x1000);
    }
}

/* Plays the level that GameLoop_InitLevel has set up, a frame at a time, and returns once
   GAME_LOOP_LEAVE is set. A frame reads the input, handles the pending requests, runs the state of
   the game loop, updates the objects unless GAME_LOOP_FREEZE_GAME is set, and draws. Its time step is the
   time since the last frame, at most 0.1 seconds, or in a demo the recorded one. */
void __cdecl GameLoop_Run(void)
{
    float update_msg[2]; /* the time step, and a number that is always 0 */
    int i;
    camera_viewport *vp;
    DRAW_MSG draw;
    int unused;
    hal_frame_stats stats;
    float dt;

    update_msg[1] = 0.0f;
    unused = 0; /* note: nothing reads it */
    (void)unused;
    game_loop_black_frames = BLACK_FRAMES;
    if (current_game.Flags & GAME_FLAG_DEMO) {
        controller_LoadDemo(current_game.DemoId);
    }

    while (!(game_loop_flags & GAME_LOOP_LEAVE)) {
        hal_GetFrameStats(&stats);
        dt = stats.elapsed > 0.0f ? stats.elapsed : 1.0f / 30.0f;
        if (dt > 0.1f) {
            dt = 0.1f;
        }
        if (current_game.Flags & GAME_FLAG_DEMO) {
            dt = controller_GetDemoFrameTime(dt);
        }
        frame_time_Begin(dt); /* not in the original */
        update_msg[0] = dt;
        gsys_ReadInput();
        controller_Update(dt);

        /* a request stays pending until its handler has returned nonzero */
        for (i = 0; game_loop_requests[i].id != REQUEST_ID_END; i++) {
            if (game_loop_pending & (1 << game_loop_requests[i].id)) {
                if (game_loop_requests[i].handler(game_loop_requests[i].id, dt)) {
                    game_loop_pending &= ~(1 << game_loop_requests[i].id);
                }
            }
        }

        switch (game_loop_state) {
        case GAME_LOOP_PAUSED:
            GameLoop_UpdatePaused(dt);
            break;
        case GAME_LOOP_EXIT:
            GameLoop_UpdateExit(dt);
            break;
        case GAME_LOOP_RESTART:
            GameLoop_UpdateRestart(dt);
            break;
        case GAME_LOOP_FAILED:
            GameLoop_UpdateFailed(dt);
            break;
        case GAME_LOOP_COMPLETE:
            GameLoop_UpdateComplete(dt);
            break;
        case GAME_LOOP_PLAYING:
            GameLoop_UpdatePlaying(dt);
            break;
        }

        if (!(game_loop_flags & GAME_LOOP_FREEZE_GAME)) {
            game_time += dt;
            level_time += dt;
            for (i = 0; i < NUM_MISSION_TIMERS; i++) {
                mission_timers[i] += dt;
            }
            if (game_loop_state == GAME_LOOP_PLAYING) {
                level_script_CheckComplexObjectives(dt);
            }
            message_Send(group_ids[3], MSG_UPDATE, update_msg);
            message_Send(group_ids[4], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_PLAYER], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_EFFECTS], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_ENEMY_FLYERS], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_FRIENDLY_FLYERS], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_ENEMY_BUILDINGS], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_FRIENDLY_BUILDINGS], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_ENEMY_VEHICLES], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_FRIENDLY_VEHICLES], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_ATTACHED], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_DLIGHTS], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_ENGINE_SOUNDS], MSG_UPDATE, update_msg);
            message_Send(group_ids[GROUP_SOUNDBOXES], MSG_UPDATE, update_msg);
            world_water_Update(dt);
            GameEvents_Update(dt);
        } else {
            world_water_Update(0.0f);
        }
        SpeechUpdate(dt);
        Subtitles_Update(dt);
        message_Send(group_ids[GROUP_HUD], MSG_UPDATE, update_msg);
        camera_HandleInput();
        camera_Update(dt);
        audio_UpdateListener(dt);
        sm_Update(dt);
        l3d_CreateObjectsAtView();
        game_loop_frames++;

        FUN_00573d40();
        hal_BeginFrame();
        camera_ClearViewLists();
        for (i = 0; i < MAX_VIEWPORTS; i++) {
            vp = &viewports[i];
            if (vp->active) {
                draw.view = &vp->view;
                draw.lists[0] = &vp->lists[0];
                draw.lists[1] = &vp->lists[1];
                draw.lists[2] = &vp->lists[2];
                draw.lists[3] = &vp->lists[3];
                draw.clear_rects = &vp->clear_rects;
                vp->clear_rects.num = 0;
                vp->clear_rects.rects = vp->clear_rect_buf;
                obj_common_SetFromMatrix(&draw.camera, &vp->cam->matrix);

                /* the mesh for the sprites, whose places count from the camera's */
                vp->sprite_node.child = NULL;
                vp->sprite_node.parent = NULL;
                vp->sprite_node.prev = NULL;
                vp->sprite_node.next = NULL;
                vp->sprite_node.field_0x14 = 0;
                vp->sprite_node.meshes = &vp->sprite_mesh;
                hal_mtx_SetTranslate(&vp->sprite_node.matrix, draw.camera.pos.x, draw.camera.pos.y,
                                     draw.camera.pos.z);
                vp->sprite_mesh.instance_of = NULL;
                vp->sprite_mesh.prev = NULL;
                vp->sprite_mesh.next = NULL;
                vp->sprite_mesh.format = HAL_MESH_BILLBOARDS | EFFECT_MESH_FORMAT;
                vp->sprite_mesh.lights = NULL;
                vp->sprite_mesh.num_normals = 0;
                vp->sprite_mesh.vertex_num = 0;
                vp->sprite_mesh.list.sprite = NULL;
                hal_InitMesh(&vp->sprite_mesh);
                draw.sprites = &vp->sprite_mesh;

                message_Send(group_ids[3], MSG_DRAW, &draw);
                message_Send(group_ids[4], MSG_DRAW, &draw);
                message_Send(group_ids[GROUP_PLAYER], MSG_DRAW, &draw);
                message_Send(group_ids[GROUP_ENEMY_FLYERS], MSG_DRAW, &draw);
                message_Send(group_ids[GROUP_FRIENDLY_FLYERS], MSG_DRAW, &draw);
                message_Send(group_ids[GROUP_ENEMY_BUILDINGS], MSG_DRAW, &draw);
                message_Send(group_ids[GROUP_FRIENDLY_BUILDINGS], MSG_DRAW, &draw);
                message_Send(group_ids[GROUP_ENEMY_VEHICLES], MSG_DRAW, &draw);
                message_Send(group_ids[GROUP_FRIENDLY_VEHICLES], MSG_DRAW, &draw);
                message_Send(group_ids[GROUP_EFFECTS], MSG_DRAW, &draw);
                message_Send(group_ids[GROUP_DRAWN_ONLY], MSG_DRAW, &draw);
                message_Send(group_ids[GROUP_HUD], MSG_DRAW, &draw);
                if (num_viewports == 1 && world_node_id != NODE_NIL) {
                    message_Send(world_node_id, MSG_DRAW, &draw);
                }
                Subtitles_Draw(&vp->view);

                /* the sprites' node goes to the head of the view's nodes */
                vp->sprite_node.next = vp->view.nodes;
                if (vp->sprite_node.next != NULL) {
                    vp->sprite_node.next->prev = &vp->sprite_node;
                }
                vp->sprite_node.prev = NULL;
                vp->view.nodes = &vp->sprite_node;
            }
        }
        if (!(game_loop_flags & GAME_LOOP_FREEZE_GAME)) {
            tex_anim_Update(dt);
            tex_anim_UpdatePaletteCycles(dt);
        }
        world_water_AnimateTextures(dt);

        if (game_loop_black_frames > 0) {
            /* nothing but the clear color, black */
            hal_SetClearColor(0, 0, 0);
            for (i = 0; i < MAX_VIEWPORTS; i++) {
                vp = &viewports[i];
                if (vp->active) {
                    vp->lists[0] = NULL;
                    vp->lists[1] = NULL;
                    vp->lists[2] = NULL;
                    vp->lists[3] = NULL;
                    vp->clear_rects.num = 0;
                    vp->clear_rects.rects = vp->clear_rect_buf;
                    hal_SetClearRects(NULL);
                    hal_EnableClear(true);
                    vp->view.nodes = NULL;
                    vp->view.back_layers = NULL;
                    vp->view.front_layers = NULL;
                    hal_DrawView(&vp->view);
                }
            }
            game_loop_black_frames--;
        } else {
            hal_SetClearColor(world_clear_color.r, world_clear_color.g, world_clear_color.b);
            camera_DrawViewports();
        }
        game_frame_count++;
        hal_EndFrame();
        hal_RenderFrame();
        UpdateDebugKeys();
        AdjustViewDists(dt);
        SetDetailLevel(-1);
    }
    hal_WaitIdle();
}

/* Ends a level, after GameLoop_Run: puts the time played, in whole seconds, into the level's statistics,
   starts to fade the music out, which audio_FreeSndFiles cuts short by silencing everything, frees what the
   level had loaded and has the level's script count the friendlies saved. */
void __cdecl GameLoop_ExitLevel(void)
{
    current_level_stats.Time = (int)game_time;
    sm_FadeOut(0.8f);
    SpeechDisable();
    SpeechFreePackage();
    Subtitles_Exit();
    weapons_Exit();
    worldobjects_FreeDatFileAssets();
    TextResource_Free();
    message_ExitObjects();
    particle_Exit();
    audio_FreeListener();
    audio_FreeSndFiles();
    tex_anim_Exit();
    object_FreePackages();
    message_ExitNodes();
    l3d_FreeDatFile();
    world_UnloadLevel();
    sm_Exit();
    anim_Exit();
    level_script_CalculateFriendliesSaved();
    ai_sys_FreeAll();
}

/* The state GAME_LOOP_PLAYING: requests the pause when the pause control is pressed, but not while
   the free camera is on, and prints the position of the first player's craft with OPTION_SHOW_POSITION. dt
   is not used. */
void __cdecl GameLoop_UpdatePlaying(float dt)
{
    int player;
    player_info *pl;

    for (player = 0; player < MAX_PLAYERS; player++) {
        pl = &players[player];
        if (pl->active && controller_IsPressed(player, KEYFN_PAUSE) && !game_loop_paused
            && !game_loop_free_camera) {
            game_loop_pending |= GAME_LOOP_REQUEST_PAUSE;
            game_loop_camera_hold = true;
            pl->craft.field_0x294 = 0;
            pl->craft.field_0x298 = 30;
            controller_LockButton(player, KEYFN_FIRE_MAIN);
        }
    }
    if (current_game.Options[0] & OPTION_SHOW_POSITION) {
        pl = &players[0];
        sprintf(game_loop_debug_text, "\nX %.3f Y %.3f Z %.3f\n", pl->craft.matrix.pos[0],
                pl->craft.matrix.pos[1], pl->craft.matrix.pos[2]);
        hal_PrintDebugText(game_loop_debug_text);
    }
}

/* The state GAME_LOOP_FAILED: once SpeechIsIdle says so, sets the outcome to failed and requests the exit,
   one time. dt is not used. */
void __cdecl GameLoop_UpdateFailed(float dt)
{
    if (game_loop_phase == 0 && SpeechIsIdle()) {
        current_progress.outcome = OUTCOME_COMPLETE; /* note: overwritten at once */
        current_progress.outcome = OUTCOME_FAILED;
        game_loop_pending |= GAME_LOOP_REQUEST_EXIT;
        game_loop_phase++;
    }
}

/* The state GAME_LOOP_COMPLETE: once SpeechIsIdle says so, sets the outcome to complete and requests the
   exit, one time. dt is not used. */
void __cdecl GameLoop_UpdateComplete(float dt)
{
    if (game_loop_phase == 0 && SpeechIsIdle()) {
        current_progress.outcome = OUTCOME_COMPLETE;
        game_loop_pending |= GAME_LOOP_REQUEST_EXIT;
        game_loop_phase++;
    }
}

/* The state GAME_LOOP_PAUSED: does nothing. */
void __cdecl GameLoop_UpdatePaused(float dt)
{
}

/* The state GAME_LOOP_EXIT: counts game_loop_timer down by dt, covers the view with black in its last
   EXIT_WIPE_TIME seconds, and has GameLoop_Run return when it has run out. */
void __cdecl GameLoop_UpdateExit(float dt)
{
    hal_rgba color;

    color.r = 0;
    color.g = 0;
    color.b = 0;
    color.a = 255;
    if (game_loop_timer > EXIT_WIPE_TIME && game_loop_timer - dt <= EXIT_WIPE_TIME) {
        score_StartWipe(&color, 1.0f / EXIT_WIPE_TIME);
    }
    game_loop_timer -= dt;
    if (game_loop_timer < 0.0f) {
        game_loop_flags |= GAME_LOOP_LEAVE;
    }
}

/* The state GAME_LOOP_RESTART, after a lost life. The jingle's end (GameLoop_EndJingle), 7 seconds, or 1
   second without a sound system, end the first phase; then the craft of game_loop_dead_player gets
   MSG_RESTART, and a second later the HUD, the level's script, its song and its sound boxes start again,
   the speech is emptied and the game goes on. */
void __cdecl GameLoop_UpdateRestart(float dt)
{
    game_loop_timer += dt;
    if (!sndIsInstalled() && game_loop_phase == RESTART_PHASE_JINGLE && game_loop_timer > 1.0f) {
        game_loop_phase = RESTART_PHASE_CRAFT;
    }
    if (game_loop_phase == RESTART_PHASE_JINGLE && game_loop_timer > 7.0f) {
        game_loop_phase = RESTART_PHASE_CRAFT;
    } else if (game_loop_phase == RESTART_PHASE_CRAFT) {
        message_Send(add_craft_GetPlayerID(game_loop_dead_player), MSG_RESTART, NULL);
        game_loop_timer = 0.0f;
        game_loop_phase = RESTART_PHASE_RESUME;
    } else if (game_loop_phase == RESTART_PHASE_RESUME && game_loop_timer >= 1.0f) {
        score_ResetHud();
        level_script_Restart();
        sm_RestartLevelSong();
        soundboxes_ResetBoxes();
        SpeechDisable();
        SpeechEnable();
        game_loop_state = GAME_LOOP_PLAYING;
    }
}

/* Handles request 0: whatever the state, starts to leave the level (GAME_LOOP_EXIT), with all sounds faded
   out over a second. When that has started already, it only unlocks the fire control. Always returns 1. */
int __cdecl GameLoop_BeginExit(int request, float dt)
{
    int player;

    for (player = 0; player < MAX_PLAYERS; player++) {
        controller_UnlockButton(player, KEYFN_FIRE_MAIN);
    }
    if (game_loop_state != GAME_LOOP_EXIT) {
        game_loop_state = GAME_LOOP_EXIT;
        sndVolume(0, 1000, SND_ALL_VOLGROUPS);
        game_loop_timer = EXIT_TIME;
    }
    return 1;
}

/* Handles request 4: pauses the game while it is being played, and does nothing in another state. The game
   stands still, the HUD goes, the music is lowered, the effects are silenced and the speech pauses.
   Always returns 1. */
int __cdecl GameLoop_BeginPause(int request, float dt)
{
    int player;
    player_info *pl;

    if (game_loop_state == GAME_LOOP_PLAYING) {
        game_loop_state = GAME_LOOP_PAUSED;
        game_loop_flags |= GAME_LOOP_FREEZE_GAME;
        /* whether it is the pause that takes the HUD away, and so its end that brings it back */
        game_loop_pause_set_bit8 = !(game_loop_flags & GAME_LOOP_NO_HUD);
        game_loop_flags |= GAME_LOOP_NO_HUD;
        game_loop_paused = true;
        game_loop_camera_hold = true;
        gsys_StopAllFFEffects();
        sndPauseVolume(50, 500, SND_MUSIC_VOLGROUPS);
        sndPauseVolume(0, 500, SND_FX_VOLGROUPS);
        SpeechPause();
        SpeechSoundsLowered = 0;
        for (player = 0; player < MAX_PLAYERS; player++) {
            pl = &players[player];
            /* note: game_loop_paused was set above, so this is never done; GameLoop_UpdatePlaying has
               done the same when it requested the pause */
            if (pl->active && controller_IsPressed(player, KEYFN_PAUSE) && !game_loop_paused
                && !game_loop_free_camera) {
                pl->craft.field_0x294 = 0;
                pl->craft.field_0x298 = 30;
                controller_LockButton(player, KEYFN_FIRE_MAIN);
            }
        }
    }
    return 1;
}

/* Handles request 5: ends the pause, and does nothing in another state. The HUD comes back only if the pause
   took it away. The fire control is unlocked unless the free camera is on. Always returns 1. */
int __cdecl GameLoop_EndPause(int request, float dt)
{
    int player;
    player_info *pl;

    if (game_loop_state == GAME_LOOP_PAUSED) {
        game_loop_state = GAME_LOOP_PLAYING;
        game_loop_flags &= ~GAME_LOOP_FREEZE_GAME;
        if (game_loop_pause_set_bit8) {
            game_loop_flags &= ~GAME_LOOP_NO_HUD;
        }
        game_loop_paused = false;
        game_loop_camera_hold = false;
        sndPauseVolume(MAX_VOLUME, 500, SND_MUSIC_VOLGROUPS);
        sndPauseVolume(MAX_VOLUME, 500, SND_FX_VOLGROUPS);
        SpeechResume();
        for (player = 0; player < MAX_PLAYERS; player++) {
            pl = &players[player];
            if (pl->active && !game_loop_paused && !game_loop_free_camera) {
                controller_UnlockButton(player, KEYFN_FIRE_MAIN);
            }
            /* note: the program loads player into CL before this call; the function reads no argument */
            FUN_00573d40();
        }
    }
    return 1;
}

/* Handles the requests 3 (the mission is complete), 2 (it has failed) and 1 (the player's craft is
   destroyed) while the game is being played; in another state it returns 0, which leaves the request
   pending, else 1. For request 1 a demo ends; on the first bonus level the mission fails, and no life
   is taken here; on the others a life is lost, and the game is over with the last one or goes on in
   GAME_LOOP_RESTART. */
int __cdecl GameLoop_BeginMissionEnd(int request, float dt)
{
    if (game_loop_state != GAME_LOOP_PLAYING) {
        return 0;
    }
    if (request == REQUEST_ID_COMPLETE) {
        game_loop_state = GAME_LOOP_COMPLETE;
    } else if (request == REQUEST_ID_FAIL) {
        game_loop_state = GAME_LOOP_FAILED;
    } else {
        if (current_game.Flags & GAME_FLAG_DEMO) {
            game_loop_pending |= GAME_LOOP_REQUEST_EXIT;
            current_progress.outcome = OUTCOME_DEMO_ENDED;
            return 1;
        }
        weapons2_RestoreAmmo();
        if (game_level == LEVEL_BRONZE_BONUS) {
            game_loop_pending |= GAME_LOOP_REQUEST_FAIL;
            return 1;
        }
        if (current_game.Cheats[0] & CHEAT_UNLIMITED_LIVES) {
            current_progress.lives[game_loop_dead_player]++;
        }
        current_progress.lives[game_loop_dead_player]--;
        if (current_progress.lives[game_loop_dead_player] == 0) {
            current_progress.outcome = OUTCOME_GAME_OVER;
            game_loop_pending |= GAME_LOOP_REQUEST_EXIT;
        } else {
            sm_PlayJingleSong(JINGLE_GROUP, SONG_JINGLE03, 0, 1);
            game_loop_state = GAME_LOOP_RESTART;
        }
    }
    game_loop_phase = 0;
    game_loop_timer = 0.0f;
    return 1;
}

/* Handles request 8, a jingle's end: in GAME_LOOP_RESTART it fades the music out and goes on to the next
   phase. Always returns 1. */
int __cdecl GameLoop_EndJingle(int request, float dt)
{
    switch (game_loop_state) {
    case GAME_LOOP_RESTART:
        sm_FadeOut(0.75f);
        /* note: whatever the phase is: from RESTART_PHASE_RESUME this leads to 3, which
           GameLoop_UpdateRestart never leaves */
        game_loop_phase++;
        break;
    }
    return 1;
}

/* Handles request 6: starts a cut scene, or its next camera, with the camera record cut_scene_camera_name
   names, or with the tow cable's when the name is cable_cam_name. The picture gets black bars above and
   below, GAME_LOOP_FREEZE_PLAYER is set and the HUD goes. Returns 1, or 0, which leaves the request pending,
   in a state other than playing and cut scene. */
int __cdecl GameLoop_BeginCutScene(int request, float dt)
{
    l3d_camera *cam_rec;
    hal_view *view;
    int border;
    int bottom;

    if (game_loop_state != GAME_LOOP_CUT_SCENE && game_loop_state != GAME_LOOP_PLAYING) {
        return 0;
    }
    if (cut_scene_camera_name == NULL) {
        _assert("cut_scene_camera_name != NULL", GAMELOOP_C_FILE, 1363);
    }
    if (cut_scene_camera_name != cable_cam_name) {
        /* note: not checked, so the level has to have the record */
        cam_rec = l3d_Find(cut_scene_camera_name);
        game_loop_cut_scene_pos = cam_rec->position;
        game_loop_flags |= GAME_LOOP_VIEW_CUT_SCENE;
        l3d_CreateObjectsAtView();
    }
    camera_StartCutScene(0, cut_scene_camera_name);

    view = &viewports[0].view;
    world_SetViewScale((float)SCREEN_LINES / CUT_SCENE_LINES);
    view->fov = GAME_FOV * CUT_SCENE_LINES / SCREEN_LINES;
    view->height = params_GetScreenHeight() * CUT_SCENE_LINES / SCREEN_LINES;
    border = (params_GetScreenHeight() - view->height) / 2;
    bottom = params_GetScreenHeight() - 1 - border;
    hal_SetBorders(0, 0, (ushort)border, params_GetScreenWidth(), (ushort)bottom, 0, 0, 0);
    Subtitles_SetPosition(0, -4);

    game_loop_flags |= GAME_LOOP_FREEZE_PLAYER;
    game_loop_flags |= GAME_LOOP_NO_HUD;
    hud_alpha = 0.0f;
    game_loop_state = GAME_LOOP_CUT_SCENE;
    game_loop_phase = 0;
    game_loop_timer = 0.0f;
    game_loop_black_frames = BLACK_FRAMES;
    FUN_004cf99c();
    object_UncacheObjects(NULL);
    trails_Clear(0);
    return 1;
}

/* Handles request 7: ends a cut scene. A craft that is crashing, exploding or dead costs a life, and with
   the last one the game is over. Where the mission's end, completed or failed, is requested already, that
   comes next, with the cut scene's view. Else the craft is put at a start, the normal view and the HUD come back and
   the game goes on; a craft that is still destroyed or respawning goes through GAME_LOOP_RESTART first, without
   the jingle. Always returns 1. */
int __cdecl GameLoop_EndCutScene(int request, float dt)
{
    hal_view *view;

    if ((players[0].craft.flags & PLAYER_CRAFT_CRASHING) || (players[0].craft.flags & PLAYER_CRAFT_EXPLODING)
        || (players[0].craft.flags & PLAYER_CRAFT_DEAD)) {
        /* note: here CHEAT_UNLIMITED_LIVES does not give the life back */
        current_progress.lives[game_loop_dead_player]--;
        if (current_progress.lives[game_loop_dead_player] == 0) {
            current_progress.outcome = OUTCOME_GAME_OVER;
            game_loop_pending |= GAME_LOOP_REQUEST_EXIT;
            return 1;
        }
    }
    if ((game_loop_pending & GAME_LOOP_REQUEST_FAIL) || (game_loop_pending & GAME_LOOP_REQUEST_COMPLETE)) {
        game_loop_state = (game_loop_pending & GAME_LOOP_REQUEST_FAIL) ? GAME_LOOP_FAILED : GAME_LOOP_COMPLETE;
        game_loop_pending &= ~GAME_LOOP_REQUEST_FAIL;
        game_loop_pending &= ~GAME_LOOP_REQUEST_COMPLETE;
        game_loop_phase = 0;
        game_loop_timer = 0.0f;
        return 1;
    }

    game_loop_flags &= ~GAME_LOOP_VIEW_CUT_SCENE;
    weapons2_Reset();
    trails_Clear(0);
    craft_PlaceAtStart(&players[0].craft, &players[0].craft.common.pos);
    camera_ResetCraft(0);
    view = &viewports[0].view;
    world_SetViewScale(1.0f);
    view->height = params_GetScreenHeight();
    view->fov = GAME_FOV;
    hal_DisableBorders();
    Subtitles_SetPosition(current_game.Craft != CRAFT_SPEEDER ? 36 : 0, -10);
    game_loop_flags &= ~GAME_LOOP_FREEZE_PLAYER;
    game_loop_flags &= ~GAME_LOOP_NO_HUD;
    game_loop_state = GAME_LOOP_PLAYING;
    game_loop_phase = 0;
    game_loop_timer = 0.0f;
    game_loop_black_frames = BLACK_FRAMES;
    FUN_004cf99c();
    object_UncacheObjects(NULL);
    if ((players[0].craft.flags & PLAYER_CRAFT_CRASHING) || (players[0].craft.flags & PLAYER_CRAFT_EXPLODING)
        || (players[0].craft.flags & PLAYER_CRAFT_DEAD) || (players[0].craft.flags & PLAYER_CRAFT_RESPAWNING)) {
        weapons2_RestoreAmmo();
        game_loop_state = GAME_LOOP_RESTART;
        game_loop_phase = RESTART_PHASE_CRAFT;
        game_loop_timer = 0.0f;
        /* so that GameLoop_BeginMissionEnd does not take another life for the same craft */
        game_loop_pending &= ~GAME_LOOP_REQUEST_PLAYER_DEAD;
    }
    return 1;
}

/* Sets game_world_center, at height 0, then for each active player keeps the craft id from craft_ids (one for
   each player), loads the models of the craft and of its cockpit unless they are loaded, and creates the
   objects of both. Where camera_CreateAtstPlayer has created the AT-ST instead, it returns at once. The height
   map has to be loaded. */
void __cdecl GameLoop_ChoosePlayerCraftAssets(int *craft_ids)
{
    float create_param[8]; /* the handlers read the first alone: the player's number */
    char path[80];
    int player;
    player_info *pl;

    game_world_center.x = (world_hmap.max_x - world_hmap.min_x) / 2.0f + world_hmap.min_x;
    game_world_center.y = 0.0f;
    game_world_center.z = (world_hmap.max_z - world_hmap.min_z) / 2.0f + world_hmap.min_z;
    for (player = 0; player < MAX_PLAYERS; player++) {
        pl = &players[player];
        if (pl->active) {
            pl->craft.craft = craft_ids[player];
            if (camera_CreateAtstPlayer(player)) {
                return;
            }
            if (!object_IsLoaded(player_craft_names[pl->craft.craft])) {
                sprintf(path, "%s/%s", pl->craft.craft != CRAFT_TIE_INTER ? "pl_crafts" : "imp_stuff",
                        player_craft_names[pl->craft.craft]);
                if (pl->craft.craft == CRAFT_VWING && (current_game.Cheats[0] & CHEAT_CAR)) {
                    strcpy(path, "pl_crafts/rmobil");
                }
                if (pl->craft.craft == CRAFT_NABOO) {
                    sprintf(path, "%s", player_craft_names[pl->craft.craft]);
                }
                /* note: naboo_color_scale holds what add_craft_CheckKoelschHMT(0) returned, always 0, and so no
                   scale; object_LoadHMTAndHOB does not read bit 0x8000 of the flags */
                object_LoadHMTAndHOB(path, pl->craft.craft == CRAFT_NABOO ? (float *)current_game.naboo_color_scale : NULL,
                                     pl->craft.craft == CRAFT_NABOO ? 0x8001 : 0x1, HAL_MESH_NO_FOG);
            }
            create_param[0] = (float)player;
            message_CreateObject(player_craft_handlers[pl->craft.craft], create_param, OBJ_UMEM_OWN,
                                 PLAYER_PRIORITY);
            if (!object_IsLoaded(cockpit_models[pl->craft.craft])) {
                sprintf(path, "pl_crafts/%s", cockpit_models[pl->craft.craft]);
                if (pl->craft.craft == CRAFT_NABOO) {
                    sprintf(path, "%s", cockpit_models[pl->craft.craft]);
                }
                object_LoadHMTAndHOB(path, NULL, 0x1, HAL_MESH_NO_FOG);
            }
            pl->craft.cockpit_id = message_CreateObject(cockpit_Handler, create_param, OBJ_UMEM_OWN,
                                                        PLAYER_PRIORITY);
        }
    }
}
