#include "rs3d_decls.h"

/* camera.c: the cameras of a level and the viewport they are seen through. The viewport has 16 cameras for
   the player's craft (cameras), set up from the craft type's table in craft_camera_tables, and four special
   ones (special_cameras): for the blend from one camera to another, the craft's crash or explosion, the cut
   scenes and the tow cable. A camera's type says how it moves and aims (CAM_ constants), its mode which view
   it gives: from the cockpit, locked to the craft, rolling after it, on an orbit, or none of these.
   GameLoop_Run has the player's camera controls read and the cameras moved in each frame, and the viewport
   drawn. The functions take a viewport's number, but there is only viewport 0 (MAX_VIEWPORTS is 1). The
   debug free camera is still here, but nothing switches it on. */

#ifndef CAMERA_C_FILE
#define CAMERA_C_FILE "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\camera.c"
#endif
#ifndef MAX_VIEWPORTS
#define MAX_VIEWPORTS 1
#endif
#ifndef RS_ABSLE
#define RS_ABSLE(a, b) (fabs(a) <= (b)) /* the macro of the asserts' text */
#endif
#ifndef DEG_PER_RAD
#define DEG_PER_RAD 57.29578f
#endif
#ifndef PI
#define PI 3.1415927f
#endif
#ifndef SWITCH_STEP
#define SWITCH_STEP (1.0f / 30.0f) /* seconds: the one update a camera gets when it is selected */
#endif
#ifndef LEVEL_TALORAAN
#define LEVEL_TALORAAN 10 /* game_level */
#endif
#ifndef NODE_NIL
#define NODE_NIL 0xffff
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3 /* data: the time step in seconds, a float */
#endif
#ifndef CARDINAL_AXIS_X
#define CARDINAL_AXIS_X 0
#endif
#ifndef CARDINAL_AXIS_Y
#define CARDINAL_AXIS_Y 1
#endif

#ifndef CAM_FIXED
#define CAM_FIXED 0 /* camera.type: at its own position and angles */
#endif
#ifndef CAM_ATTACHED
#define CAM_ATTACHED 1 /* sits on src_matrix, at its offset */
#endif
#ifndef CAM_LOOK_AT
#define CAM_LOOK_AT 2 /* at its own position, moved by its offset; looks at its target, in mode 2 with a target_hpr as the target does */
#endif
#ifndef CAM_CHASE
#define CAM_CHASE 3 /* flies after src_matrix's offset point; looks as CAM_LOOK_AT does */
#endif
#ifndef CAM_HAND_OFF
#define CAM_HAND_OFF 4 /* blends from the camera src to the camera dst */
#endif

#ifndef CAMERA_MODE_COCKPIT
#define CAMERA_MODE_COCKPIT 3
#endif
#ifndef CAMERA_MODE_ORBIT
#define CAMERA_MODE_ORBIT 4
#endif

#ifndef CAMERA_ACTIVE
#define CAMERA_ACTIVE 0x1 /* camera.flags: camera_UpdateCameras updates it while the game runs, current or not */
#endif
#ifndef CAMERA_ORBIT_IN_FRAME
#define CAMERA_ORBIT_IN_FRAME 0x4 /* the orbit's pan and tilt are in the target's frame, not the world's */
#endif
#ifndef CAMERA_STAY_NEAR
#define CAMERA_STAY_NEAR 0x8 /* within 2.5 of the target point, not looking against the target */
#endif
#ifndef CAMERA_SPECIAL
#define CAMERA_SPECIAL 0x10 /* one of a viewport's special cameras */
#endif
#ifndef CAMERA_CUT_SCENE
#define CAMERA_CUT_SCENE 0x20 /* ends when its timer has run out */
#endif
#ifndef CAMERA_HEADING_ONLY
#define CAMERA_HEADING_ONLY 0x200 /* CAM_ATTACHED takes src_matrix's heading, without its pitch and roll */
#endif
#ifndef CAMERA_NO_SNAP
#define CAMERA_NO_SNAP 0x400 /* in mode 0: does not jump to a target 8.75 or more away */
#endif
#ifndef CAMERA_FIXED_LOOK
#define CAMERA_FIXED_LOOK 0x800 /* CAM_ATTACHED looks along its own pan and tilt in the target's frame, not at the target; no look controls */
#endif
#ifndef CAMERA_MODE_FIXED
#define CAMERA_MODE_FIXED 0
#endif

#ifndef MAX_CAMERAS
#define MAX_CAMERAS 16 /* cameras of a viewport in cameras */
#endif
#ifndef MAX_SPECIAL_CAMERAS
#define MAX_SPECIAL_CAMERAS 4 /* cameras of a viewport in special_cameras */
#endif
#ifndef SPECIAL_CAMERA_CABLE
#define SPECIAL_CAMERA_CABLE 3 /* number of the special camera that camera_StartCableCam sets up */
#endif
#ifndef GROUP_HIT_TARGETS
#define GROUP_HIT_TARGETS 14 /* index into group_ids */
#endif

/* camera.mode */
#ifndef CAMERA_MODE_ROLL
#define CAMERA_MODE_ROLL 1 /* looks at the target point and rolls after the target */
#endif
#ifndef CAMERA_MODE_LOCKED
#define CAMERA_MODE_LOCKED 2 /* has the rotation of the target */
#endif

/* camera.flags */
#ifndef CAMERA_NO_ROLL
#define CAMERA_NO_ROLL 0x2 /* camera_UpdateOrientation sets its roll to 0 */
#endif
#ifndef CAMERA_KEEP_SIGHT
#define CAMERA_KEEP_SIGHT 0x40 /* camera_KeepLineOfSight moves it when its target is hidden */
#endif
#ifndef CAMERA_FREE
#define CAMERA_FREE 0x80 /* the debug free camera may steer it */
#endif

#ifndef OPTION_LEVEL_CAMERAS
#define OPTION_LEVEL_CAMERAS 0x40 /* current_game.Options: cameras numbered 0 to 4, which all the special ones are too, do not roll, but for a cockpit's */
#endif
#ifndef OPTION_CTRL_REL
#define OPTION_CTRL_REL 0x1 /* current_game.Options: relative control, the menu text's name: the craft turns about its own axes, and KEYFN_ROLL rolls it freely */
#endif
#ifndef OPTION_CRAFT_ROLLS
#define OPTION_CRAFT_ROLLS 0x2000000 /* current_game.Options: craft_InitVars sets it for all but the V-wing and the speeder */
#endif
#ifndef PLAYER_CRAFT_OUT_OF_BOUNDS
#define PLAYER_CRAFT_OUT_OF_BOUNDS 0x2 /* craft_KeepInBounds: outside the area it may fly in */
#endif

#ifndef CAMERA_DROPPED
#define CAMERA_DROPPED 13 /* number of the camera that KEYFN_CAMERA_DROP leaves where the craft is */
#endif
#ifndef CAMERA_COCKPIT_LEFT
#define CAMERA_COCKPIT_LEFT 14 /* number of the cockpit camera turned fully left */
#endif
#ifndef CAMERA_COCKPIT_RIGHT
#define CAMERA_COCKPIT_RIGHT 15 /* and fully right */
#endif
#ifndef HAND_OFF_TIME
#define HAND_OFF_TIME 0.75f /* seconds */
#endif
#ifndef LOOK_AXIS_SPEED
#define LOOK_AXIS_SPEED 90.0f /* degrees per second at a full axis */
#endif
#ifndef LOOK_KEY_SPEED
#define LOOK_KEY_SPEED 45.0f /* degrees per second */
#endif
#ifndef LOOK_RETURN_SPEED
#define LOOK_RETURN_SPEED 90.0f /* degrees per second */
#endif
#ifndef CRAFT_XWING
#define CRAFT_XWING 0
#endif
#ifndef CRAFT_YWING
#define CRAFT_YWING 1
#endif
#ifndef CRAFT_NABOO
#define CRAFT_NABOO 8
#endif
#ifndef PLAYER_CRAFT_ALIVE
#define PLAYER_CRAFT_ALIVE 0x1
#endif
#ifndef GAME_LOOP_NO_HUD
#define GAME_LOOP_NO_HUD 0x100
#endif
#ifndef OPTION_LOOK_RECENTERS
#define OPTION_LOOK_RECENTERS 0x200 /* current_game.Options: the look returns to the front in the cockpit view too */
#endif
#ifndef CHEAT_PLAY_ATST
#define CHEAT_PLAY_ATST 0x8000 /* current_game.Cheats[0]: the player walks in an AT-ST */
#endif
#ifndef LEVEL_CALAMARI
#define LEVEL_CALAMARI 15
#endif
#ifndef LEVEL_SILVER_BONUS
#define LEVEL_SILVER_BONUS 17
#endif
#ifndef LIGHT_AMBIENT
#define LIGHT_AMBIENT 0
#endif
#ifndef OBJ_UMEM_LARGE
#define OBJ_UMEM_LARGE 0x2
#endif
#ifndef OBJ_UMEM_OWN
#define OBJ_UMEM_OWN 0x4
#endif
#ifndef PLAYER_PRIORITY
#define PLAYER_PRIORITY 100 /* of the objects that stand for the player */
#endif

/* The counts the asserts of this file name. */
#ifndef MAX_PLAYER_CRAFTS
#define MAX_PLAYER_CRAFTS 9
#endif

/* The numbers of a viewport's special cameras; 0 is the one for hand-offs. */
#ifndef SPECIAL_CAMERA_CRASH
#define SPECIAL_CAMERA_CRASH 1
#endif
#ifndef SPECIAL_CAMERA_CUT_SCENE
#define SPECIAL_CAMERA_CUT_SCENE 2
#endif

#ifndef CRAFT_VWING
#define CRAFT_VWING 3
#endif
#ifndef CRAFT_SPEEDER
#define CRAFT_SPEEDER 4
#endif

/* game_level */
#ifndef LEVEL_KILE
#define LEVEL_KILE 7
#endif

/* game_loop_pending: the bits of requests 6 and 7, which GameLoop_BeginCutScene and
   GameLoop_EndCutScene handle. */
#ifndef GAME_LOOP_REQUEST_CUT_SCENE
#define GAME_LOOP_REQUEST_CUT_SCENE 0x40
#endif
#ifndef GAME_LOOP_REQUEST_END_CUT_SCENE
#define GAME_LOOP_REQUEST_END_CUT_SCENE 0x80
#endif

/* BaseType of the level records that camera_NextCutScene tells apart. */
#ifndef L3D_TYPE_PLAYER_START
#define L3D_TYPE_PLAYER_START 1
#endif
#ifndef L3D_TYPE_RESTART_POINT
#define L3D_TYPE_RESTART_POINT 2
#endif
#ifndef L3D_TYPE_CAMERA
#define L3D_TYPE_CAMERA 0x26
#endif

/* A random number from -range up to, but not including, range. */
#ifndef RANDOM_SPREAD
#define RANDOM_SPREAD(range) (((float)(rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

/* A random number from 0 to range. */
#ifndef RANDOM_UP_TO
#define RANDOM_UP_TO(range) fabs(((float)(rand() & 0x7f) - 64.0f) / (64.0f / (range)))
#endif

/* Blends viewport v from the camera src to dst: its special camera 0 becomes the current camera, a CAM_HAND_OFF
   that stays at src for delay seconds and then moves to dst in duration seconds. dst starts from src's matrix and
   position, at its base speed, and both are made active. target_matrix, which may be NULL, is only stored in the
   hand-off camera. Neither src nor dst may be a hand-off itself; nothing happens where they are the same. */
void __cdecl camera_HandOff(int v, camera *src, camera *dst, hal_matrix *target_matrix, float duration, float delay)
{
    camera *cam;

    if (src == dst)
        return;
    if (!((0 <= v) && (v < MAX_VIEWPORTS) && src != NULL && dst != NULL))
        _assert("(0 <= v) && (v < MAX_VIEWPORTS) && src != NULL && dst != NULL", CAMERA_C_FILE, 1094);
    if (!((src->type != CAM_HAND_OFF) && (dst->type != CAM_HAND_OFF)))
        _assert("(src->type != CAM_HAND_OFF) && (dst->type != CAM_HAND_OFF)", CAMERA_C_FILE, 1098);
    cam = &special_cameras[v][0];
    cam->flags |= CAMERA_ACTIVE;
    cam->type = CAM_HAND_OFF;
    cam->src = src;
    cam->dst = dst;
    cam->elapsed = 0.0f;
    cam->duration = duration;
    cam->delay = delay;
    cam->target_matrix = target_matrix;
    /* note: both branches store viewports[v].cam, and the end of the function stores it again */
    if (num_viewports == 1) {
        main_viewport->cam = cam;
        viewports[v].cam = cam;
    } else {
        viewports[v].cam = cam;
    }
    cam->matrix = src->matrix;
    cam->pos = src->pos;
    cam->hpr = src->hpr;
    src->flags |= CAMERA_ACTIVE;
    dst->flags |= CAMERA_ACTIVE;
    dst->matrix = src->matrix;
    dst->pos.x = dst->matrix.pos[0];
    dst->pos.y = dst->matrix.pos[1];
    dst->pos.z = dst->matrix.pos[2];
    dst->speed = dst->base_speed;
    dst->max_speed = dst->base_speed;
    viewports[v].cam = cam;
    audio_ResetListener();
}

/* Makes cam the current camera, of main_viewport while there is one viewport and else of the viewport cam belongs
   to, and gives view the inverse of cam's matrix. */
void __cdecl camera_SetView(hal_view *view, camera *cam)
{
    if (!(cam != NULL))
        _assert("cam != NULL", CAMERA_C_FILE, 1177);
    if (num_viewports == 1)
        main_viewport->cam = cam;
    else
        viewports[cam->viewport].cam = cam;
    hal_mtx_Invert(&view->matrix, &cam->matrix);
}

/* Places the camera at pos with the angles hpr (heading, pitch and roll in degrees): stores both and the matrix
   they make. */
void __cdecl camera_SetPosHpr(camera *cam, hal_vec3 *pos, hal_vec3 *hpr)
{
    if (!(cam != NULL && pos != NULL && hpr != NULL))
        _assert("cam != NULL && pos != NULL && hpr != NULL", CAMERA_C_FILE, 1197);
    rsmath_ComposeMatrix(&cam->matrix, pos, hpr);
    cam->pos = *pos;
    cam->hpr = *hpr;
}

/* Stores in hpr the heading (x) and pitch (y), in degrees, that look from eye's position at target's, and roll (z),
   which lies within 180 degrees either way. The orientations of the two matrices are not read. Where the two are no
   more than 0.0001 apart, only the roll is stored. */
void __cdecl camera_LookAt(hal_matrix *eye, hal_matrix *target, hal_vec3 *hpr, float roll)
{
    hal_vec3 dir;
    float dir_len;

    if (!(eye != NULL))
        _assert("eye != NULL", CAMERA_C_FILE, 1210);
    if (!(target != NULL))
        _assert("target != NULL", CAMERA_C_FILE, 1211);
    if (!(hpr != NULL))
        _assert("hpr != NULL", CAMERA_C_FILE, 1212);
    if (!(RS_ABSLE(roll, 180)))
        _assert("RS_ABSLE(roll,180)", CAMERA_C_FILE, 1213);
    dir.x = target->pos[0] - eye->pos[0];
    dir.y = target->pos[1] - eye->pos[1];
    dir.z = target->pos[2] - eye->pos[2];
    dir_len = hal_vec_Length(&dir);
    hpr->z = roll;
    if (dir_len > 0.0001f) {
        dir.x = 1.0f / dir_len * dir.x;
        dir.y = 1.0f / dir_len * dir.y;
        dir.z = 1.0f / dir_len * dir.z;
        hpr->y = hal_Asin(dir.y) * DEG_PER_RAD;          /* pitch, radians to degrees */
        hpr->x = hal_Atan2(-dir.x, dir.z) * DEG_PER_RAD; /* heading */
    }
}

/* camera_LookAt for two points: stores in hpr the heading, pitch and roll, in degrees, that look from eye at
   target. Where the two are no more than 0.0001 apart, hpr stays as it was, the roll too. */
void __cdecl camera_LookAtPoint(hal_vec3 *eye, hal_vec3 *target, hal_vec3 *hpr, float roll)
{
    hal_vec3 dir;
    float dir_len;

    if (!(eye != NULL))
        _assert("eye != NULL", CAMERA_C_FILE, 1241);
    if (!(target != NULL))
        _assert("target != NULL", CAMERA_C_FILE, 1242);
    if (!(hpr != NULL))
        _assert("hpr != NULL", CAMERA_C_FILE, 1243);
    if (!(RS_ABSLE(roll, 180)))
        _assert("RS_ABSLE(roll,180)", CAMERA_C_FILE, 1244);
    dir.x = target->x - eye->x;
    dir.y = target->y - eye->y;
    dir.z = target->z - eye->z;
    if ((dir_len = hal_vec_Length(&dir)) > 0.0001f) {
        dir.x = 1.0f / dir_len * dir.x;
        dir.y = 1.0f / dir_len * dir.y;
        dir.z = 1.0f / dir_len * dir.z;
        hpr->y = hal_Asin(dir.y) * DEG_PER_RAD;
        /* note: unlike camera_LookAt, the roll is stored only here, when the two points are apart */
        hpr->z = roll;
        hpr->x = hal_Atan2(-dir.x, dir.z) * DEG_PER_RAD;
    }
}

/* Makes cameras[v][num] the current camera of viewport v at once, without a blend. The old camera, and with a hand-
   off its two ends, lose their target group and are no longer active, but for the new camera where it is one of the
   two ends: that one is active again. With copy the new one starts from the old one's matrix and position.
   It gets its base speed and one update of 1/30 s, and in the cockpit view the cockpit object gets one too. Nothing
   happens where the camera is the current one already. */
void __cdecl camera_Select(int v, int num, bool copy)
{
    camera *cam;
    camera *old;
    float dt;

    old = viewports[v].cam;
    cam = &cameras[v][num];
    if (old == cam)
        return;
    old->flags &= ~CAMERA_ACTIVE;
    if (old->type == CAM_HAND_OFF) {
        camera_ReleaseTarget(old->src);
        old->src->flags &= ~CAMERA_ACTIVE;
        camera_ReleaseTarget(old->dst);
        old->dst->flags &= ~CAMERA_ACTIVE;
    }
    camera_ReleaseTarget(old);
    viewports[v].cam = cam;
    cam->flags |= CAMERA_ACTIVE;
    if (copy) {
        cam->matrix = old->matrix;
        cam->pos.x = cam->matrix.pos[0];
        cam->pos.y = cam->matrix.pos[1];
        cam->pos.z = cam->matrix.pos[2];
    }
    cam->speed = cam->base_speed;
    cam->max_speed = cam->base_speed;
    camera_UpdatePosition(cam, SWITCH_STEP);
    camera_UpdateOrientation(&viewports[cam->viewport], cam, SWITCH_STEP);
    audio_ResetListener();
    if (viewports[v].cam->mode == CAMERA_MODE_COCKPIT && players[v].craft.cockpit_id != NODE_NIL) {
        dt = SWITCH_STEP;
        message_Send(players[v].craft.cockpit_id, MSG_UPDATE, &dt);
    }
}

/* Moves the camera by one time step of dt seconds, as its type says: see the cases. Then an orbiting camera takes
   its step on the orbit, the limits on the distance to the target point that its flags and mode ask for apply, and
   camera_ClipToWorld keeps the camera out of the ground. Nothing happens while the game is paused, nor while the
   free camera is on, except to a hand-off. */
void __cdecl camera_UpdatePosition(camera *cam, float dt)
{
    hal_vec3 old_pos;
    hal_matrix matrix;
    hal_vec3 delta;
    hal_vec3 point;
    float dist;
    hal_vec3 from;
    hal_vec3 fwd;
    hal_vec3 vec;
    float target_speed = 0.0f;
    float dist_error;
    hal_vec3 to;
    float error_step;
    float t;
    float step = 0.0f; /* note: never read before it is set again */
    float frame_dt = dt; /* not in the original */

    if (game_loop_paused)
        return;
    if (game_loop_free_camera && cam->type != CAM_HAND_OFF) /* note: reads cam before the assert below checks it */
        return;
    if (!(cam != NULL))
        _assert("cam != NULL", CAMERA_C_FILE, 777);
    old_pos = cam->pos;
    switch (cam->type) { /* the cases stand in the order of their code */
    case CAM_FIXED:
        rsmath_ComposeMatrix(&cam->matrix, &cam->pos, &cam->hpr);
        break;
    case CAM_LOOK_AT: /* the same, then moved by its offset in its own frame */
        vec = cam->offset;
        rsmath_ComposeMatrix(&cam->matrix, &cam->pos, &cam->hpr);
        if (vec.x != 0.0f || vec.y != 0.0f || vec.z != 0.0f) {
            hal_mtx_TransformPoint(&cam->matrix, &vec, &point);
            cam->matrix.pos[0] = point.x;
            cam->matrix.pos[1] = point.y;
            cam->matrix.pos[2] = point.z;
        }
        break;
    case CAM_ATTACHED: /* the source matrix, then moved by its offset in that frame */
        if (cam->flags & CAMERA_HEADING_ONLY) {
            rsmath_DecomposeMatrix(cam->src_matrix, &cam->pos, &cam->hpr);
            cam->hpr.y = 0.0f;
            cam->hpr.z = 0.0f;
            rsmath_ComposeMatrix(&cam->matrix, &cam->pos, &cam->hpr);
        } else {
            cam->matrix = *cam->src_matrix;
        }
        if (cam->target_hpr != NULL) {
            cam->hpr = *cam->target_hpr;
            cam->pos.x = cam->src_matrix->pos[0];
            cam->pos.y = cam->src_matrix->pos[1];
            cam->pos.z = cam->src_matrix->pos[2];
        } else {
            rsmath_DecomposeMatrix(&cam->matrix, &cam->pos, &cam->hpr);
        }
        vec = cam->offset;
        if (vec.x != 0.0f || vec.y != 0.0f || vec.z != 0.0f) {
            hal_mtx_TransformPoint(&cam->matrix, &vec, &point);
            cam->matrix.pos[0] = point.x;
            cam->matrix.pos[1] = point.y;
            cam->matrix.pos[2] = point.z;
        }
        break;
    case CAM_CHASE: /* flies toward the point at its offset in the source matrix's frame */
        matrix = *cam->src_matrix;
        vec = cam->offset;
        if (vec.x != 0.0f || vec.y != 0.0f || vec.z != 0.0f) {
            hal_mtx_TransformPoint(&matrix, &vec, &point);
            matrix.pos[0] = point.x;
            matrix.pos[1] = point.y;
            matrix.pos[2] = point.z;
        } else {
            point.x = matrix.pos[0];
            point.y = matrix.pos[1];
            point.z = matrix.pos[2];
        }
        if (dt > cam->last_dt && cam->last_dt != 0.0f) {
            vec.x = point.x - cam->pos.x;
            vec.y = point.y - cam->pos.y;
            vec.z = point.z - cam->pos.z;
            rsmath_Normalize(&vec);
            cam->pos.x += (dt - cam->last_dt) * cam->speed * vec.x;
            cam->pos.y += (dt - cam->last_dt) * cam->speed * vec.y;
            cam->pos.z += (dt - cam->last_dt) * cam->speed * vec.z;
            cam->matrix.pos[0] = cam->pos.x;
            cam->matrix.pos[1] = cam->pos.y;
            cam->matrix.pos[2] = cam->pos.z;
            dt = cam->last_dt;
        }
        /* the original keeps the cut dt, so that its last_dt only shrinks: after one short frame the camera fell behind */
        cam->last_dt = frame_dt;
        delta.x = point.x - cam->pos.x;
        delta.y = point.y - cam->pos.y;
        delta.z = point.z - cam->pos.z;
        if ((dist = hal_vec_Length(&delta)) > 0.01f) {
            /* the speed wanted is max_speed times how far the distance is from cam->dist, at most 1; the camera's speed
               rises to it gradually and drops to it at once.
               note: closer than cam->dist it still moves toward the point, not away from it */
            if ((dist_error = (float)fabs(dist - cam->dist)) > 1.0f)
                dist_error = 1.0f;
            target_speed = dist_error * cam->max_speed;
            /* the original takes the cut dt for the gain in speed; frame_dt is the frame's own time */
            error_step = (float)(fabs(target_speed - cam->speed) * frame_dt);
            if ((step = cam->max_speed * frame_dt) > error_step)
                step = error_step;
            /* the second test is not in the original, where a frame shorter than 1/30 second asks for a larger gain in speed */
            if (step < 0.01f && step < 0.3f * frame_dt)
                step = 0.0f;
            /* note: a conditional expression whose value the code stores in a temporary and never reads */
            (target_speed - cam->speed > 0.0f) ? (cam->speed += step) : (cam->speed -= step);
            if (cam->speed > target_speed)
                cam->speed = target_speed;
            rsmath_Normalize(&delta);
            cam->pos.x += cam->speed * dt * delta.x;
            cam->pos.y += cam->speed * dt * delta.y;
            cam->pos.z += cam->speed * dt * delta.z;
            cam->matrix.pos[0] = cam->pos.x;
            cam->matrix.pos[1] = cam->pos.y;
            cam->matrix.pos[2] = cam->pos.z;
        } else {
            cam->matrix.pos[0] = matrix.pos[0];
            cam->matrix.pos[1] = matrix.pos[1];
            cam->matrix.pos[2] = matrix.pos[2];
            cam->pos.x = cam->matrix.pos[0];
            cam->pos.y = cam->matrix.pos[1];
            cam->pos.z = cam->matrix.pos[2];
        }
        if (viewports[cam->viewport].cam->type == CAM_HAND_OFF && viewports[cam->viewport].cam->dst == cam)
            cam->speed = target_speed;
        dt = frame_dt; /* not in the original, where the cut dt goes on to camera_UpdateOrbit */
        break;
    case CAM_HAND_OFF: /* once delay has run out, moves from src's position to dst's as elapsed runs up to duration */
        if (cam->delay > 0.0f)
            break;
        if ((t = cam->elapsed / cam->duration) > 1.0)
            t = 1.0f;
        from.x = cam->src->matrix.pos[0];
        from.y = cam->src->matrix.pos[1];
        from.z = cam->src->matrix.pos[2];
        to.x = cam->dst->matrix.pos[0];
        to.y = cam->dst->matrix.pos[1];
        to.z = cam->dst->matrix.pos[2];
        cam->pos.x = to.x - from.x;
        cam->pos.y = to.y - from.y;
        cam->pos.z = to.z - from.z;
        rsmath_AddScaledVec(&cam->pos, &from, t, &cam->pos);
        cam->matrix.pos[0] = cam->pos.x;
        cam->matrix.pos[1] = cam->pos.y;
        cam->matrix.pos[2] = cam->pos.z;
        if (cam == viewports[cam->viewport].cam)
            audio_ResetListener();
        break;
    }
    if (cam->mode == CAMERA_MODE_ORBIT)
        camera_UpdateOrbit(cam, dt);
    if (cam->flags & CAMERA_STAY_NEAR) {
        /* looking against the target's direction, seen from above, it goes back to where this call found it;
           else it is kept within 2.5 of the target point */
        vec.x = cam->target_matrix->rot[2];
        vec.y = cam->target_matrix->rot[5]; /* note: read and then cleared on the next line */
        vec.z = cam->target_matrix->rot[8];
        vec.y = 0.0f;
        rsmath_Normalize(&vec);
        fwd.x = cam->matrix.rot[2];
        fwd.y = cam->matrix.rot[5];
        fwd.z = cam->matrix.rot[8];
        fwd.y = 0.0f;
        rsmath_Normalize(&fwd);
        if (hal_vec_Dot(&vec, &fwd) < 0.0f) {
            cam->pos = old_pos;
            cam->matrix.pos[0] = cam->pos.x;
            cam->matrix.pos[1] = cam->pos.y;
            cam->matrix.pos[2] = cam->pos.z;
        } else {
            hal_mtx_TransformPoint(cam->target_matrix, &cam->target_offset, &point);
            delta.x = cam->pos.x - point.x;
            delta.y = cam->pos.y - point.y;
            delta.z = cam->pos.z - point.z;
            if ((delta.x != 0.0f || delta.y != 0.0f || delta.z != 0.0f) && (dist = hal_vec_Length(&delta)) >= 2.5f) {
                rsmath_Normalize(&delta);
                rsmath_AddScaledVec(&cam->pos, &point, 2.5f, &delta);
                cam->matrix.pos[0] = cam->pos.x;
                cam->matrix.pos[1] = cam->pos.y;
                cam->matrix.pos[2] = cam->pos.z;
            }
        }
    }
    if (cam->mode == CAMERA_MODE_FIXED && (cam->flags & CAMERA_SPECIAL) == 0 && (cam->flags & CAMERA_NO_SNAP) == 0) {
        /* 8.75 or more from the target point, it takes the target's own position and orientation */
        hal_mtx_TransformPoint(cam->target_matrix, &cam->target_offset, &point);
        delta.x = cam->pos.x - point.x;
        delta.y = cam->pos.y - point.y;
        delta.z = cam->pos.z - point.z;
        if ((delta.x != 0.0f || delta.y != 0.0f || delta.z != 0.0f) && (dist = hal_vec_Length(&delta)) >= 8.75f) {
            cam->matrix = *cam->target_matrix;
            cam->pos.x = cam->matrix.pos[0];
            cam->pos.y = cam->matrix.pos[1];
            cam->pos.z = cam->matrix.pos[2];
            audio_ResetListener();
        }
    }
    camera_ClipToWorld(cam);
}

/* Keeps the camera out of the terrain; objects are not looked at. If cam is its viewport's current camera, rays go
   from its position toward three corners of the view, and one that meets the ground moves the camera back from the
   hit along the ray. Then camera_KeepAboveGround. A camera of a cut scene or with a fixed look gets only the
   latter. Nothing happens on Taloraan or while the viewport shows the cockpit view. */
void __cdecl camera_ClipToWorld(camera *cam)
{
    camera_viewport *vp = &viewports[cam->viewport];
    float half_fov;
    float fov_tan;
    float near_dist;
    hal_vec3 vec;
    hal_vec3 corners[4];
    ray_hit hit;
    int i;

    if (game_level == LEVEL_TALORAAN)
        return;
    if (viewports[cam->viewport].cam->mode == CAMERA_MODE_COCKPIT)
        return;
    if ((cam->flags & CAMERA_CUT_SCENE) || (cam->flags & CAMERA_FIXED_LOOK)) {
        camera_KeepAboveGround(cam);
        return;
    }
    if (cam == viewports[cam->viewport].cam) {
        /* the direction to a corner of the view, on a screen 240 lines high, the field of view widened by 2 degrees;
           then the point on it at twice the near clip distance */
        vec.x = (float)(-vp->view.width / 2.0 * (240.0 / vp->view.height));
        vec.y = (float)(-vp->view.height / 2.0 * (240.0 / vp->view.height));
        half_fov = (vp->view.fov + 2.0f) / 2.0f * PI / 180.0f;
        /* note: the original keeps the tangent in the same local as the angle */
        fov_tan = (float)(sin(half_fov) / cos(half_fov));
        vec.z = 120.0f / fov_tan;
        near_dist = vp->view.near_clip * 2.0f;
        hal_vec_Normalize(&vec);
        vec.x *= near_dist;
        vec.y *= near_dist;
        vec.z *= near_dist;
        hal_mtx_TransformPoint(&cam->matrix, &vec, &corners[0]);
        vec.x = -vec.x;
        hal_mtx_TransformPoint(&cam->matrix, &vec, &corners[1]);
        vec.y = -vec.y;
        hal_mtx_TransformPoint(&cam->matrix, &vec, &corners[2]);
        vec.x = -vec.x;
        hal_mtx_TransformPoint(&cam->matrix, &vec, &corners[3]);
        /* note: four corners are transformed, but rays go to the first three only */
        for (i = 0; i < 3; i++) {
            vec.x = corners[i].x - cam->pos.x;
            vec.y = corners[i].y - cam->pos.y;
            vec.z = corners[i].z - cam->pos.z;
            if (hmap_CastRay(&cam->pos, &vec, &hmap_reserved, &hit)) {
                rsmath_Normalize(&vec);
                vec.x = -vec.x;
                vec.y = -vec.y;
                vec.z = -vec.z;
                rsmath_AddScaledVec(&cam->pos, &hit.pos, near_dist, &vec);
                cam->matrix.pos[0] = cam->pos.x;
                cam->matrix.pos[1] = cam->pos.y;
                cam->matrix.pos[2] = cam->pos.z;
            }
        }
    }
    camera_KeepAboveGround(cam);
}

/* Lifts the camera, its matrix and its position, to cam->clearance above the ground under it where it is lower (y
   points down). Nothing happens on Taloraan or for a camera of the cockpit view. */
void __cdecl camera_KeepAboveGround(camera *cam)
{
    float above_ground;
    hal_vec3 delta;
    ray_hit ground;       /* the ground under the camera; its normal is not used */

    if (game_level == LEVEL_TALORAAN)
        return;
    if (cam->mode == CAMERA_MODE_COCKPIT)
        return;
    above_ground = hmap_GetHeight(cam->matrix.pos[0], cam->matrix.pos[2], &hmap_reserved, &ground)
                   - cam->matrix.pos[1];
    delta.x = cam->pos.x - ground.pos.x;
    delta.y = cam->pos.y - ground.pos.y;
    delta.z = cam->pos.z - ground.pos.z;
    /* note: the distance to the ground point is computed and never read */
    hal_vec_Length(&delta);
    if (above_ground < cam->clearance) {
        cam->matrix.pos[1] = ground.pos.y - cam->clearance;
        cam->pos.y = cam->matrix.pos[1];
    }
}

/* Changes the camera's distance by dist_speed over dt seconds, places it at that distance from its target matrix's
   position, in the direction of pan and tilt (degrees), and turns pan on for the next step. The distance does not
   go below 1.5: there it stays, and dist_speed becomes 0. With CAMERA_ORBIT_IN_FRAME the direction turns with the
   target. The camera's orientation is left alone. */
void __cdecl camera_UpdateOrbit(camera *cam, float dt)
{
    hal_matrix matrix;
    hal_vec3 pos;
    hal_vec3 point;
    hal_vec3 target_pos;
    hal_quat pan_quat;
    hal_quat tilt_quat;
    hal_quat quat;

    matrix = *cam->target_matrix;
    pos = cam->offset;
    /* note: this offset point is never used: hal_mtx_SetRotateQuat below rewrites all of matrix, its position
       included, and the orbit is centred on the target matrix itself */
    if (pos.x != 0.0f || pos.y != 0.0f || pos.z != 0.0f) {
        hal_mtx_TransformPoint(&matrix, &pos, &point);
        matrix.pos[0] = point.x;
        matrix.pos[1] = point.y;
        matrix.pos[2] = point.z;
    } else {
        point.x = matrix.pos[0];
        point.y = matrix.pos[1];
        point.z = matrix.pos[2];
    }
    hal_quat_SetCardinalAxisAngle(&pan_quat, CARDINAL_AXIS_Y, cam->pan);
    hal_quat_SetCardinalAxisAngle(&tilt_quat, CARDINAL_AXIS_X, cam->tilt);
    hal_quat_Multiply(&pan_quat, &tilt_quat, &quat);
    hal_mtx_SetRotateQuat(&quat, &matrix);
    cam->dist += cam->dist_speed * dt;
    if (cam->dist < 1.5f) {
        cam->dist = 1.5f;
        cam->dist_speed = 0.0f;
    }
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = cam->dist;
    hal_mtx_TransformVector(&matrix, &pos, &pos);
    if (cam->flags & CAMERA_ORBIT_IN_FRAME) {
        hal_mtx_TransformPoint(cam->target_matrix, &pos, &pos);
    } else {
        target_pos.x = cam->target_matrix->pos[0];
        target_pos.y = cam->target_matrix->pos[1];
        target_pos.z = cam->target_matrix->pos[2];
        pos.x += target_pos.x;
        pos.y += target_pos.y;
        pos.z += target_pos.z;
    }
    cam->matrix.pos[0] = pos.x;
    cam->matrix.pos[1] = pos.y;
    cam->matrix.pos[2] = pos.z;
    cam->pos = pos;
    cam->pan += cam->pan_speed * dt;
    /* note: the result is dropped, so pan is never wrapped */
    fmod(cam->pan, 180.0);
}

/* Frees the message group through which the camera watches its target object, if it has one. */
void __cdecl camera_ReleaseTarget(camera *cam)
{
    if (cam->target_group != NODE_NIL) {
        message_FreeGroup(cam->target_group);
        cam->target_group = NODE_NIL;
    }
}

/* Aims cam, a camera of the viewport mv, for one frame of dt seconds; nothing happens while game_loop_paused is set.
   The timer of a cut-scene camera runs first, and camera_NextCutScene is called when it is out. Then the
   camera's type decides:
   - CAM_LOOK_AT and CAM_CHASE look at the target point (target_offset in target_matrix, which must not be NULL);
     in CAMERA_MODE_ROLL they also roll after the target, in CAMERA_MODE_LOCKED they take its rotation where
     target_hpr is not NULL;
   - CAM_ATTACHED looks at the target point too, with the target's roll, or keeps a fixed look from the
     target's axes; without a target matrix its rotation stays;
   - CAM_HAND_OFF has src's matrix during the delay, then turns from src to dst, and when its time is up makes
     dst the viewport's camera and src and itself inactive;
   - any other type gets its matrix from pos and hpr.
   pos and hpr are taken from the matrix at the end. While the debug free camera has the camera,
   camera_UpdateFreeCam does all of it instead. */
void __cdecl camera_UpdateOrientation(camera_viewport *mv, camera *cam, float dt)
{
    float roll;
    float t; /* the part of a hand-off that is done, up to 1 */
    float angle;
    hal_matrix target;
    hal_matrix rot;
    hal_vec3 vec;
    hal_vec3 dir;
    hal_vec3 axis;
    hal_vec3 target_pos;
    hal_vec3 target_hpr;
    hal_vec3 src_hpr;
    hal_vec3 dst_hpr;
    hal_quat quat;
    hal_quat tilt_quat;
    hal_quat pan_tilt_quat;

    if (game_loop_paused) {
        return;
    }
    if (!(mv != NULL && cam != NULL)) {
        _assert("mv != NULL && cam != NULL", CAMERA_C_FILE, 1541);
    }
    roll = cam->hpr.z; /* note: never read */
    (void)roll;
    t = cam->elapsed / cam->duration;
    if (t > 1.0) {
        t = 1.0f;
    }
    if (cam->flags & CAMERA_CUT_SCENE) {
        cam->timer -= dt;
        if (cam->timer <= 0.0f) {
            if (cable_cut_scene && cam->num == SPECIAL_CAMERA_CABLE) {
                cable_cut_scene = false;
                camera_NextCutScene(cam->viewport, NULL);
            } else {
                camera_NextCutScene(cam->viewport, cam->name);
            }
            cam->timer = 1000.0f;
        }
    }
    if ((game_loop_camera_hold || free_camera_game_running) && game_loop_free_camera && (cam->flags & CAMERA_FREE)) {
        camera_UpdateFreeCam(cam, dt);
        return;
    }

    switch (cam->type) {
    case CAM_LOOK_AT:
    case CAM_CHASE:
        if (!(cam->target_matrix != NULL)) {
            _assert("cam->target_matrix != NULL", CAMERA_C_FILE, 1611);
        }
        target = *cam->target_matrix;
        vec = cam->target_offset;
        hal_mtx_TransformPoint(&target, &vec, &dir);
        target.pos[0] = dir.x;
        target.pos[1] = dir.y;
        target.pos[2] = dir.z;
        if (cam->mode == CAMERA_MODE_ROLL) {
            /* turn the look axis, the third column of the camera's matrix, onto the target point */
            vec.x = cam->matrix.rot[2];
            vec.y = cam->matrix.rot[5];
            vec.z = cam->matrix.rot[8];
            rsmath_Normalize(&vec);
            dir.x = cam->matrix.pos[0];
            dir.y = cam->matrix.pos[1];
            dir.z = cam->matrix.pos[2];
            axis.x = target.pos[0];
            axis.y = target.pos[1];
            axis.z = target.pos[2];
            dir.x = axis.x - dir.x;
            dir.y = axis.y - dir.y;
            dir.z = axis.z - dir.z;
            rsmath_Normalize(&dir);
            hal_vec_Cross(&axis, &vec, &dir);
            rsmath_Normalize(&axis);
            angle = 90.0f - hal_Asin(hal_vec_Dot(&vec, &dir)) * DEG_PER_RAD;
            if (fabs(angle) > 0.01f) {
                hal_quat_SetAxisAngleNormalized(&quat, &axis, angle);
                hal_mtx_SetRotateQuat(&quat, &rot);
                rot.pos[0] = 0.0f;
                rot.pos[1] = 0.0f;
                rot.pos[2] = 0.0f;
                vec.x = cam->matrix.pos[0];
                vec.y = cam->matrix.pos[1];
                vec.z = cam->matrix.pos[2];
                hal_mtx_Multiply(&rot, &cam->matrix, &cam->matrix);
                cam->matrix.pos[0] = vec.x;
                cam->matrix.pos[1] = vec.y;
                cam->matrix.pos[2] = vec.z;
            }

            /* the roll that is missing: turn the camera's down axis (the second column) as its look axis would
               turn onto the target's, and measure the angle from there to the target's down axis */
            vec.x = cam->matrix.rot[2];
            vec.y = cam->matrix.rot[5];
            vec.z = cam->matrix.rot[8];
            rsmath_Normalize(&vec);
            dir.x = target.rot[2];
            dir.y = target.rot[5];
            dir.z = target.rot[8];
            rsmath_Normalize(&dir);
            hal_vec_Cross(&axis, &dir, &vec);
            rsmath_Normalize(&axis);
            angle = 90.0f - hal_Asin(hal_vec_Dot(&vec, &dir)) * DEG_PER_RAD;
            hal_quat_SetAxisAngleNormalized(&quat, &axis, -angle);
            dir.x = cam->matrix.rot[1];
            dir.y = cam->matrix.rot[4];
            dir.z = cam->matrix.rot[7];
            rsmath_Normalize(&dir);
            hal_quat_RotateVector(&quat, &dir, &vec);
            rsmath_Normalize(&vec);
            dir.x = target.rot[1];
            dir.y = target.rot[4];
            dir.z = target.rot[7];
            rsmath_Normalize(&dir);
            angle = 90.0f - hal_Asin(hal_vec_Dot(&vec, &dir)) * DEG_PER_RAD;
            hal_vec_Cross(&vec, &vec, &dir);
            dir.x = target.rot[2];
            dir.y = target.rot[5];
            dir.z = target.rot[8];
            rsmath_Normalize(&dir);
            if (hal_vec_Dot(&vec, &dir) < 0.0f) {
                angle = -angle;
            }

            /* how much of it to turn in 1/30 second (in the original: in each frame): the part roll_factor. With
               OPTION_CRAFT_ROLLS, while the roll control rolls the craft: the part blend, which camera_UpdateChase
               raises from 0 to 1 within a second, or all of it where blend is 0 or the craft is out of bounds. Once
               the control is released: all of it until blend is back at 0 */
            if (current_game.Options[cam->viewport] & OPTION_CRAFT_ROLLS) {
                if ((!controller_IsPressed(cam->viewport, KEYFN_ROLL)
                     || (!(current_game.Options[cam->viewport] & OPTION_CTRL_REL) && !game_loop_free_camera))
                    && cam->blend == 0.0f) {
                    angle *= frame_time_Share(cam->roll_factor, dt);
                }
            } else {
                angle *= frame_time_Share(cam->roll_factor, dt);
            }
            if ((current_game.Options[cam->viewport] & OPTION_CRAFT_ROLLS)
                && controller_IsPressed(cam->viewport, KEYFN_ROLL)
                && ((current_game.Options[cam->viewport] & OPTION_CTRL_REL) || game_loop_free_camera)
                && cam->blend != 0.0f
                && !(players[cam->viewport].craft.flags & PLAYER_CRAFT_OUT_OF_BOUNDS)) {
                angle = frame_time_Share(cam->blend / 1.0f, dt) * angle;
            }
            if (fabs(angle) > 0.01f * frame_time_Frames(dt)) {
                axis.x = cam->matrix.rot[2];
                axis.y = cam->matrix.rot[5];
                axis.z = cam->matrix.rot[8];
                rsmath_Normalize(&axis);
                hal_quat_SetAxisAngleNormalized(&quat, &axis, angle);
                hal_mtx_SetRotateQuat(&quat, &target);
                target.pos[0] = 0.0f;
                target.pos[1] = 0.0f;
                target.pos[2] = 0.0f;
                vec.x = cam->matrix.pos[0];
                vec.y = cam->matrix.pos[1];
                vec.z = cam->matrix.pos[2];
                hal_mtx_Multiply(&target, &cam->matrix, &cam->matrix);
                cam->matrix.pos[0] = vec.x;
                cam->matrix.pos[1] = vec.y;
                cam->matrix.pos[2] = vec.z;
            }
        } else {
            camera_LookAt(&cam->matrix, &target, &cam->hpr, 0.0f);
            rsmath_SetMatrixRotation(&cam->matrix, cam->hpr.x, cam->hpr.y, 0.0f);
        }
        if (cam->target_hpr != NULL && cam->mode == CAMERA_MODE_LOCKED) {
            cam->matrix.rot[0] = target.rot[0];
            cam->matrix.rot[1] = target.rot[1];
            cam->matrix.rot[2] = target.rot[2];
            cam->matrix.rot[3] = target.rot[3];
            cam->matrix.rot[4] = target.rot[4];
            cam->matrix.rot[5] = target.rot[5];
            cam->matrix.rot[6] = target.rot[6];
            cam->matrix.rot[7] = target.rot[7];
            cam->matrix.rot[8] = target.rot[8];
            rsmath_DecomposeMatrix(&cam->matrix, &cam->pos, &cam->hpr);
        }
        break;

    case CAM_ATTACHED:
        if (cam->target_matrix != NULL) {
            target = *cam->target_matrix;
            vec = cam->target_offset;
            if (vec.x != 0.0f || vec.y != 0.0f || vec.z != 0.0f) {
                hal_mtx_TransformPoint(&target, &vec, &dir);
                target.pos[0] = dir.x;
                target.pos[1] = dir.y;
                target.pos[2] = dir.z;
            }
            rsmath_DecomposeMatrix(&target, &target_pos, &target_hpr);
            if (cam->flags & CAMERA_FIXED_LOOK) {
                vec.x = cam->matrix.pos[0];
                vec.y = cam->matrix.pos[1];
                vec.z = cam->matrix.pos[2];
                cam->matrix.pos[0] = 0.0f;
                cam->matrix.pos[1] = 0.0f;
                cam->matrix.pos[2] = 0.0f;
                hal_quat_SetCardinalAxisAngle(&quat, CARDINAL_AXIS_Y, cam->pan);
                hal_quat_SetCardinalAxisAngle(&tilt_quat, CARDINAL_AXIS_X, cam->tilt);
                hal_quat_Multiply(&quat, &tilt_quat, &pan_tilt_quat);
                hal_mtx_SetRotateQuat(&pan_tilt_quat, &rot);
                hal_mtx_Multiply(&target, &rot, &cam->matrix);
                cam->matrix.pos[0] = vec.x;
                cam->matrix.pos[1] = vec.y;
                cam->matrix.pos[2] = vec.z;
            } else {
                camera_LookAt(&cam->matrix, &target, &cam->hpr, target_hpr.z);
                rsmath_SetMatrixRotation(&cam->matrix, cam->hpr.x, cam->hpr.y, cam->hpr.z);
            }
        }
        break;

    case CAM_HAND_OFF:
        if (cam->delay > 0.0f) {
            cam->matrix = cam->src->matrix;
        } else if (t >= 1.0f) {
            cam->flags &= ~CAMERA_ACTIVE;
            camera_ReleaseTarget(cam);
            mv->cam = cam->dst;
            cam->src->flags &= ~CAMERA_ACTIVE;
            camera_ReleaseTarget(cam->src);
        } else if (cam->src->type == CAM_LOOK_AT && cam->dst->type == CAM_LOOK_AT
                   && cam->src->target_matrix == cam->dst->target_matrix) {
            /* both look at the same target: keep looking at it on the way */
            target = *cam->src->target_matrix;
            vec = cam->src->target_offset;
            if (vec.x != 0.0f || vec.y != 0.0f || vec.z != 0.0f) {
                hal_mtx_TransformPoint(&target, &vec, &dir);
                target.pos[0] = dir.x;
                target.pos[1] = dir.y;
                target.pos[2] = dir.z;
            }
            camera_LookAt(&cam->matrix, &target, &cam->hpr, cam->hpr.z);
            rsmath_SetMatrixRotation(&cam->matrix, cam->hpr.x, cam->hpr.y, cam->hpr.z);
        } else {
            rsmath_DecomposeMatrix(&cam->src->matrix, &vec, &src_hpr);
            rsmath_DecomposeMatrix(&cam->dst->matrix, &vec, &dst_hpr);
            rsmath_LerpHpr(&src_hpr, &dst_hpr, t, &cam->hpr);
            rsmath_SetMatrixRotation(&cam->matrix, cam->hpr.x, cam->hpr.y, cam->hpr.z);
        }
        break;

    default:
        rsmath_ComposeMatrix(&cam->matrix, &cam->pos, &cam->hpr);
        break;
    }

    rsmath_DecomposeMatrix(&cam->matrix, &cam->pos, &cam->hpr);
    if ((cam->flags & CAMERA_NO_ROLL)
        || ((current_game.Options[cam->viewport] & OPTION_LEVEL_CAMERAS)
            && cam->mode != CAMERA_MODE_COCKPIT && cam->num <= 4)) {
        cam->hpr.z = 0.0f;
        rsmath_SetMatrixRotation(&cam->matrix, cam->hpr.x, cam->hpr.y, cam->hpr.z);
    }
}

/* The debug free camera: turns and moves cam by player 0's controls for a frame of dt seconds, and ends with
   camera_ClipToWorld; a camera whose mode is not 0 is left alone. The first of these that is in use steers alone:
   the turn and pitch axes with the camera's rotate control held; the pan-camera axes; the pan-camera keys; the
   turn axis as a roll, with the roll control held; else the pitch axis moves the camera along its look axis and
   the turn axis turns it. */
void __cdecl camera_UpdateFreeCam(camera *cam, float dt)
{
    float heading;
    float pitch;
    float roll;
    float speed;
    hal_vec3 vec;
    hal_matrix rot;

    if (cam->mode == CAMERA_MODE_FIXED) {
        speed = 0.0f;
        heading = pitch = roll = 0.0f;
        if (controller_IsPressed(0, KEYFN_CAMERA_ROTATE)
            && (fabs(axis_values[0][AXISFN_TURN]) > 0.1f || fabs(axis_values[0][AXISFN_PITCH]) > 0.1f)) {
            if (fabs(axis_values[0][AXISFN_TURN]) > 0.1f) {
                heading = axis_values[0][AXISFN_TURN] * -90.0f * dt;
            }
            if (fabs(axis_values[0][AXISFN_PITCH]) > 0.1f) {
                pitch = axis_values[0][AXISFN_PITCH] * 90.0f * dt;
            }
        } else if (controller_IsAxisActive(JOYSTICK, AXISFN_PAN_CAM_VERT)
                   || controller_IsAxisActive(MOUSE, AXISFN_PAN_CAM_VERT)
                   || controller_IsAxisActive(JOYSTICK, AXISFN_PAN_CAM_HORIZ)
                   || controller_IsAxisActive(MOUSE, AXISFN_PAN_CAM_HORIZ)) {
            if (fabs(axis_values[0][AXISFN_PAN_CAM_HORIZ]) > 0.1f) {
                heading = axis_values[0][AXISFN_PAN_CAM_HORIZ] * -90.0f * dt;
            }
            if (fabs(axis_values[0][AXISFN_PAN_CAM_VERT]) > 0.1f) {
                pitch = axis_values[0][AXISFN_PAN_CAM_VERT] * 90.0f * dt;
            }
        } else if (controller_IsPressed(0, KEYFN_PAN_CAM_LEFT) || controller_IsPressed(0, KEYFN_PAN_CAM_RIGHT)
                   || controller_IsPressed(0, KEYFN_PAN_CAM_UP) || controller_IsPressed(0, KEYFN_PAN_CAM_DOWN)) {
            if (controller_IsPressed(0, KEYFN_PAN_CAM_LEFT)) {
                heading = 45.0f * dt;
            }
            if (controller_IsPressed(0, KEYFN_PAN_CAM_RIGHT)) {
                heading = -45.0f * dt;
            }
            if (controller_IsPressed(0, KEYFN_PAN_CAM_UP)) {
                pitch = -45.0f * dt;
            }
            if (controller_IsPressed(0, KEYFN_PAN_CAM_DOWN)) {
                pitch = 45.0f * dt;
            }
        } else if (controller_IsPressed(0, KEYFN_ROLL)
                   && ((current_game.Options[0] & OPTION_CTRL_REL) || game_loop_free_camera)) {
            if (fabs(axis_values[0][AXISFN_TURN]) > 0.1f) {
                roll = axis_values[0][AXISFN_TURN] * -90.0f * dt;
            }
        } else {
            if (fabs(axis_values[0][AXISFN_PITCH]) > 0.1f) {
                speed = (float)(axis_values[0][AXISFN_PITCH] * 2.5);
            }
            if (fabs(axis_values[0][AXISFN_TURN]) > 0.1f) {
                heading = axis_values[0][AXISFN_TURN] * -90.0f * dt;
            }
        }
        /* note: both ask for the same joystick button, so holding it makes the speed ten times as high and then
           takes that back */
        if (controller_IsJoystickButtonPressed(0, 0x1)) {
            speed *= 10.0f;
        }
        if (controller_IsJoystickButtonPressed(0, 0x1)) {
            speed /= 10.0f;
        }
        rsmath_MakeRotationMatrix(&rot, heading, pitch, roll);
        vec.x = cam->matrix.pos[0];
        vec.y = cam->matrix.pos[1];
        vec.z = cam->matrix.pos[2];
        hal_mtx_Multiply(&cam->matrix, &rot, &cam->matrix);
        cam->matrix.pos[0] = vec.x;
        cam->matrix.pos[1] = vec.y;
        cam->matrix.pos[2] = vec.z;
        rsmath_DecomposeMatrix(&cam->matrix, &cam->pos, &cam->hpr);
        if (speed != 0.0f) {
            vec.x = cam->matrix.rot[2];
            vec.y = cam->matrix.rot[5];
            vec.z = cam->matrix.rot[8];
            cam->pos.x += speed * dt * vec.x;
            cam->pos.y += speed * dt * vec.y;
            cam->pos.z += speed * dt * vec.z;
            cam->matrix.pos[0] = cam->pos.x;
            cam->matrix.pos[1] = cam->pos.y;
            cam->matrix.pos[2] = cam->pos.z;
        }
        camera_ClipToWorld(cam);
    }
}

/* Updates the cameras for one frame of dt seconds: position and orientation of every active camera of each
   active viewport, whose hand-off clocks (delay, then elapsed) run first; in the paused state only of the
   viewport's current camera, whose clocks stand still. The current camera of every viewport, active or
   not, then gets the look controls and, where its flag asks for it, the line-of-sight check. */
void __cdecl camera_UpdateCameras(float dt)
{
    camera_viewport *mv;
    camera *cam;
    int v;
    int num;

    for (v = 0; v < MAX_VIEWPORTS; v++) {
        mv = &viewports[v];
        if (mv->active) {
            if (game_loop_state == GAME_LOOP_PAUSED) {
                camera_CheckTarget(viewports[v].cam);
                camera_UpdatePosition(viewports[v].cam, dt);
                camera_UpdateOrientation(mv, viewports[v].cam, dt);
            } else {
                for (num = 0; num < MAX_CAMERAS; num++) {
                    cam = &cameras[v][num];
                    if (cam->flags & CAMERA_ACTIVE) {
                        if (cam->delay > 0.0f) {
                            cam->delay -= dt;
                            if (cam->delay < 0.0f) {
                                cam->elapsed = -cam->delay;
                                cam->delay = 0.0f;
                            }
                        } else {
                            cam->elapsed += dt;
                        }
                        camera_CheckTarget(cam);
                        camera_UpdatePosition(cam, dt);
                        camera_UpdateOrientation(mv, cam, dt);
                    }
                }
                for (num = 0; num < MAX_SPECIAL_CAMERAS; num++) {
                    cam = &special_cameras[v][num];
                    if (cam->flags & CAMERA_ACTIVE) {
                        if (cam->delay > 0.0f) {
                            cam->delay -= dt;
                            if (cam->delay < 0.0f) {
                                cam->elapsed = -cam->delay;
                                cam->delay = 0.0f;
                            }
                        } else {
                            cam->elapsed += dt;
                        }
                        camera_CheckTarget(cam);
                        camera_UpdatePosition(cam, dt);
                        camera_UpdateOrientation(mv, cam, dt);
                    }
                }
            }
        }
        camera_UpdateLook(viewports[v].cam, dt);
        if (viewports[v].cam->flags & CAMERA_KEEP_SIGHT) {
            camera_KeepLineOfSight(viewports[v].cam, dt);
        }
    }
}

/* Keeps the camera's target point in sight. Once the line from it to the camera has been blocked for more than
   half a second, by the ground or by an object of the group of hit targets, the camera goes to where the line
   meets the ground, or rises by one unit a second for as long as the object is in the way. Nothing happens on
   Taloraan, in the paused state, or for a camera without a target matrix.
   note: hmap_CastRay reports a hit at its start for any vertical ray, so a camera exactly above or below the target
   point counts as blocked by the ground. */
void __cdecl camera_KeepLineOfSight(camera *cam, float dt)
{
    hal_vec3 away;
    hal_vec3 point;
    hal_vec3 dir;
    ray_hit hit;
    ushort blocker;
    obj_common *common;

    if (game_level == LEVEL_TALORAAN) {
        return;
    }
    if (game_loop_state == GAME_LOOP_PAUSED) {
        return;
    }
    if (cam->target_matrix == NULL) {
        return;
    }
    dir = cam->target_offset;
    hal_mtx_TransformPoint(cam->target_matrix, &dir, &point);
    dir.x = cam->pos.x - point.x;
    dir.y = cam->pos.y - point.y;
    dir.z = cam->pos.z - point.z;
    if (hmap_CastRay(&point, &dir, &hmap_reserved, &hit)) {
        cam->block_time += dt;
        if (cam->block_time > 0.5f) {
            cam->pos = hit.pos;
            cam->matrix.pos[0] = cam->pos.x;
            cam->matrix.pos[1] = cam->pos.y;
            cam->matrix.pos[2] = cam->pos.z;
            camera_ClipToWorld(cam);
            audio_ResetListener();
            cam->block_time = 0.0f;
        }
    } else {
        blocker = camera_FindBlocker(&point, &dir, cam->viewport, group_ids[GROUP_HIT_TARGETS], &hit);
        if (blocker != NODE_NIL) {
            cam->block_time += dt;
            if (cam->block_time > 0.5f) {
                common = message_GetCommon(blocker);
                /* note: the way from the object to the target point is worked out and never used, and common is
                   not tested for NULL */
                away.x = point.x - common->pos.x;
                away.y = point.y - common->pos.y;
                away.z = point.z - common->pos.z;
                (void)away;
                cam->pos.y -= 1.0f * dt; /* y points down */
                cam->matrix.pos[1] = cam->pos.y;
                camera_ClipToWorld(cam);
                audio_ResetListener();
            }
        } else {
            cam->block_time = 0.0f;
        }
    }
}

/* Returns the id of the first object of a group, in the group's order, that the line from start to start + dir
   hits, and fills hit for it; NODE_NIL when there is none, and always in the paused state. The craft of player v
   and objects without an instance do not count. */
ushort __cdecl camera_FindBlocker(hal_vec3 *start, hal_vec3 *dir, int v, ushort group, ray_hit *hit)
{
    ushort own_craft_id;
    ushort node_id;
    message_obj *obj;
    message_iter iter;

    if (game_loop_state == GAME_LOOP_PAUSED) {
        return NODE_NIL;
    }
    own_craft_id = players[v].craft_id;
    for (node_id = message_GetFirstObject(group, &iter); node_id != NODE_NIL; node_id = message_GetNextObject(&iter)) {
        obj = message_GetObject(node_id);
        if (obj->inst != NULL && node_id != own_craft_id && bound_RayHitInstance(obj->inst, start, dir, hit)) {
            return node_id;
        }
    }
    return NODE_NIL;
}

/* Lets the player look around with cam, its viewport's current camera: sets the limits of its pan and tilt
   (the craft type's in the cockpit mode), moves both by the controls or lets them return to 0, and turns the
   camera. In the cockpit view its matrix becomes the source matrix turned by both; elsewhere the matrix it
   has is turned by the pan alone, and not while the game is paused. The position stays. The controls are the
   stick while KEYFN_CAMERA_ROTATE is held, else the pan axes, else the pan keys; they count in
   GAME_LOOP_PLAYING, in the modes roll, locked and cockpit. In the cockpit view pan and tilt return to 0
   only with OPTION_LOOK_RECENTERS. A camera with CAMERA_FIXED_LOOK is left alone; for a special camera,
   the free camera or a craft that is not alive only the limits are set. */
void __cdecl camera_UpdateLook(camera *cam, float dt)
{
    hal_matrix rot;
    float pos_x;
    float pos_y;
    float pos_z;

    if (cam->flags & CAMERA_FIXED_LOOK)
        return;
    if (cam->mode == CAMERA_MODE_COCKPIT) {
        cam->max_pan = cockpit_look_limits[players[cam->viewport].craft.type].max_pan;
        cam->min_tilt = cockpit_look_limits[players[cam->viewport].craft.type].min_tilt;
        cam->max_tilt = cockpit_look_limits[players[cam->viewport].craft.type].max_tilt;
    } else {
        cam->max_pan = 80.0f;
        cam->min_tilt = -45.0f;
        cam->max_tilt = 45.0f;
    }
    if ((cam->flags & CAMERA_SPECIAL) || game_loop_free_camera || !(players[cam->viewport].craft.flags & PLAYER_CRAFT_ALIVE))
        return;
    if (game_loop_state == GAME_LOOP_PLAYING) {
        switch (cam->mode) {
        case CAMERA_MODE_ROLL:
        case CAMERA_MODE_LOCKED:
        case CAMERA_MODE_COCKPIT:
            if (controller_IsPressed(cam->viewport, KEYFN_CAMERA_ROTATE)
                && (axis_values[cam->viewport][AXISFN_TURN] != 0.0f
                    || axis_values[cam->viewport][AXISFN_PITCH] != 0.0f)) {
                if (axis_values[cam->viewport][AXISFN_TURN] != 0.0f)
                    cam->pan += -axis_values[cam->viewport][AXISFN_TURN] * LOOK_AXIS_SPEED * dt;
                if (axis_values[cam->viewport][AXISFN_PITCH] != 0.0f)
                    cam->tilt += axis_values[cam->viewport][AXISFN_PITCH] * LOOK_AXIS_SPEED * dt;
            } else if (controller_IsAxisActive(JOYSTICK, AXISFN_PAN_CAM_VERT)
                       || controller_IsAxisActive(MOUSE, AXISFN_PAN_CAM_VERT)
                       || controller_IsAxisActive(JOYSTICK, AXISFN_PAN_CAM_HORIZ)
                       || controller_IsAxisActive(MOUSE, AXISFN_PAN_CAM_HORIZ)) {
                if (axis_values[0][AXISFN_PAN_CAM_HORIZ] != 0.0f)
                    cam->pan += -axis_values[0][AXISFN_PAN_CAM_HORIZ] * LOOK_AXIS_SPEED * dt;
                if (axis_values[0][AXISFN_PAN_CAM_VERT] != 0.0f)
                    cam->tilt += axis_values[0][AXISFN_PAN_CAM_VERT] * LOOK_AXIS_SPEED * dt;
            } else if (controller_IsPressed(0, KEYFN_PAN_CAM_LEFT) || controller_IsPressed(0, KEYFN_PAN_CAM_RIGHT)
                       || controller_IsPressed(0, KEYFN_PAN_CAM_UP) || controller_IsPressed(0, KEYFN_PAN_CAM_DOWN)) {
                if (controller_IsPressed(0, KEYFN_PAN_CAM_LEFT))
                    cam->pan += LOOK_KEY_SPEED * dt;
                if (controller_IsPressed(0, KEYFN_PAN_CAM_RIGHT))
                    cam->pan -= LOOK_KEY_SPEED * dt;
                if (controller_IsPressed(0, KEYFN_PAN_CAM_UP))
                    cam->tilt -= LOOK_KEY_SPEED * dt;
                if (controller_IsPressed(0, KEYFN_PAN_CAM_DOWN))
                    cam->tilt += LOOK_KEY_SPEED * dt;
            }
            /* while a look control is held, keep pan and tilt within the limits */
            if ((controller_IsPressed(cam->viewport, KEYFN_CAMERA_ROTATE)
                 && (axis_values[cam->viewport][AXISFN_TURN] != 0.0f
                     || axis_values[cam->viewport][AXISFN_PITCH] != 0.0f))
                || controller_IsPressed(0, KEYFN_PAN_CAM_LEFT) || controller_IsPressed(0, KEYFN_PAN_CAM_RIGHT)
                || controller_IsPressed(0, KEYFN_PAN_CAM_UP) || controller_IsPressed(0, KEYFN_PAN_CAM_DOWN)
                || controller_IsAxisActive(JOYSTICK, AXISFN_PAN_CAM_VERT)
                || controller_IsAxisActive(MOUSE, AXISFN_PAN_CAM_VERT)
                || controller_IsAxisActive(JOYSTICK, AXISFN_PAN_CAM_HORIZ)
                || controller_IsAxisActive(MOUSE, AXISFN_PAN_CAM_HORIZ)) {
                if (viewports[cam->viewport].cam->mode == CAMERA_MODE_COCKPIT) {
                    if (cam->tilt < cam->min_tilt)
                        cam->tilt = cam->min_tilt;
                } else if (fabs(cam->tilt) > fabs(cam->min_tilt)) {
                    if (cam->tilt < 0.0f)
                        cam->tilt = cam->min_tilt;
                    else
                        cam->tilt = -cam->min_tilt;
                }
                if (fabs(cam->pan) > cam->max_pan) {
                    if (cam->pan > 0.0f)
                        cam->pan = cam->max_pan;
                    else
                        cam->pan = -cam->max_pan;
                }
            }
            if (cam->tilt > cam->max_tilt)
                cam->tilt = cam->max_tilt;
            /* pan and tilt return to 0, each while its own controls are released */
            if ((current_game.Options[cam->viewport] & OPTION_LOOK_RECENTERS) || viewports[cam->viewport].cam->mode != CAMERA_MODE_COCKPIT) {
                if ((!controller_IsPressed(cam->viewport, KEYFN_CAMERA_ROTATE)
                     || axis_values[cam->viewport][AXISFN_TURN] == 0.0f)
                    && !controller_IsPressed(0, KEYFN_PAN_CAM_LEFT) && !controller_IsPressed(0, KEYFN_PAN_CAM_RIGHT)
                    && !controller_IsAxisActive(JOYSTICK, AXISFN_PAN_CAM_HORIZ)
                    && !controller_IsAxisActive(MOUSE, AXISFN_PAN_CAM_HORIZ)) {
                    if (cam->pan > 0.0f) {
                        cam->pan -= LOOK_RETURN_SPEED * dt;
                        if (cam->pan < 0.0f)
                            cam->pan = 0.0f;
                    } else {
                        cam->pan += LOOK_RETURN_SPEED * dt;
                        if (cam->pan > 0.0f)
                            cam->pan = 0.0f;
                    }
                }
                if ((!controller_IsPressed(cam->viewport, KEYFN_CAMERA_ROTATE)
                     || axis_values[cam->viewport][AXISFN_PITCH] == 0.0f)
                    && !controller_IsPressed(0, KEYFN_PAN_CAM_UP) && !controller_IsPressed(0, KEYFN_PAN_CAM_DOWN)
                    && !controller_IsAxisActive(JOYSTICK, AXISFN_PAN_CAM_VERT)
                    && !controller_IsAxisActive(MOUSE, AXISFN_PAN_CAM_VERT)) {
                    if (cam->tilt > 0.0f) {
                        cam->tilt -= LOOK_RETURN_SPEED * dt;
                        if (cam->tilt < 0.0f)
                            cam->tilt = 0.0f;
                    } else {
                        cam->tilt += LOOK_RETURN_SPEED * dt;
                        if (cam->tilt > 0.0f)
                            cam->tilt = 0.0f;
                    }
                }
            }
            if (players[cam->viewport].craft.type == CRAFT_YWING && weapons2_GetAmmo() != 0
                && viewports[cam->viewport].cam->mode == CAMERA_MODE_COCKPIT
                && (cockpit_GetTiltTime() > 0.0f || weapons2_IsGroundAimActive()))
                cam->tilt = 45.0f; /* half way down */
            break;
        }
        if (cam->mode == CAMERA_MODE_COCKPIT) {
            if (cam->num == CAMERA_COCKPIT_LEFT) {
                cam->pan = cam->max_pan;
                cam->tilt = 0.0f;
            }
            if (cam->num == CAMERA_COCKPIT_RIGHT) {
                cam->pan = -cam->max_pan;
                cam->tilt = 0.0f;
            }
        }
    }
    pos_x = cam->matrix.pos[0];
    pos_y = cam->matrix.pos[1];
    pos_z = cam->matrix.pos[2];
    cam->matrix.pos[0] = 0.0f;
    cam->matrix.pos[1] = 0.0f;
    cam->matrix.pos[2] = 0.0f;
    if (viewports[cam->viewport].cam->mode == CAMERA_MODE_COCKPIT) {
        rsmath_MakeRotationMatrix(&rot, cam->pan, cam->tilt, 0.0f);
        hal_mtx_Multiply(cam->src_matrix, &rot, &cam->matrix);
    } else if (!game_loop_paused) {
        rsmath_MakeRotationMatrix(&rot, cam->pan, 0.0f, 0.0f);
        hal_mtx_Multiply(&cam->matrix, &rot, &cam->matrix);
    }
    cam->matrix.pos[0] = pos_x;
    cam->matrix.pos[1] = pos_y;
    cam->matrix.pos[2] = pos_z;
}

/* Makes the camera a still one, type 0 and mode 0, when the object its target group watches is gone. Does
   nothing for a camera without a target group. */
void __cdecl camera_CheckTarget(camera *cam)
{
    if (cam->target_group == NODE_NIL)
        return;
    if (message_GetWatchedObject(cam->target_group) == NODE_NIL) {
        cam->type = CAM_FIXED;
        cam->mode = CAMERA_MODE_FIXED;
        camera_ReleaseTarget(cam);
    }
}

/* Sets up viewport v's active chase cameras that look at target_matrix; the updates of the player's crafts and
   of the AT-ST call it. Their distance is near_dist in the cockpit mode, a fifth of it in CAMERA_MODE_LOCKED
   and dist in the others, where speed_scale times the base speed becomes the top speed too. While KEYFN_ROLL
   rolls the craft, the offsets of the camera and of the point it looks at lose their x and y within a second,
   which puts the camera straight behind; they come back as slowly. The Naboo fighter's camera 1 has half of
   near_dist while the key is held in relative control (OPTION_CTRL_REL) or with the free camera, and all of
   it with a side brake too. Nothing happens while the game is paused, the cameras are held or
   free_camera_game_running is set. */
void __cdecl camera_UpdateChase(int v, float dist, float near_dist, hal_matrix *target_matrix, float speed_scale,
                                float dt)
{
    int num;
    camera *cam;
    hal_vec3 offset_to;
    hal_vec3 target_offset_to;

    if (game_loop_camera_hold || free_camera_game_running || game_loop_paused)
        return;
    for (num = 0; num < MAX_CAMERAS; num++) {
        cam = &cameras[v][num];
        if ((cam->flags & CAMERA_ACTIVE) && cam->type == CAM_CHASE && cam->target_matrix == target_matrix) {
            switch (cam->mode) {
            case CAMERA_MODE_LOCKED:
                cam->dist = near_dist / 5.0f;
                break;
            case CAMERA_MODE_COCKPIT:
                cam->dist = near_dist;
                break;
            default:
                cam->dist = dist;
                cam->max_speed = speed_scale * cam->base_speed;
                break;
            }
            if ((current_game.Options[v] & OPTION_CRAFT_ROLLS) && controller_IsPressed(v, KEYFN_ROLL) &&
                ((current_game.Options[v] & OPTION_CTRL_REL) || game_loop_free_camera) && !(players[v].craft.flags & PLAYER_CRAFT_OUT_OF_BOUNDS) &&
                !(viewports[v].cam->flags & CAMERA_SPECIAL)) {
                cam->blend += dt;
                if (cam->blend > 1.0f)
                    cam->blend = 1.0f;
            } else {
                cam->blend -= dt;
                if (cam->blend < 0.0f)
                    cam->blend = 0.0f;
            }
            /* note: the three branches below end with the same three stores; the code repeats them in each */
            /* note: camera 0 passes the number's test too, but in the fighter's table it is no chase camera */
            if (players[cam->viewport].craft.type == CRAFT_NABOO && cam->num < 2) {
                if (controller_IsPressed(cam->viewport, KEYFN_ROLL) &&
                    ((current_game.Options[cam->viewport] & OPTION_CTRL_REL) || game_loop_free_camera)) {
                    cam->dist = near_dist / 2.0f;
                    if (controller_IsPressed(cam->viewport, KEYFN_LEFT_BRAKE) ||
                        controller_IsPressed(cam->viewport, KEYFN_RIGHT_BRAKE))
                        cam->dist = near_dist;
                    offset_to.x = 0.0f;
                    offset_to.y = 0.0f;
                    offset_to.z = cam->base_offset.z;
                } else {
                    offset_to.x = 0.0f;
                    offset_to.y = 0.0f;
                    offset_to.z = cam->base_offset.z;
                }
            } else {
                offset_to.x = 0.0f;
                offset_to.y = 0.0f;
                offset_to.z = cam->base_offset.z;
            }
            target_offset_to.x = 0.0f;
            target_offset_to.y = 0.0f;
            target_offset_to.z = cam->base_target_offset.z;
            /* note: the division by 1.0f is the program's: the time in seconds that a full blend takes, it seems */
            camera_LerpVec(&cam->offset, &offset_to, &cam->base_offset, cam->blend / 1.0f);
            camera_LerpVec(&cam->target_offset, &target_offset_to, &cam->base_target_offset, cam->blend / 1.0f);
        }
    }
}

/* Sets dst to from + t * (to - from): from at 0, to at 1. */
void __cdecl camera_LerpVec(hal_vec3 *dst, hal_vec3 *to, hal_vec3 *from, float t)
{
    hal_vec3 diff;

    diff.x = to->x - from->x;
    diff.y = to->y - from->y;
    diff.z = to->z - from->z;
    rsmath_AddScaledVec(dst, from, t, &diff);
}

/* Resets the two lights of each viewport in viewport_lights: unlinked, ambient, white, at the origin.
   note: nothing else in the program uses them. */
void __cdecl camera_ResetViewportRecords(void)
{
    int v;
    int i;
    hal_light *light;

    for (v = 0; v < MAX_VIEWPORTS; v++) {
        for (i = 0; i < 2; i++) {
            light = &viewport_lights[v][i];
            light->next = NULL;
            light->prev = NULL;
            light->type = LIGHT_AMBIENT;
            light->pos.x = 0.0f;
            light->pos.y = 0.0f;
            light->pos.z = 0.0f;
            light->dir.x = 0.0f;
            light->dir.y = 0.0f;
            light->dir.z = 0.0f;
            light->color[2] = 1.0f;
            light->color[1] = 1.0f;
            light->color[0] = 1.0f;
            light->radius = 0.0f;
            light->angle = 1.0f;
        }
    }
}

/* Sets up the viewport: all its cameras reset, camera 0 current, a field of view of 65 degrees, no nodes,
   lights or layers, and the whole screen as its area. main_viewport points to it from then on. The cameras
   get their places later, from camera_Setup. */
void __cdecl camera_Init(void)
{
    int v;
    camera_viewport *mv;
    hal_view *view;

    num_viewports = 1;
    for (v = 0; v < MAX_VIEWPORTS; v++) {
        camera_ResetViewport(v);
        mv = &viewports[v];
        mv->active = false;
        mv->cam = cameras[v];
        view = &mv->view;
        view->nodes = NULL;
        view->lights = NULL;
        view->back_layers = NULL;
        view->front_layers = NULL;
        view->width = viewport_rects[v][0];
        view->height = viewport_rects[v][1];
        view->center_x = viewport_rects[v][2];
        view->center_y = viewport_rects[v][3];
        view->fov = 65.0f;
        view->near_clip = 0.1171875f;
        view->far_clip = 93.75f;
        hal_mtx_SetIdentity(&view->matrix);
    }
    main_viewport = viewports;
    if (num_viewports == 1) {
        main_viewport->active = true;
        view = &main_viewport->view;
        view->width = params_GetScreenWidth();
        view->height = params_GetScreenHeight();
        view->center_x = view->width / 2;
        view->center_y = view->height / 2;
    } else {
        for (v = 0; v < MAX_VIEWPORTS; v++)
            viewports[v].active = true;
    }
}

/* Switches the player's camera by the camera controls, once a frame: drop the camera where the craft is, go on
   to the next of the first six (from the cable camera back to the last choice), or go to the camera of a
   preset key. The choice is kept in the craft's cam_num, but for the dropped camera, which hides the HUD.
   Nothing happens while the game is paused, the free camera is on, the craft is out of bounds or not alive,
   or a special camera is current, unless it is the cable camera outside a cut scene. */
void __cdecl camera_HandleInput(void)
{
    camera *next = NULL;
    int v;
    player_craft *cv;
    float duration;
    camera *cam;

    for (v = 0; v < MAX_VIEWPORTS; v++) {
        cv = &players[v].craft;
        if (!(cv != NULL))
            _assert("cv != NULL", CAMERA_C_FILE, 2840);
        cam = viewports[v].cam;
        /* a special camera is left alone, but for the cable camera outside a cut scene */
        /* note: CAMERA_SPECIAL is tested twice, as in the program */
        if ((!(cam->flags & CAMERA_SPECIAL) ||
             ((cam->flags & CAMERA_SPECIAL) && cam->num == SPECIAL_CAMERA_CABLE &&
              !(cam->flags & CAMERA_CUT_SCENE))) &&
            players[v].active && !(players[v].craft.flags & PLAYER_CRAFT_OUT_OF_BOUNDS) &&
            !game_loop_paused && !game_loop_free_camera && (players[v].craft.flags & PLAYER_CRAFT_ALIVE)) {
            if (controller_IsPressed(v, KEYFN_CAMERA_DROP)) {
                next = &cameras[v][CAMERA_DROPPED];
                next->flags &= ~CAMERA_NO_SNAP;
                next->pos.x = players[v].craft.matrix.pos[0];
                next->pos.y = players[v].craft.matrix.pos[1];
                next->pos.z = players[v].craft.matrix.pos[2];
                next->matrix = players[v].craft.matrix;
                if (cam != next) {
                    camera_Select(v, next->num, false);
                    game_loop_flags |= GAME_LOOP_NO_HUD;
                }
                audio_ResetListener();
                controller_SetHoldTime(v, KEYFN_CAMERA_DROP, 0);
            } else if (controller_IsPressed(v, KEYFN_CAMERA_CYCLE)) {
                if (cam->mode == CAMERA_MODE_FIXED)
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                if (cam->flags & CAMERA_SPECIAL) {
                    if (cam->num == SPECIAL_CAMERA_CABLE) {
                        next = &cameras[v][cv->cam_num];
                        camera_Select(v, next->num, true);
                    }
                } else {
                    if (cam->num >= 12) {
                        next = cameras[v];
                        next->pos.x = players[v].craft.matrix.pos[0];
                        next->pos.y = players[v].craft.matrix.pos[1];
                        next->pos.z = players[v].craft.matrix.pos[2];
                        next->matrix = players[v].craft.matrix;
                        camera_Select(v, next->num, false);
                    } else {
                        next = &cameras[v][(cam->num + 1) % 6];
                        if (cam->num >= 4)
                            camera_Select(v, next->num, false);
                        else
                            camera_HandOff(v, cam, next, &players[v].craft.matrix, HAND_OFF_TIME, 0.0f);
                    }
                    cv->cam_num = next->num;
                }
            } else {
                /* note: duration is set here and never read: the hand-offs below pass HAND_OFF_TIME themselves */
                duration = HAND_OFF_TIME;
                if (viewports[v].cam->mode == CAMERA_MODE_FIXED)
                    duration = 0.01f;
                if (controller_IsPressed(v, KEYFN_CAMERA_0)) {
                    camera_Select(v, 5, false);
                    cv->cam_num = 5;
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                } else if (controller_IsPressed(v, KEYFN_CAMERA_1)) {
                    next = &cameras[v][1];
                    camera_HandOff(v, cam, next, &players[v].craft.matrix, HAND_OFF_TIME, 0.0f);
                    cv->cam_num = 1;
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                } else if (controller_IsPressed(v, KEYFN_CAMERA_2)) {
                    next = &cameras[v][2];
                    if (players[next->viewport].craft.type == CRAFT_NABOO)
                        camera_Select(v, next->num, false);
                    else
                        camera_HandOff(v, cam, next, &players[v].craft.matrix, HAND_OFF_TIME, 0.0f);
                    cv->cam_num = 2;
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                } else if (controller_IsPressed(v, KEYFN_30)) {
                    camera_Select(v, 11, false);
                    cv->cam_num = 11;
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                } else if (controller_IsPressed(v, KEYFN_31)) {
                    camera_Select(v, 10, false);
                    cv->cam_num = 10;
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                } else if (controller_IsPressed(v, KEYFN_32)) {
                    camera_Select(v, 12, false);
                    cv->cam_num = 12;
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                } else if (controller_IsPressed(v, KEYFN_33)) {
                    if (viewports[v].cam->mode == CAMERA_MODE_COCKPIT) {
                        next = &cameras[v][2];
                        camera_HandOff(v, cam, next, &players[v].craft.matrix, HAND_OFF_TIME, 0.0f);
                        cv->cam_num = 2;
                    } else {
                        camera_Select(v, 0, false);
                        cv->cam_num = 0;
                    }
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                } else if (controller_IsPressed(v, KEYFN_PRESET_PITCAM_LEFT)) {
                    if (viewports[v].cam->mode == CAMERA_MODE_COCKPIT) {
                        camera_Select(v, CAMERA_COCKPIT_LEFT, false);
                        cv->cam_num = CAMERA_COCKPIT_LEFT;
                    } else {
                        camera_Select(v, 6, false);
                        cv->cam_num = 6;
                    }
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                } else if (controller_IsPressed(v, KEYFN_PRESET_PITCAM_RIGHT)) {
                    if (viewports[v].cam->mode == CAMERA_MODE_COCKPIT) {
                        camera_Select(v, CAMERA_COCKPIT_RIGHT, false);
                        cv->cam_num = CAMERA_COCKPIT_RIGHT;
                    } else {
                        camera_Select(v, 8, false);
                        cv->cam_num = 8;
                    }
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                } else if (controller_IsPressed(v, KEYFN_PRESET_PITCAM_FRONT)) {
                    if (viewports[v].cam->mode == CAMERA_MODE_COCKPIT) {
                        camera_Select(v, 0, false);
                        cv->cam_num = 0;
                    } else {
                        camera_Select(v, 7, false);
                        cv->cam_num = 7;
                    }
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                } else if (controller_IsPressed(v, KEYFN_PRESET_PITCAM_BACK)) {
                    camera_Select(v, 9, false);
                    cv->cam_num = 9;
                    game_loop_flags &= ~GAME_LOOP_NO_HUD;
                }
            }
        }
    }
    /* note: behind the loop the original has a debug switch for the free camera, which two constant tests keep from ever
       running. Its first half would put special camera 1 at a paused game's craft, end the pause and set
       game_loop_free_camera, or go back from it to the player's camera; its second half would clear
       game_loop_camera_hold and set free_camera_game_running under the free camera, or the other way round. */
}

/* Makes special camera num viewport v's current one and updates it at once; nothing happens when it is that
   already. The old camera is switched off and lets go of its target, as do both cameras of a hand-off. With
   copy the new camera starts from the old one's matrix and at its own base speed, unless it is a cut scene's. */
void __cdecl camera_SelectSpecial(int v, int num, bool copy)
{
    camera *old;
    camera *cam;

    old = viewports[v].cam;
    cam = &special_cameras[v][num];
    if (old == cam)
        return;
    old->flags &= ~CAMERA_ACTIVE;
    if (old->type == CAM_HAND_OFF) {
        camera_ReleaseTarget(old->src);
        old->src->flags &= ~CAMERA_ACTIVE;
        camera_ReleaseTarget(old->dst);
        old->dst->flags &= ~CAMERA_ACTIVE;
    }
    camera_ReleaseTarget(old);
    viewports[v].cam = cam;
    cam->flags |= CAMERA_ACTIVE;
    if (!(cam->flags & CAMERA_CUT_SCENE) && copy) {
        cam->matrix = old->matrix;
        cam->pos.x = cam->matrix.pos[0];
        cam->pos.y = cam->matrix.pos[1];
        cam->pos.z = cam->matrix.pos[2];
        cam->speed = cam->base_speed;
        cam->max_speed = cam->base_speed;
    }
    camera_UpdatePosition(cam, SWITCH_STEP);
    camera_UpdateOrientation(&viewports[cam->viewport], cam, SWITCH_STEP);
    audio_ResetListener();
}

/* With the AT-ST cheat, loads the models of the AT-ST and of the X-wing's cockpit and creates the two objects
   in place of the craft the player chose; not on Taloraan, Calamari and the second bonus level. Returns
   nonzero when it did, and the caller then creates no craft. */
int __cdecl camera_CreateAtstPlayer(int v)
{
    float create_param[8];
    char name[80];
    player_info *player;

    if (!(current_game.Cheats[0] & CHEAT_PLAY_ATST))
        return cameras[v][0].num & 0x100; /* note: a bit of camera 0's number, which is 0 */
    switch (game_level) {
    case LEVEL_TALORAAN:
    case LEVEL_CALAMARI:
    case LEVEL_SILVER_BONUS:
        return cameras[v][0].num & 0x10; /* note: 0 likewise */
    }
    player = &players[v];
    player->craft.craft = CRAFT_XWING;
    sprintf(name, "imp_stuff/atst_hi");
    object_LoadHMTAndHOB(name, NULL, 0, 0);
    create_param[0] = 0.0f; /* the player's number, for cockpit_Handler; note: 0 whatever v is */
    message_CreateObject(rsmath_FooHandler, create_param, OBJ_UMEM_LARGE, PLAYER_PRIORITY);
    sprintf(name, "pl_crafts/c_xwg");
    object_LoadHMTAndHOB(name, NULL, 0, 0);
    player->craft.cockpit_id = message_CreateObject(cockpit_Handler, create_param, OBJ_UMEM_OWN, PLAYER_PRIORITY);
    return !(cameras[v][0].num & 8); /* note: and so 1 */
}

/* Resets and numbers all cameras of viewport v, makes camera 2 its current one and forgets the cable camera's
   target. */
void __cdecl camera_ResetViewport(int v)
{
    camera *cam;
    int num;

    viewports[v].cam = &cameras[v][2];
    for (num = 0; num < MAX_CAMERAS; num++) {
        cam = &cameras[v][num];
        cam->num = num;
        cam->viewport = v;
        camera_Reset(cam);
    }
    for (num = 0; num < MAX_SPECIAL_CAMERAS; num++) {
        cam = &special_cameras[v][num];
        cam->num = num;
        cam->viewport = v;
        camera_Reset(cam);
        cam->flags = CAMERA_SPECIAL;
    }
    audio_ResetListener();
    cable_cut_scene = false;
    cable_cam_target = NODE_NIL;
    hal_mtx_SetIdentity(&cable_cam_matrix);
}

/* Sets every field of the camera but num and viewport to its default: not active, CAM_FIXED at the
   origin without a rotation, no target group. A target group the camera has is forgotten, not freed. */
void __cdecl camera_Reset(camera *cam)
{
    cam->type = CAM_FIXED;
    cam->mode = CAMERA_MODE_FIXED;
    cam->flags = 0;
    hal_mtx_SetIdentity(&cam->matrix);
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->base_offset.x = 0.0f;
    cam->base_offset.y = 0.0f;
    cam->base_offset.z = 0.0f;
    cam->target_offset.x = 0.0f;
    cam->target_offset.y = 0.0f;
    cam->target_offset.z = 0.0f;
    cam->base_target_offset.x = 0.0f;
    cam->base_target_offset.y = 0.0f;
    cam->base_target_offset.z = 0.0f;
    cam->pos.x = 0.0f;
    cam->pos.y = 0.0f;
    cam->pos.z = 0.0f;
    cam->hpr.x = 0.0f;
    cam->hpr.y = 0.0f;
    cam->hpr.z = 0.0f;
    cam->src_matrix = &identity_matrix;
    cam->target_matrix = &identity_matrix;
    cam->target_hpr = NULL;
    cam->dist = 0.0f;
    cam->speed = 0.0f;
    cam->max_speed = 0.0f;
    cam->base_speed = 0.0f;
    cam->src = &cameras[0][0];
    cam->dst = &cameras[0][0];
    cam->elapsed = 0.0f;
    cam->duration = 1.0f;
    cam->delay = 0.0f;
    cam->pan = 0.0f;
    cam->pan_speed = 0.0f;
    cam->tilt = 0.0f;
    cam->dist_speed = 0.0f;
    cam->max_pan = 80.0f;
    cam->min_tilt = -45.0f;
    cam->max_tilt = 45.0f;
    cam->last_dt = 1.0f / 30.0f;
    cam->blend = 0.0f;
    cam->roll_factor = 0.075f;
    cam->field_0xb0 = 10.0f;
    cam->timer = 0.0f;
    cam->target_group = NODE_NIL;
    cam->name = NULL;
    cam->block_time = 0.0f;
    cam->clearance = 0.3515625f;
}

/* Starts viewport v on camera CAMERA_DROPPED, where the camera table has put it, and hands off to the
   camera the player has selected (cam_num), over one second after a delay of one second. With the Naboo
   starfighter it switches to that camera at once. */
void __cdecl camera_StartIntro(int v)
{
    camera *cam;

    cam = &cameras[v][CAMERA_DROPPED];
    cam->flags |= CAMERA_NO_SNAP;
    viewports[v].cam = cam;
    camera_UpdateOrientation(&viewports[v], cam, 0.0f);
    cam = &cameras[v][players[v].craft.cam_num];
    if (players[cam->viewport].craft.type == CRAFT_NABOO)
        camera_Select(v, cam->num, false);
    else
        camera_HandOff(v, viewports[v].cam, cam, &players[v].craft.matrix, 1.0f, 1.0f);
}

/* Sets up the 16 cameras of viewport v from table, which has a record for each, relative to the player's
   craft, and starts the intro (camera_StartIntro). scale goes from the table's units to the world's. num,
   the camera the player has selected, is only checked, and common is not read. The special cameras are
   reset, and the cable camera is off. */
void __cdecl camera_Setup(camera_desc *table, int v, obj_common *common, float scale, int num)
{
    hal_vec3 point;
    hal_vec3 offset;
    camera *cam;
    int i;

    /* note: v is used before it is checked */
    camera_ResetViewport(v);
    if (!(table != NULL))
        _assert("table != NULL", CAMERA_C_FILE, 3320);
    if (!(0 <= v))
        _assert("0 <= v", CAMERA_C_FILE, 3321);
    if (!(v < MAX_VIEWPORTS))
        _assert("v < MAX_VIEWPORTS", CAMERA_C_FILE, 3322);
    if (!(0 <= num))
        _assert("0 <= num", CAMERA_C_FILE, 3323);
    if (!(num < MAX_CAMERAS))
        _assert("num < MAX_CAMERAS", CAMERA_C_FILE, 3324);
    for (i = 0; i < MAX_CAMERAS; i++) {
        cam = &cameras[v][i];
        cam->mode = table->mode;
        cam->type = table->type;
        cam->flags = table->flags;
        cam->max_speed = table->speed;
        cam->base_speed = table->speed;
        cam->speed = table->speed;
        rsmath_ScaleVec(&cam->pos, scale, &table->pos);
        cam->matrix.pos[0] = cam->pos.x;
        cam->matrix.pos[1] = cam->pos.y;
        cam->matrix.pos[2] = cam->pos.z;
        /* note: the angles are scaled like the lengths */
        rsmath_ScaleVec(&cam->hpr, scale, &table->hpr);
        rsmath_ScaleVec(&cam->offset, scale, &table->offset);
        rsmath_ScaleVec(&cam->base_offset, scale, &table->offset);
        rsmath_ScaleVec(&cam->target_offset, scale, &table->target_offset);
        rsmath_ScaleVec(&cam->base_target_offset, scale, &table->target_offset);
        switch (cam->type) {
        case CAM_ATTACHED:
            cam->src_matrix = &players[v].craft.matrix;
            if (cam->mode != CAMERA_MODE_COCKPIT) {
                cam->target_matrix = &players[v].craft.matrix;
            } else {
                cam->target_matrix = NULL;
                cam->max_pan = cockpit_look_limits[players[v].craft.type].max_pan;
                cam->min_tilt = cockpit_look_limits[players[v].craft.type].min_tilt;
                /* note: not the craft's own max_tilt, which camera_UpdateLook takes */
                cam->max_tilt = 5.0f;
            }
            cam->target_hpr = &players[v].craft.hpr;
            cam->matrix = *cam->src_matrix;
            offset = cam->offset;
            hal_mtx_TransformPoint(&cam->matrix, &offset, &point);
            cam->matrix.pos[0] = point.x;
            cam->matrix.pos[1] = point.y;
            cam->matrix.pos[2] = point.z;
            cam->pos = point;
            if (cam->flags & CAMERA_FIXED_LOOK) {
                /* the table's angles as they are, in degrees */
                cam->pan = table->hpr.x;
                cam->tilt = table->hpr.y;
            }
            break;
        case CAM_LOOK_AT:
        case CAM_CHASE:
            if (cam->mode == CAMERA_MODE_LOCKED)
                cam->target_hpr = &players[v].craft.hpr;
            cam->speed = cam->max_speed;
            cam->src_matrix = &players[v].craft.matrix;
            cam->target_matrix = &players[v].craft.matrix;
            cam->matrix = *cam->target_matrix;
            /* note: a fixed factor here, not scale */
            rsmath_ScaleVec(&offset, 0.25f, &table->pos);
            hal_mtx_TransformPoint(&cam->matrix, &offset, &point);
            cam->matrix.pos[0] = point.x;
            cam->matrix.pos[1] = point.y;
            cam->matrix.pos[2] = point.z;
            cam->pos = point;
            break;
        default:
            cam->target_matrix = &identity_matrix;
            break;
        }
        switch (players[v].craft.type) {
        case CRAFT_SPEEDER:
            cam->roll_factor = 0.065f;
            break;
        case CRAFT_VWING:
            cam->roll_factor = 0.05f;
            break;
        default:
            cam->roll_factor = 0.075f;
            break;
        }
        camera_ClipToWorld(cam);
        table++;
    }
    camera_StartIntro(v);
    audio_ResetListener();
    cable_cut_scene = false;
    cable_cam_target = NODE_NIL;
    hal_mtx_SetIdentity(&cable_cam_matrix);
}

/* Sets up the cameras of viewport v from the camera table of a craft (type: CRAFT_...) and starts the intro
   to the camera the player has selected. common is only passed on. */
void __cdecl camera_SetupCraft(int v, int type, obj_common *common)
{
    if (!((0 <= v) && (v < MAX_VIEWPORTS)))
        _assert("(0 <= v) && (v < MAX_VIEWPORTS)", CAMERA_C_FILE, 3464);
    if (!(type < MAX_PLAYER_CRAFTS))
        _assert("type < MAX_PLAYER_CRAFTS", CAMERA_C_FILE, 3465);
    camera_Setup(craft_camera_tables[type], v, common, 0.046875f, players[v].craft.cam_num);
}

/* Switches the viewport of the craft cv to special camera SPECIAL_CAMERA_CRASH for the craft's explosion: at
   a random place 2.5 to 5.0 from the craft, which it looks at but does not follow. */
void __cdecl camera_StartExplosionCam(player_craft *cv)
{
    hal_matrix *craft_matrix;
    hal_vec3 fwd;
    camera *cam;

    craft_matrix = &players[cv->player].craft.matrix;
    cam = &special_cameras[cv->player][SPECIAL_CAMERA_CRASH];
    camera_Reset(cam);
    cam->flags = CAMERA_KEEP_SIGHT | CAMERA_SPECIAL | CAMERA_NO_ROLL | CAMERA_ACTIVE;
    cam->dist = 1.0f;
    cam->clearance = 1.5f;
    /* note: the craft's direction is not used here */
    fwd.x = craft_matrix->rot[2];
    fwd.y = craft_matrix->rot[5];
    fwd.z = craft_matrix->rot[8];
    cam->type = CAM_LOOK_AT;
    cam->mode = CAMERA_MODE_FIXED;
    cam->max_speed = 0.0f;
    cam->speed = 0.0f;
    cam->dist = (float)((RANDOM_UP_TO(10.0f) + 10.0) * 0.25);
    cam->dist_speed = 0.0f;
    cam->roll_factor = 0.075f;
    cam->pan = (float)RANDOM_UP_TO(360.0f);
    cam->pan_speed = 0.0f;
    cam->tilt = (float)RANDOM_UP_TO(60.0f);
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->base_offset = cam->offset;
    cam->matrix = viewports[cv->player].cam->matrix;
    cam->pos.x = cam->matrix.pos[0];
    cam->pos.y = cam->matrix.pos[1];
    cam->pos.z = cam->matrix.pos[2];
    camera_ClipToWorld(cam);
    cam->src_matrix = craft_matrix;
    cam->target_matrix = craft_matrix;
    cam->target_offset.x = 0.0f;
    cam->target_offset.y = 0.0f;
    cam->target_offset.z = 0.0f;
    cam->base_target_offset.x = 0.0f;
    cam->base_target_offset.y = 0.0f;
    cam->base_target_offset.z = 0.0f;
    /* places it at dist, pan and tilt, this once: its mode is not CAMERA_MODE_ORBIT */
    camera_UpdateOrbit(cam, 1.0f / 30.0f);
    camera_SelectSpecial(cv->player, SPECIAL_CAMERA_CRASH, false);
}

/* Switches the viewport of the craft cv, which has been shot down, to special camera SPECIAL_CAMERA_CRASH with
   one of four views of the falling craft, chosen at random; after a CAMERA_MODE_LOCKED camera it is always the
   chase. In three of four cases a cockpit view stays as it is, and nothing happens. */
void __cdecl camera_StartCrashCam(player_craft *cv)
{
    hal_quat quat;
    hal_matrix *craft_matrix;
    float sign; /* note: set in every view, and not used */
    ushort view;
    hal_vec3 pos;
    hal_vec3 fwd;
    hal_vec3 vec;
    camera *cam;

    if (viewports[cv->player].cam->mode != CAMERA_MODE_COCKPIT || (rand() & 3) == 0) {
        craft_matrix = &players[cv->player].craft.matrix;
        cam = &special_cameras[cv->player][SPECIAL_CAMERA_CRASH];
        camera_Reset(cam);
        cam->flags |= CAMERA_KEEP_SIGHT | CAMERA_SPECIAL | CAMERA_NO_ROLL | CAMERA_ACTIVE;
        cam->dist = 1.0f;
        cam->clearance = 1.5f;
        view = (ushort)(rand() & 3);
        if (viewports[cv->player].cam->mode == CAMERA_MODE_LOCKED)
            view = 3;
        fwd.x = craft_matrix->rot[2];
        fwd.y = craft_matrix->rot[5];
        fwd.z = craft_matrix->rot[8];
        switch (view) {
        default: /* 0: waits off the point the craft would reach in two seconds of level flight */
            /* note: only for a craft that flies toward -z. hpr is still 0 in the first update, which
               camera_SelectSpecial makes, so the camera looks along +z there: with a craft that flies toward
               +z it does not look against it, and CAMERA_STAY_NEAR pulls it to 2.5 from the craft */
            cam->type = CAM_LOOK_AT;
            cam->mode = CAMERA_MODE_FIXED;
            cam->flags |= CAMERA_KEEP_SIGHT | CAMERA_STAY_NEAR;
            cam->matrix = *craft_matrix;
            cam->target_offset.x = 0.0f;
            cam->target_offset.y = 0.0f;
            cam->target_offset.z = 0.0f;
            fwd.y = 0.0f;
            rsmath_Normalize(&fwd);
            rsmath_ScaleVec(&vec, cv->speed * 2.0f, &fwd);
            pos.x = craft_matrix->pos[0];
            pos.y = craft_matrix->pos[1];
            pos.z = craft_matrix->pos[2];
            pos.x = vec.x + pos.x;
            pos.y = vec.y + pos.y;
            pos.z = vec.z + pos.z;
            /* from there 1.0 to 2.0 on, in a level direction at most 90 degrees off the craft's */
            hal_quat_SetCardinalAxisAngle(&quat, CARDINAL_AXIS_Y, RANDOM_SPREAD(90.0f));
            fwd.y = 0.0f;
            rsmath_Normalize(&fwd);
            rsmath_ScaleVec(&fwd, (float)(RANDOM_UP_TO(1.0f) + 1.0), &fwd);
            hal_quat_RotateVector(&quat, &fwd, &vec);
            pos.x = vec.x + pos.x;
            pos.y = vec.y + pos.y;
            pos.z = vec.z + pos.z;
            cam->matrix.pos[0] = pos.x;
            cam->matrix.pos[1] = pos.y;
            cam->matrix.pos[2] = pos.z;
            camera_ClipToWorld(cam);
            sign = 0.0f;
            break;
        case 1: /* circles the craft and closes in */
            cam->type = CAM_LOOK_AT;
            cam->mode = CAMERA_MODE_ORBIT;
            cam->dist = (float)((RANDOM_UP_TO(10.0f) + 10.0) * 0.25);
            cam->dist_speed = -0.125f;
            cam->pan = (float)RANDOM_UP_TO(360.0f);
            if (RANDOM_UP_TO(1.0f) < 0.5)
                cam->pan_speed = 45.0f;
            else
                cam->pan_speed = -45.0f;
            cam->tilt = 45.0f;
            cam->offset.x = 0.0f;
            cam->offset.y = 0.0f;
            cam->offset.z = 0.0f;
            sign = -1.0f;
            cam->matrix = viewports[cv->player].cam->matrix;
            break;
        case 2: /* goes along with the craft at a fixed distance, pan and tilt */
            cam->type = CAM_LOOK_AT;
            cam->mode = CAMERA_MODE_ORBIT;
            cam->max_speed = 5.0f;
            cam->speed = 5.0f;
            cam->dist = (float)((RANDOM_UP_TO(10.0f) + 10.0) * 0.25);
            cam->dist_speed = 0.0f;
            cam->roll_factor = 0.075f;
            cam->flags |= CAMERA_KEEP_SIGHT;
            cam->pan = (float)RANDOM_UP_TO(360.0f);
            cam->pan_speed = 0.0f;
            if (RANDOM_UP_TO(1.0f) < 0.5)
                cam->pan = -cam->pan;
            cam->tilt = (float)RANDOM_UP_TO(60.0f);
            cam->offset.x = 0.0f;
            cam->offset.y = 0.0f;
            cam->offset.z = 0.0f;
            sign = -1.0f;
            cam->matrix = viewports[cv->player].cam->matrix;
            break;
        case 3: /* chases the craft, from behind and above */
            cam->type = CAM_CHASE;
            cam->mode = CAMERA_MODE_ROLL;
            cam->max_speed = 6.0f;
            cam->speed = 6.0f;
            cam->dist = 0.625f;
            cam->dist_speed = 0.0f;
            cam->offset.x = RANDOM_SPREAD(3.0f) * 0.25f;
            cam->offset.y = -0.375f;
            cam->offset.z = -0.75f;
            cam->roll_factor = 0.05f;
            sign = 1.0f;
            cam->matrix = viewports[cv->player].cam->matrix;
            break;
        }
        if (viewports[cv->player].cam->mode == CAMERA_MODE_COCKPIT
            || viewports[cv->player].cam->mode == CAMERA_MODE_FIXED
            || (viewports[cv->player].cam->flags & CAMERA_SPECIAL) != 0)
            sign = 0.0f;
        cam->pos.x = cam->matrix.pos[0];
        cam->pos.y = cam->matrix.pos[1];
        cam->pos.z = cam->matrix.pos[2];
        cam->base_offset = cam->offset;
        camera_ClipToWorld(cam);
        cam->src_matrix = craft_matrix;
        cam->target_matrix = craft_matrix;
        cam->target_offset.x = 0.0f;
        cam->target_offset.y = 0.0f;
        cam->target_offset.z = 0.0f;
        cam->base_target_offset.x = 0.0f;
        cam->base_target_offset.y = 0.0f;
        cam->base_target_offset.z = 0.0f;
        cam->clearance = 0.3515625f;
        cam->base_speed = cam->max_speed;
        cam->target_hpr = NULL;
        cam->last_dt = 0.0f;
        camera_SelectSpecial(cv->player, SPECIAL_CAMERA_CRASH, false);
    }
}

/* Moves cable_cam_matrix, which the cable camera of viewport v chases, along with the player's craft: the
   craft's rotation, at a point above and ahead of the craft, moved from there 2.0 away from the camera's target
   on the level and 0.25 up. Nothing happens when that camera is not active, or while the cable's cut scene is
   requested or runs. dt is not read. */
void __cdecl camera_UpdateCableCam(int v, float dt)
{
    camera *cam;
    hal_vec3 point;
    hal_vec3 target;
    hal_vec3 dir;

    if (cable_cut_scene)
        return;
    cam = &special_cameras[v][SPECIAL_CAMERA_CABLE];
    if (!(cam->flags & CAMERA_ACTIVE))
        return;
    *cam->src_matrix = players[v].craft.matrix;
    point.x = 0.0f;
    point.y = -1.0f;
    point.z = 0.75f;
    hal_mtx_TransformPoint(cam->src_matrix, &point, &point);
    target.x = cam->target_matrix->pos[0];
    target.y = cam->target_matrix->pos[1];
    target.z = cam->target_matrix->pos[2];
    point.x -= target.x;
    point.y -= target.y;
    point.z -= target.z;
    dir = point;
    dir.y = 0.0f;
    rsmath_Normalize(&dir);
    rsmath_ScaleVec(&dir, 2.0f, &dir);
    dir.x = point.x + dir.x;
    dir.y = point.y + dir.y;
    dir.z = point.z + dir.z;
    point.x = target.x + dir.x;
    point.y = target.y + dir.y;
    point.z = target.z + dir.z;
    point.y -= 0.25f;
    cable_cam_matrix.pos[0] = point.x;
    cable_cam_matrix.pos[1] = point.y;
    cable_cam_matrix.pos[2] = point.z;
}

/* Asks the game loop for the cut scene of the tow cable (camera_SetupCableView). Nothing happens unless the
   game is being played, nor while viewport v shows a special camera other than the cable camera. */
void __cdecl camera_RequestCableCam(int v)
{
    if (game_loop_state != GAME_LOOP_PLAYING)
        return;
    if ((viewports[v].cam->flags & CAMERA_SPECIAL) && viewports[v].cam->num != SPECIAL_CAMERA_CABLE)
        return;
    cable_cut_scene = true;
    cut_scene_camera_name = cable_cam_name;
    game_loop_pending |= GAME_LOOP_REQUEST_CUT_SCENE;
}

/* Sets up the cable camera of viewport v, which chases the player's craft (cable_cam_matrix) and looks at the
   object target_id, and hands off to it over one second; during another hand-off it switches at once. target_id
   has to be an object's; when that has no instance, the camera is only reset. */
void __cdecl camera_StartCableCam(int v, ushort target_id)
{
    camera *cam;
    message_obj *obj;
    object_inst *inst;

    if (!(target_id != NODE_NIL))
        _assert("target_id != NODE_NIL", CAMERA_C_FILE, 3857);
    cam = &special_cameras[v][SPECIAL_CAMERA_CABLE];
    camera_Reset(cam);
    obj = message_GetObject(target_id);
    if (!(obj != NULL))
        _assert("obj != NULL", CAMERA_C_FILE, 3865);
    inst = obj->inst;
    if (inst == NULL)
        return;
    cam->target_group = message_CreateWatchGroup(NODE_NIL, target_id);
    cam->flags = CAMERA_SPECIAL | CAMERA_NO_ROLL | CAMERA_ACTIVE;
    cam->target_matrix = &inst->parts[0].matrix;
    cam->src_matrix = &cable_cam_matrix;
    cam->offset.x = 0.0f;
    cam->offset.y = 0.0f;
    cam->offset.z = 0.0f;
    cam->base_offset = cam->offset;
    cam->target_offset.x = 0.0f;
    cam->target_offset.y = -7.5f;
    cam->target_offset.z = 0.0f;
    cam->base_target_offset = cam->target_offset;
    cam->target_hpr = NULL;
    cam->blend = 0.0f;
    cam->last_dt = 0.0f;
    cam->timer = 0.0f;
    cable_cut_scene = false;
    cable_cam_target = target_id;
    camera_UpdateCableCam(v, 0.0f);
    cam->type = CAM_CHASE;
    cam->mode = CAMERA_MODE_ROLL;
    cam->dist = 0.5f;
    cam->dist_speed = 0.0f;
    cam->speed = 0.0f;
    cam->max_speed = 3.5f;
    cam->base_speed = 3.5f;
    cam->clearance = 0.3515625f;
    cam->matrix = viewports[v].cam->matrix;
    rsmath_DecomposeMatrix(&cam->matrix, &cam->pos, &cam->hpr);
    if (viewports[v].cam->type == CAM_HAND_OFF)
        camera_SelectSpecial(v, SPECIAL_CAMERA_CABLE, true);
    else
        camera_HandOff(v, viewports[v].cam, cam, NULL, 1.0f, 0.0f);
}

/* Switches viewport v to its cut-scene camera, set up from the camera record called name, which the level has to
   have: its position, angles and duration, and the object it looks at, if it names one that exists. While
   cable_cut_scene is set and the current camera is not a cut scene's, the camera shows the tow cable's target
   instead (camera_SetupCableView), and no record is looked up. name is kept, not copied; camera_NextCutScene gets
   it when the camera's time is up. The secondary weapons are stopped first, and nothing else happens in a state
   of the game loop other than playing and cut scene. */
void __cdecl camera_StartCutScene(int v, char *name)
{
    camera *cam;
    l3d_camera *cp;
    hal_vec3 pos;
    char *target_name;
    l3d_object *target_rec;
    ushort target_id;
    message_obj *target_obj;
    object_inst *inst;

    cp = NULL;
    weapons2_Stop();
    if (game_loop_state != GAME_LOOP_PLAYING && game_loop_state != GAME_LOOP_CUT_SCENE)
        return;
    cam = &special_cameras[v][SPECIAL_CAMERA_CUT_SCENE];
    if (viewports[v].cam->flags & CAMERA_CUT_SCENE)
        cable_cut_scene = false;
    camera_Reset(cam);
    cam->flags = CAMERA_CUT_SCENE | CAMERA_SPECIAL | CAMERA_NO_ROLL | CAMERA_ACTIVE;
    if (!cable_cut_scene) {
        cp = l3d_Find(name);
        if (!(cp != NULL))
            _assert("cp != NULL", CAMERA_C_FILE, 4078);
        cam->pos = cp->position;
        rsmath_MakeRotationMatrix(&cam->matrix, 0.0f, 0.0f, 0.0f);
        hal_mtx_RotateX(&cam->matrix, cp->rotation.x);
        hal_mtx_RotateY(&cam->matrix, cp->rotation.y);
        hal_mtx_RotateZ(&cam->matrix, cp->rotation.z);
        cam->matrix.pos[0] = cam->pos.x;
        cam->matrix.pos[1] = cam->pos.y;
        cam->matrix.pos[2] = cam->pos.z;
        /* only the angles are wanted: pos is not read again */
        rsmath_DecomposeMatrix(&cam->matrix, &pos, &cam->hpr);
        camera_ClipToWorld(cam);
        cam->timer = cp->Duration;
        /* the record's name offsets count from its start; "-" stands for no name */
        target_name = (char *)cp + cp->TargetNameOffset;
        if (*target_name != '-') {
            target_rec = l3d_Find(target_name);
            if (target_rec != NULL) {
                target_id = target_rec->ID;
                if (target_id != NODE_NIL) {
                    target_obj = message_GetObject(target_id);
                    inst = target_obj->inst;
                    if (inst != NULL) {
                        cam->target_matrix = &inst->parts[0].matrix;
                        cam->offset.x = 0.0f;
                        cam->offset.y = 0.0f;
                        cam->offset.z = 0.0f;
                        cam->target_offset.x = 0.0f;
                        cam->target_offset.y = 0.0f;
                        cam->target_offset.z = 0.0f;
                        cam->base_target_offset.x = 0.0f;
                        cam->base_target_offset.y = 0.0f;
                        cam->base_target_offset.z = 0.0f;
                        cam->type = CAM_LOOK_AT;
                        cam->mode = CAMERA_MODE_FIXED;
                        cam->target_group = message_CreateWatchGroup(NODE_NIL, target_id);
                    }
                }
            }
        }
    } else {
        camera_SetupCableView(v, cam);
    }
    camera_SelectSpecial(v, SPECIAL_CAMERA_CUT_SCENE, false);
    cam->name = name;
}

/* Makes cam, the cut-scene camera of viewport v, a view of the object the cable camera looks at
   (cable_cam_target), for seven seconds: from above or from its own height, at random, and from one side or the
   other. With no such object, or one without an instance, cam is left with the current camera's place, flags and
   matrices. While the viewport shows a special camera other than the cable camera, cam stays as it is and
   cable_cut_scene is cleared. */
void __cdecl camera_SetupCableView(int v, camera *cam)
{
    float side;
    hal_vec3 offset; /* in the target's own coordinates, as target_offset is */
    message_obj *obj;
    object_inst *inst;

    if ((viewports[v].cam->flags & CAMERA_SPECIAL) && viewports[v].cam->num != SPECIAL_CAMERA_CABLE) {
        cable_cut_scene = false;
        return;
    }
    if (!(v >= 0))
        _assert("v >= 0", CAMERA_C_FILE, 3957);
    if (!(v < MAX_VIEWPORTS))
        _assert("v < MAX_VIEWPORTS", CAMERA_C_FILE, 3958);
    /* cam takes over the current camera's target group */
    *cam = *viewports[v].cam;
    viewports[v].cam->target_group = NODE_NIL;
    cam->num = SPECIAL_CAMERA_CUT_SCENE;
    cam->type = CAM_LOOK_AT;
    cam->mode = CAMERA_MODE_FIXED;
    cam->timer = 7.0f;
    cam->speed = 0.0f;
    cam->max_speed = 0.0f;
    if (RANDOM_UP_TO(1.0f) > 0.5) {
        side = 37.5f;
        if (RANDOM_UP_TO(1.0f) > 0.5)
            side *= -1.0f;
        offset.x = side;
        offset.y = -100.0f;
        offset.z = 150.0f;
        cam->target_offset.x = 0.0f;
        cam->target_offset.y = 0.0f;
        cam->target_offset.z = 0.0f;
    } else {
        side = 50.0f;
        if (RANDOM_UP_TO(1.0f) > 0.5)
            side *= -1.0f;
        offset.x = side;
        offset.y = 0.0f;
        offset.z = 112.5f;
        cam->target_offset.x = 0.0f;
        cam->target_offset.y = -12.5f;
        cam->target_offset.z = 50.0f;
    }
    if (cable_cam_target == NODE_NIL)
        return;
    obj = message_GetObject(cable_cam_target);
    inst = obj->inst;
    if (inst == NULL)
        return;
    cam->flags = CAMERA_CUT_SCENE | CAMERA_SPECIAL | CAMERA_NO_ROLL | CAMERA_ACTIVE;
    cam->target_matrix = &inst->parts[0].matrix;
    hal_mtx_TransformPoint(cam->target_matrix, &offset, &cam->pos);
    cam->base_target_offset = cam->target_offset;
    cam->src_matrix = NULL;
    cam->target_hpr = NULL;
    cam->matrix.pos[0] = cam->pos.x;
    cam->matrix.pos[1] = cam->pos.y;
    cam->matrix.pos[2] = cam->pos.z;
    camera_ClipToWorld(cam);
}

/* Goes on from the cut-scene camera record called name, whose time is up, to the record it names as the next
   one: another camera is requested, and all else asks for the end of the cut scene: a restart point, whose
   position the craft of player v gets, a player start, with which craft_PlaceAtStart puts the craft at the
   level's start, a record of another kind, no next record, and a name of NULL. The current camera's target
   group is freed in every case. */
void __cdecl camera_NextCutScene(int v, char *name)
{
    char *next_name;
    l3d_camera *cp;
    player_craft *cv;
    l3d_object *pp;
    l3d_object *gp;

    next_name = NULL;
    cp = NULL;
    cv = &players[v].craft;
    pp = NULL;
    camera_ReleaseTarget(viewports[v].cam);
    if (name != NULL) {
        cp = l3d_Find(name);
        /* note: cp is not checked, so the level has to have the record. No level has one called cable_cam_name:
           NULL is read here when the tow cable's cut scene lasts its seven seconds, which the walker's fall
           can prevent (atat_Handler asks for the end when it is over) */
        next_name = (char *)cp + cp->NextNameOffset;
    }
    if (name != NULL && *next_name != '-' && *next_name != '\0') {
        gp = l3d_Find(next_name);
        if (!(gp != NULL))
            _assert("gp != NULL", CAMERA_C_FILE, 4207);
        switch (gp->BaseType) {
        case L3D_TYPE_RESTART_POINT:
            /* GameLoop_EndCutScene puts the craft at the restart point nearest this position */
            pp = gp;
            cv->common.pos.x = pp->position.x;
            cv->common.pos.y = pp->position.y;
            cv->common.pos.z = pp->position.z;
            game_loop_pending |= GAME_LOOP_REQUEST_END_CUT_SCENE;
            break;
        case L3D_TYPE_PLAYER_START:
            trails_Clear(0);
            craft_PlaceAtStart(cv, NULL);
            game_loop_pending |= GAME_LOOP_REQUEST_END_CUT_SCENE;
            break;
        case L3D_TYPE_CAMERA:
            cut_scene_camera_name = next_name;
            game_loop_pending |= GAME_LOOP_REQUEST_CUT_SCENE;
            break;
        default:
            game_loop_pending |= GAME_LOOP_REQUEST_END_CUT_SCENE;
            break;
        }
    } else {
        game_loop_pending |= GAME_LOOP_REQUEST_END_CUT_SCENE;
    }
}

/* Drops viewport v's current camera and sets the cameras up again for the player's craft, with the intro. */
void __cdecl camera_ResetCraft(int v)
{
    viewports[v].cam->flags &= ~CAMERA_ACTIVE;
    camera_ReleaseTarget(viewports[v].cam);
    camera_SetupCraft(v, players[v].craft.type, &players[v].craft.common);
}

/* Empties the lists of nodes and layers that the objects add themselves to when a frame is drawn:
   main_viewport's when there is one viewport, else every viewport's. */
void __cdecl camera_ClearViewLists(void)
{
    int v;
    camera_viewport *mv;

    if (num_viewports == 1) {
        main_viewport->view.nodes = NULL;
        main_viewport->view.back_layers = NULL;
        main_viewport->view.front_layers = NULL;
        main_viewport->lists[3] = NULL;
        main_viewport->lists[2] = NULL;
        main_viewport->lists[1] = NULL;
        main_viewport->lists[0] = NULL;
    } else {
        for (v = 0; v < MAX_VIEWPORTS; v++) {
            mv = &viewports[v];
            mv->view.nodes = NULL;
            mv->view.back_layers = NULL;
            mv->view.front_layers = NULL;
            mv->lists[3] = NULL;
            mv->lists[2] = NULL;
            mv->lists[1] = NULL;
            mv->lists[0] = NULL;
        }
    }
}

/* Moves the cameras on by dt seconds and takes each active viewport's view from its current camera. */
void __cdecl camera_Update(float dt)
{
    int v;
    camera_viewport *mv;

    camera_UpdateCameras(dt);
    for (v = 0; v < MAX_VIEWPORTS; v++) {
        mv = &viewports[v];
        if (mv->active)
            camera_SetView(&mv->view, mv->cam);
    }
}

/* Draws each active viewport's lists, one over the other: lists[0] (the sky), lists[1] (the ground and the
   shadows), the view's own nodes, lists[2] (the cockpit), and lists[3] with the layers. The view keeps its
   matrix and its clip planes; its nodes are lists[3] afterwards. */
void __cdecl camera_DrawViewports(void)
{
    int v;
    camera_viewport *mv;
    hal_node *old_nodes;
    layer *old_front;
    layer *old_back;
    float old_near;
    float old_far;
    hal_matrix old_matrix;

    for (v = 0; v < MAX_VIEWPORTS; v++) {
        mv = &viewports[v];
        if (mv->active) {
            /* for two kinds of card the whole view is cleared on every level. For the others nothing is on
               Taloraan, and elsewhere the rectangles that the drawing has put into clear_rects; without any,
               the whole view on Kile II and nothing on the other levels */
            if (hal_GetCardType() & 3) {
                hal_SetClearRects(NULL);
                hal_EnableClear(true);
            } else if (game_level == LEVEL_TALORAAN) {
                hal_EnableClear(false);
            } else if (mv->clear_rects.num == 0) {
                if (game_level == LEVEL_KILE) {
                    hal_SetClearRects(NULL);
                    hal_EnableClear(true);
                } else {
                    hal_EnableClear(false);
                }
            } else {
                hal_SetClearRects(&mv->clear_rects);
                hal_EnableClear(true);
            }
            old_nodes = mv->view.nodes;
            mv->view.nodes = mv->lists[0];
            old_front = mv->view.front_layers;
            old_back = mv->view.back_layers;
            mv->view.back_layers = NULL;
            mv->view.front_layers = NULL;
            hal_DrawView(&mv->view);
            hal_FlushLists();
            hal_EnableClear(false);
            mv->view.nodes = mv->lists[1];
            mv->view.back_layers = NULL;
            mv->view.front_layers = NULL;
            hal_DrawView(&mv->view);
            hal_FlushLists();
            hal_EnableClear(false);
            mv->view.nodes = old_nodes;
            hal_DrawView(&mv->view);
            mv->view.nodes = mv->lists[2];
            if (mv->view.nodes != NULL) {
                /* the cockpit has its own clip planes, and so a cleared depth buffer */
                hal_FlushLists();
                old_near = mv->view.near_clip;
                old_far = mv->view.far_clip;
                cockpit_GetClipPlanes(&mv->view.near_clip, &mv->view.far_clip);
                hal_EnableClear(true);
                hal_EnableColorClear(false);
                hal_EnableDepthClear(true);
                hal_SetClearRects(NULL);
                hal_DrawView(&mv->view);
                hal_EnableColorClear(true);
                hal_EnableClear(false);
                mv->view.near_clip = old_near;
                mv->view.far_clip = old_far;
            }
            hal_FlushLists();
            /* the last list and the layers do not move with the camera */
            mv->view.front_layers = old_front;
            mv->view.back_layers = old_back;
            mv->view.nodes = mv->lists[3];
            old_matrix = mv->view.matrix;
            hal_mtx_SetIdentity(&mv->view.matrix);
            hal_DrawView(&mv->view);
            mv->view.matrix = old_matrix;
        }
    }
}
