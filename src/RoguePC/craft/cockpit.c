#include "rs3d_decls.h"

/* cockpit.c: the cockpit around the player in the cockpit view, an object of its own beside the craft's. Its
   model sways with the stick and jolts at a hit, its lamps blink, and it sets where the cockpit camera sits;
   it is drawn with clip distances of its own for each craft type. The radar and the HUD find their parts in
   its model through the functions here, which speak of the cockpit created last (cockpit_vars). The tilt
   time is a pause after the Y-wing's secondary shot in this view, during which the cockpit is not drawn. */

#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4 /* data: DRAW_MSG */
#endif

#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10 /* an index into group_ids */
#endif

#ifndef HAL_MESH_CACHE
#define HAL_MESH_CACHE 0x8
#endif
#ifndef HAL_MESH_NO_FOG
#define HAL_MESH_NO_FOG 0x10000
#endif
#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif

#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef CRAFT_FALCON
#define CRAFT_FALCON 5
#endif

/* player_craft.flags */
#ifndef PLAYER_CRAFT_ALIVE
#define PLAYER_CRAFT_ALIVE 0x1
#endif
#ifndef PLAYER_CRAFT_HIDDEN
#define PLAYER_CRAFT_HIDDEN 0x100
#endif

#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif

/* current_game.Options: the cockpit view shows the cockpit's model */
#ifndef OPTION_COCKPIT
#define OPTION_COCKPIT 0x20
#endif
#ifndef OPTION_CTRL_REL
#define OPTION_CTRL_REL 0x1 /* current_game.Options: relative control, the menu text's name: the craft turns about its own axes, and KEYFN_ROLL rolls it freely */
#endif

/* The sway of the cockpit's model, in the craft's frame. The limits are products in double
   precision: rounded to a float, the first is another number. */
#ifndef SWAY_STEP
#define SWAY_STEP 0.005f
#endif
#ifndef MAX_SWAY_X
#define MAX_SWAY_X ((double)SWAY_STEP * 5.0)
#endif
#ifndef MAX_SWAY_Y
#define MAX_SWAY_Y ((double)SWAY_STEP * 3.0)
#endif
#ifndef SWAY_RETURN
#define SWAY_RETURN 0.00125f /* what 1/30 second takes off it again */
#endif

/* COCKPIT_VARS.lamp_phase, the second index of cockpit_blink_times */
#ifndef LAMP_OFF
#define LAMP_OFF 0
#endif
#ifndef LAMP_FADE_IN
#define LAMP_FADE_IN 1
#endif
#ifndef LAMP_ON
#define LAMP_ON 2
#endif
#ifndef LAMP_FADE_OUT
#define LAMP_FADE_OUT 3
#endif
#ifndef NUM_LAMP_PHASES
#define NUM_LAMP_PHASES 4
#endif

/* Jolts the cockpit of cv's player for a hit: one step of sway to either side in x and in y, which
   the updates take back while the craft is alive. away points from the hit to the craft: whether it
   points along the craft's dir (a hit from behind) or not decides x, and whether its y has the sign
   of the craft's down.y decides y. amount is not used. */
void __cdecl cockpit_Jolt(player_craft *cv, hal_vec3 *away, float amount)
{
    COCKPIT_VARS *ckpt;
    float dot;

    ckpt = message_GetObject(players[cv->player].craft.cockpit_id)->data;
    if (ckpt == NULL) {
        _assert("ckpt != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\cockpit.c", 173);
    }

    dot = hal_vec_Dot(away, &cv->common.dir);
    if (dot > 0.0f) {
        ckpt->sway[0] -= SWAY_STEP;
    } else {
        ckpt->sway[0] += SWAY_STEP;
    }

    if ((away->y > 0.0f && cv->common.down.y > 0.0f) ||
        (away->y < 0.0f && cv->common.down.y < 0.0f)) {
        ckpt->sway[1] += SWAY_STEP;
    } else {
        ckpt->sway[1] -= SWAY_STEP;
    }
}

/* The message handler of the cockpit object. Returns 1 for every message.
   MSG_NEW (data: the player's number, as a float) allocates the COCKPIT_VARS, creates the model of
   the player's craft and its lamps, and makes this cockpit the one the functions below ask about.
   MSG_DELETE frees the model.
   MSG_UPDATE sways the model with the stick, sets the offset of the cockpit camera, places the model
   on the craft and blinks the lamps.
   MSG_DRAW puts the model into the third draw list, where the cockpit is to be seen: in the cockpit
   view, with the option on and the craft not hidden, and not while the tilt time runs or a living
   craft aims bombs it still has. It also chooses the clip distances for that list. */
int __cdecl cockpit_Handler(message_obj *obj, ushort msg, void *data)
{
    COCKPIT_VARS *cv = obj->data;
    float *player = data;
    float *dt = data;
    DRAW_MSG *draw;
    camera *cam;
    hal_matrix mtx;
    hal_matrix scale_mtx;
    hal_vec3 offset;
    hal_vec3 point;
    hal_vec3 offset_world;
    float scale;
    float sway_step;
    float frames; /* how many thirtieths of a second the step is */

    switch (msg) {
    case MSG_NEW:
        cv = gsys_malloc(sizeof(COCKPIT_VARS), 0);
        obj->data = cv;
        if (cv == NULL) {
            _assert("cv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\cockpit.c", 378);
        }
        cv->player = (int)*player;
        cv->cockpit_inst =
            object_CreateInstance(cockpit_models[add_craft_GetPlayerCraft(cv->player)]);
        if (cv->cockpit_inst == NULL) {
            _assert("cv->cockpit_inst != NULL",
                    "D:\\Scoundrel\\Code\\RoguePC\\src\\craft\\cockpit.c", 384);
        }
        hal_mtx_SetIdentity(&cv->cockpit_inst->parts[0].matrix);
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        object_SetMeshFormat(cv->cockpit_inst, NULL, HAL_MESH_NO_FOG | HAL_MESH_CACHE, 0);
        cv->sway[0] = 0.0f;
        cv->sway[1] = 0.0f;
        cv->sway[2] = 0.0f;
        cv->tilt_time = 0.0f;
        cockpit_tilt_time = cv->tilt_time;
        cockpit_vars = cv;
        hal_mtx_SetIdentity(&cv->cockpit_inst->parts[0].matrix);
        cockpit_InitLamps(cv, (uchar)add_craft_GetPlayerCraft(cv->player));
        break;

    case MSG_DELETE:
        object_FreeInstance(cv->cockpit_inst);
        break;

    case MSG_UPDATE:
        cockpit_tilt_time = cv->tilt_time;
        scale = cockpit_scales[add_craft_GetPlayerCraft(cv->player)];
        rsmath_ScaleVec(&offset, scale,
                        &cockpit_view_offsets[add_craft_GetPlayerCraft(cv->player)]);
        mtx = players[cv->player].craft.matrix;

        switch (add_craft_GetPlayerCraft(cv->player)) {
        case CRAFT_YWING:
            break;
        case CRAFT_FALCON:
            /* its cockpit is off the craft's middle */
            point.x = offset.x;
            point.y = 0.0f;
            point.z = 0.0f;
            hal_mtx_TransformPoint(&mtx, &point, &offset_world);
            mtx.pos[0] = offset_world.x;
            mtx.pos[1] = offset_world.y;
            mtx.pos[2] = offset_world.z;
            break;
        }

        /* the original moves the cockpit by whole steps in each frame, there and back, however short that is */
        frames = frame_time_Frames(*dt);
        sway_step = -SWAY_STEP * frames;
        if (players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE) {
            if (controller_IsPressed(cv->player, KEYFN_ROLL) &&
                !(current_game.Options[cv->player] & OPTION_CTRL_REL)) {
                sway_step *= 1.3f;
            }
            if ((!controller_IsPressed(cv->player, KEYFN_ROLL) ||
                 (!(current_game.Options[cv->player] & OPTION_CTRL_REL) && !game_loop_free_camera)) &&
                !controller_IsPressed(cv->player, KEYFN_CAMERA_ROTATE) &&
                fabs(axis_values[cv->player][AXISFN_TURN]) > 0.1f) {
                if (fabs(cv->sway[0]) < MAX_SWAY_X) {
                    cv->sway[0] = axis_values[cv->player][AXISFN_TURN] * sway_step + cv->sway[0];
                    if (fabs(cv->sway[0]) > MAX_SWAY_X) {
                        cv->sway[0] = cv->sway[0] > 0.0f ? (float)MAX_SWAY_X : (float)-MAX_SWAY_X;
                    }
                }
                /* note: the test above is of axis 1 alone, so axis 0 by itself does not sway y */
                cv->sway[1] = axis_values[cv->player][AXISFN_PITCH] * SWAY_STEP * frames + cv->sway[1];
                if (fabs(cv->sway[1]) > MAX_SWAY_Y) {
                    cv->sway[1] = cv->sway[1] > 0.0f ? (float)MAX_SWAY_Y : (float)-MAX_SWAY_Y;
                }
            }
            cv->sway[2] = axis_values[cv->player][AXISFN_PITCH] * SWAY_STEP;

            if (cv->sway[0] > 0.0f) {
                cv->sway[0] -= SWAY_RETURN * frames;
                if (cv->sway[0] < 0.0f) {
                    cv->sway[0] = 0.0f;
                }
            } else {
                cv->sway[0] += SWAY_RETURN * frames;
                if (cv->sway[0] > 0.0f) {
                    cv->sway[0] = 0.0f;
                }
            }
            if (cv->sway[1] > 0.0f) {
                cv->sway[1] -= SWAY_RETURN * frames;
                if (cv->sway[1] < 0.0f) {
                    cv->sway[1] = 0.0f;
                }
            } else {
                cv->sway[1] += SWAY_RETURN * frames;
                if (cv->sway[1] > 0.0f) {
                    cv->sway[1] = 0.0f;
                }
            }

            cv->tilt_time -= *dt;
            if (cv->tilt_time < 0.0f) {
                cv->tilt_time = 0.0f;
            }
            cockpit_tilt_time = cv->tilt_time;
        } else {
            cv->tilt_time = 0.0f;
            cockpit_tilt_time = cv->tilt_time;
        }

        if (viewports[cv->player].cam->mode == CAMERA_MODE_COCKPIT) {
            cam = viewports[cv->player].cam;
        } else {
            cam = &cameras[cv->player][0];
        }
        cam->offset.x = offset.x;
        cam->offset.y = -offset.y + cam->base_offset.y;
        cam->offset.z = -offset.z + cam->base_offset.z;

        offset.x = cv->sway[0];
        offset.y = cv->sway[1];
        offset.z = cv->sway[2];
        hal_mtx_TransformPoint(&mtx, &offset, &point);
        hal_mtx_SetScale(&scale_mtx, scale, scale, scale);
        hal_mtx_Multiply(&mtx, &scale_mtx, &mtx);
        mtx.pos[0] = point.x;
        mtx.pos[1] = point.y;
        mtx.pos[2] = point.z;
        cv->cockpit_inst->parts[0].matrix = mtx;

        cockpit_UpdateLamps(cv, (uchar)add_craft_GetPlayerCraft(cv->player), *dt);
        break;

    case MSG_DRAW:
        draw = data;
        if (viewports[cv->player].cam->mode == CAMERA_MODE_COCKPIT &&
            (current_game.Options[cv->player] & OPTION_COCKPIT) &&
            !(players[cv->player].craft.flags & PLAYER_CRAFT_HIDDEN) && cv->tilt_time == 0.0f &&
            (!weapons2_IsGroundAimActive() || weapons2_GetAmmo() == 0 ||
             !(players[cv->player].craft.flags & PLAYER_CRAFT_ALIVE))) {
            cockpit_far_clip = cockpit_far_clips[add_craft_GetPlayerCraft(cv->player)];
            cockpit_near_clip = cockpit_near_clips[add_craft_GetPlayerCraft(cv->player)];
            cv->cockpit_inst->parts[0].next = *draw->lists[2];
            if (cv->cockpit_inst->parts[0].next != NULL) {
                cv->cockpit_inst->parts[0].next->prev = &cv->cockpit_inst->parts[0];
            }
            *draw->lists[2] = &cv->cockpit_inst->parts[0];
        }
        break;
    }
    return 1;
}

/* Sets up the lamps of the craft type's list whose nodes the cockpit's model has, each at the start
   of its dark phase. The model has to be the one of cockpit_vars. */
void __cdecl cockpit_InitLamps(COCKPIT_VARS *cv, uchar craft_type)
{
    uchar entry;
    hob_snode *snode;

    if (cockpit_lamps[craft_type] != NULL) {
        cv->num_lamps = 0;
        for (entry = 0; cockpit_lamps[craft_type][entry].name != NULL; entry++) {
            snode = cockpit_FindSNode(cockpit_lamps[craft_type][entry].name);
            if (snode != NULL) {
                score_InitGaugeFace(&cv->lamp[cv->num_lamps], snode, 1);
                /* note: the blink is that of the list's entry num_lamps, not of this one: behind a
                   lamp the model lacks, the two differ. cockpit_UpdateLamps does the same. */
                cv->lamp_timer[cv->num_lamps] =
                    cockpit_blink_times[cockpit_lamps[craft_type][cv->num_lamps].blink][LAMP_OFF];
                cv->lamp_phase[cv->num_lamps] = LAMP_OFF;
                cv->num_lamps++;
            }
        }
    }
}

/* Blinks the lamps: takes dt seconds off each one's phase, goes on to the next phase where it is
   over, and gives the lamp's face the color that the last letter of its name stands for (r is red,
   g yellow, w white), with the alpha of the phase. A lamp in its dark phase is hidden. */
void __cdecl cockpit_UpdateLamps(COCKPIT_VARS *cv, uchar craft_type, float dt)
{
    uchar lamp;
    uchar alpha;
    float phase_left;
    hal_rgba *color;

    if (cockpit_lamps[craft_type] != NULL) {
        for (lamp = 0; lamp < cv->num_lamps; lamp++) {
            cv->lamp_timer[lamp] -= dt;
            if (cv->lamp_timer[lamp] <= 0.0f) {
                cv->lamp_phase[lamp] = (cv->lamp_phase[lamp] + 1) & (NUM_LAMP_PHASES - 1);
                cv->lamp_timer[lamp] =
                    cockpit_blink_times[cockpit_lamps[craft_type][lamp].blink][cv->lamp_phase[lamp]];
            }
            phase_left =
                cv->lamp_timer[lamp] /
                cockpit_blink_times[cockpit_lamps[craft_type][lamp].blink][cv->lamp_phase[lamp]];

            switch (cv->lamp_phase[lamp]) {
            case LAMP_OFF:
                alpha = 0;
                break;
            case LAMP_FADE_IN:
                alpha = (uchar)(int)((1.0f - phase_left) * 255.0f);
                break;
            case LAMP_ON:
                alpha = 255;
                break;
            case LAMP_FADE_OUT:
                alpha = (uchar)(int)(phase_left * 255.0f);
                break;
            }

            switch (cockpit_lamps[craft_type][lamp].name[5]) {
            case 'r':
                color = &cockpit_lamp_color_r;
                break;
            case 'g':
                color = &cockpit_lamp_color_g;
                break;
            case 'w':
                color = &cockpit_lamp_color_w;
                break;
            }
            /* note: another phase would leave alpha unset, and a name that ends in another letter color;
               the phase is 0 to 3, and all the names in cockpit_lamps end in one of the three */
            color->a = alpha;

            if (cv->lamp_phase[lamp] == LAMP_OFF) {
                score_SetFaceMaterial(&cv->lamp[lamp], HAL_MATERR, color);
            } else {
                score_SetFaceMaterial(&cv->lamp[lamp], particle_mats[18], color);
            }
        }
    }
}

/* Finds the named mesh, a name of up to 6 characters, of the cockpit's model; returns its entry, or
   NULL. There has to be a cockpit. */
hob_snode * __cdecl cockpit_FindSNode(char *name)
{
    return object_FindSNode(cockpit_vars->cockpit_inst, name);
}

/* Copies the matrix of the cockpit's model, as the last update placed it, to out. There has to be a
   cockpit. */
void __cdecl cockpit_GetMatrix(hal_matrix *out)
{
    *out = cockpit_vars->cockpit_inst->parts[0].matrix;
}

/* Stores the clip distances to draw the cockpit with: those of the craft the cockpit was last drawn
   for. */
void __cdecl cockpit_GetClipPlanes(float *near_clip, float *far_clip)
{
    *near_clip = cockpit_near_clip;
    *far_clip = cockpit_far_clip;
}

/* Moves pos by offset, which is in the frame of the craft cv: x along down x dir, y along down and
   z along dir. */
void __cdecl cockpit_AddLocalOffset(hal_vec3 *pos, hal_vec3 *offset, player_craft *cv)
{
    hal_vec3 right;

    hal_vec_Cross(&right, &cv->common.down, &cv->common.dir);
    pos->x += right.x * offset->x + cv->common.down.x * offset->y + cv->common.dir.x * offset->z;
    pos->y += right.y * offset->x + cv->common.down.y * offset->y + cv->common.dir.y * offset->z;
    pos->z += right.z * offset->x + cv->common.down.z * offset->y + cv->common.dir.z * offset->z;
}

/* Returns the tilt time, in seconds: the Y-wing's weapons start it when a secondary shot is fired in
   the cockpit view, the cockpit's updates run it down to 0.0, and the cockpit is not drawn before
   that. */
float __cdecl cockpit_GetTiltTime(void)
{
    return cockpit_tilt_time;
}
