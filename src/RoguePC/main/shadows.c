#include "rs3d_decls.h"

/* shadows.c: the shadows under craft, vehicles and troopers, and the marks that explosions, shots and
   crushed or crashed objects leave on the ground. A shadow is an image on a small mesh of 3 x 3 points, each
   laid on the terrain, that belongs to the object which casts it and is drawn along with that; it is shifted
   along the direction of the terrain's first light as the object rises, and fades with the object's height,
   and also while the terrain hides it from the camera, which a few rays a frame find out. A mark is a shadow
   with an object of its own, one that stays until it is too far from the view, or one that fades away in two
   seconds. The images are loaded by type, some with the level's models and the rest when first used, and
   their materials are kept in shadows_materials. */

/* no material: hal_CreateMaterial's failure, and here a type whose texture is not loaded yet */
#ifndef HAL_MATERR
#define HAL_MATERR 0xffff
#endif
#ifndef HAL_MATERIAL_TEXTURED
#define HAL_MATERIAL_TEXTURED 0x1
#endif
#ifndef HAL_FORMAT_VALUE_ALPHA
#define HAL_FORMAT_VALUE_ALPHA 0x2000 /* the texel's value is its alpha */
#endif

/* hal_mesh.format */
#ifndef HAL_MESH_FLOAT_VERTICES
#define HAL_MESH_FLOAT_VERTICES 0x1
#endif
#ifndef HAL_MESH_NO_DEPTH_WRITE
#define HAL_MESH_NO_DEPTH_WRITE 0x20000
#endif
#ifndef HAL_MESH_NO_DEPTH_TEST
#define HAL_MESH_NO_DEPTH_TEST 0x40000
#endif
#ifndef HAL_MESH_UNLIT
#define HAL_MESH_UNLIT 0x100000
#endif
#ifndef HAL_MESH_DITHER_SHIFT
#define HAL_MESH_DITHER_SHIFT 22
#endif

/* The types of shadow: the index of an image in pl_crafts/shadows_TM and of its material in
   shadows_materials. */
#ifndef SHADOW_TYPE_MASK
#define SHADOW_TYPE_MASK 0xf
#endif
#ifndef SHADOW_TYPE_FALCON
#define SHADOW_TYPE_FALCON 5
#endif
#ifndef SHADOW_TYPE_MARK
#define SHADOW_TYPE_MARK 12 /* what the marks on the ground are created with */
#endif
#ifndef SHADOW_TYPES
#define SHADOW_TYPES 14
#endif

/* texture coordinates, 4.12 fixed point: the middle and the far edge of the image */
#ifndef HAL_UV_HALF
#define HAL_UV_HALF 0x800
#endif
#ifndef HAL_UV_ONE
#define HAL_UV_ONE 0x1000
#endif

#ifndef SHADOW_ALPHA_MAX
#define SHADOW_ALPHA_MAX 255
#endif
#ifndef SHADOW_ALPHA_STEP
#define SHADOW_ALPHA_STEP 32 /* the change of the alpha in 1/30 second */
#endif
#ifndef SHADOW_RAYS_PER_FRAME
#define SHADOW_RAYS_PER_FRAME 3
#endif

#ifndef MSG_NEW
#define MSG_NEW 1
#endif
#ifndef MSG_DELETE
#define MSG_DELETE 2
#endif
#ifndef MSG_UPDATE
#define MSG_UPDATE 3
#endif
#ifndef MSG_DRAW
#define MSG_DRAW 4
#endif

#ifndef OBJ_UMEM_SMALL
#define OBJ_UMEM_SMALL 0x1
#endif

/* An index into group_ids: effects, static objects and wrecks, which GameLoop_Run sends MSG_UPDATE and
   MSG_DRAW. */
#ifndef GROUP_EFFECTS
#define GROUP_EFFECTS 10
#endif
/* An index into group_ids: what GameLoop_Run sends MSG_DRAW and no MSG_UPDATE. */
#ifndef GROUP_DRAWN_ONLY
#define GROUP_DRAWN_ONLY 26
#endif

/* Loads the image of a shadow type from pl_crafts/shadows_TM and creates its material, unless the
   type has one. A load also brings in each of the types 9 to 12 that has none yet. */
void __cdecl shadows_Load(int type)
{
    shadow_image *images;
    shadow_image *image;
    int i;
    hal_material_desc desc;

    if (shadows_materials[type] != HAL_MATERR) {
        return;
    }
    images = data_LoadResource("pl_crafts/shadows_TM");
    /* note: where hal_CreateMaterial fails for one of the types 9 to 12, this never ends */
    while (true) {
        image = images;
        for (i = 0; i < type; i++) {
            /* the next image, at a multiple of four */
            image = (shadow_image *)(((int)image + image->size + 7) & ~3);
        }
        hal_helper_RelocateTexInfo(&image->tex, (int)&image->tex);
        image->tex.format |= HAL_FORMAT_VALUE_ALPHA;
        desc.flags = HAL_MATERIAL_TEXTURED;
        desc.name[0] = '\0';
        shadows_materials[type] = hal_CreateMaterial(&desc, &image->tex, true);

        type = 9;
        if (shadows_materials[type] == HAL_MATERR) {
            continue;
        }
        type = 10;
        if (shadows_materials[type] == HAL_MATERR) {
            continue;
        }
        type = 11;
        if (shadows_materials[type] == HAL_MATERR) {
            continue;
        }
        type = 12;
        if (shadows_materials[type] == HAL_MATERR) {
            continue;
        }
        break;
    }
    gsys_free(images);
}

/* Allocates a shadow of the given half sizes, across (size_x) and along (size_z) its object, with
   the image of type's low four bits, which it loads where needed. The caller frees it with
   gsys_free, and may change the defaults set here. */
shadow * __cdecl shadows_Create(float size_x, float size_z, ushort type)
{
    shadow *sv;

    sv = gsys_malloc(sizeof(shadow), 0);
    if (sv == NULL) {
        _assert("sv != NULL", "D:\\Scoundrel\\Code\\RoguePC\\src\\main\\shadows.c", 232);
    }
    shadows_Load(type & SHADOW_TYPE_MASK);
    shadows_InitMesh(sv, 1.0f, 1.0f, shadows_materials[type & SHADOW_TYPE_MASK]);
    sv->size_x = size_x;
    sv->size_z = size_z;
    sv->dir_offset = 0.0f;
    sv->side_offset = 0.0f;
    sv->fade_dist = 2.0f;
    sv->opacity = 1.0f;
    sv->light_shift = 0.5f;
    sv->ray_wait = 0;
    sv->alpha = SHADOW_ALPHA_MAX;
    return sv;
}

/* Links a shadow's node, mesh and face list together and fills its four faces from
   shadows_face_template with the material mat_id. The vertices and the node's matrix are left to
   shadows_Draw. */
void __cdecl shadows_InitMesh(shadow *sv, float unused1, float unused2, ushort mat_id)
{
    sv->part.next = sv->part.prev = sv->part.parent = sv->part.child = NULL;
    sv->part.meshes = &sv->mesh;
    sv->part.field_0x14 = 0;

    sv->mesh.next = sv->mesh.prev = NULL;
    sv->mesh.instance_of = NULL;
    /* 0x2000000: 1 in the field 0xe000000, which the marks' handlers set to 4 */
    sv->mesh.format = 0x2000000 | (2 << HAL_MESH_DITHER_SHIFT) | HAL_MESH_UNLIT | HAL_MESH_NO_DEPTH_TEST |
                      HAL_MESH_NO_DEPTH_WRITE | HAL_MESH_FLOAT_VERTICES;
    sv->mesh.fixed_depth = 0.0f;
    sv->mesh.lights = NULL;
    sv->mesh.vertex_num = 9;
    sv->mesh.num_normals = 0;
    sv->mesh.list.face = &sv->facelist;
    sv->mesh.vertices = sv->vertices;
    sv->mesh.normals = NULL;
    hal_InitMesh(&sv->mesh);

    sv->facelist.next = sv->facelist.prev = NULL;
    sv->facelist.faces = sv->faces;
    sv->facelist.face_num = 4;

    gsys_memcpy(sv->faces, shadows_face_template, sizeof(sv->faces));
    sv->faces[0].material = sv->faces[1].material = sv->faces[2].material = sv->faces[3].material =
        (uint)mat_id << 16;

    /* The template mirrors an image of a shadow's half at the middle line. These two images hold the
       whole shadow: half of the image lies at the middle line, its far edge at the right side. */
    if (mat_id == shadows_materials[SHADOW_TYPE_FALCON] || mat_id == shadows_materials[SHADOW_TYPE_MARK]) {
        sv->faces[0].uv[4] = sv->faces[0].uv[6] = sv->faces[1].uv[0] = sv->faces[1].uv[2] =
            sv->faces[2].uv[4] = sv->faces[2].uv[6] = sv->faces[3].uv[0] = sv->faces[3].uv[2] = HAL_UV_HALF;
        sv->faces[1].uv[4] = sv->faces[1].uv[6] = sv->faces[3].uv[4] = sv->faces[3].uv[6] = HAL_UV_ONE;
    }
}

/* Updates a shadow for one frame and links it into list.
   common: the object that casts it; the shadow is laid on the terrain below, moved along the first
   terrain light by the object's height times sv->light_shift, and fades with that height, down to
   nothing at sv->fade_dist. NULL: the shadow keeps the place and shape an earlier call gave it.
   list, view: with a list, nothing happens while the shadow is outside the view. With list NULL the
   view is not read, and the shadow is updated but not linked.
   Now and then a ray to the first viewport's camera finds whether the terrain hides the shadow: it
   fades out while it does and in again after. Nothing is built or linked while the alpha is 0 or the
   object is higher than sv->fade_dist. */
void __cdecl shadows_Draw(hal_node **list, hal_view *view, obj_common *common, shadow *sv)
{
    hal_vec3 pos;
    hal_vec3 to_camera;
    hal_vec3 *light_dir;
    float shift;
    float fade;
    float opacity;
    short alpha_step;

    if (common != NULL) {
        pos.x = common->pos.x + common->dir.x * sv->dir_offset +
                (common->down.y * common->dir.z - common->down.z * common->dir.y) * sv->side_offset;
        pos.z = common->pos.z + common->dir.z * sv->dir_offset +
                (common->down.x * common->dir.y - common->down.y * common->dir.x) * sv->side_offset;
        pos.y = hmap_GetHeight(pos.x, pos.z, &hmap_reserved, NULL);
        light_dir = &world_hmap.lights[0]->dir;
        shift = (pos.y - common->pos.y) * sv->light_shift;
        pos.x += light_dir->x * shift;
        pos.z += light_dir->z * shift;
        pos.y = hmap_GetHeight(pos.x, pos.z, &hmap_reserved, NULL);
    } else {
        pos.x = sv->part.matrix.pos[0];
        pos.y = sv->part.matrix.pos[1];
        pos.z = sv->part.matrix.pos[2];
    }

    if (list != NULL && !hal_IsSphereVisible(view, NULL, &pos, 1.0f, NULL)) {
        return;
    }

    /* the original counts the drawn frames here, and changes the alpha by the whole step in each, however short
       it is */
    sv->ray_wait = (short)(sv->ray_wait - frame_time_Count(frame_time_GetStep()));
    if (sv->ray_wait <= 0) {
        if (shadows_ray_frame != game_frame_count) {
            shadows_ray_frame = game_frame_count;
            shadows_ray_count = 0;
        }
        if (shadows_ray_count < SHADOW_RAYS_PER_FRAME) {
            shadows_ray_count++;
            to_camera.x = viewports[0].cam->matrix.pos[0] - pos.x;
            to_camera.y = viewports[0].cam->matrix.pos[1] - pos.y;
            to_camera.z = viewports[0].cam->matrix.pos[2] - pos.z;
            /* the alpha's sign is the direction it goes in: up to the maximum, or from below up to 0 */
            if (hmap_CastRay(&pos, &to_camera, &hmap_reserved, NULL)) {
                sv->alpha = (short)-FUN_0059f320(sv->alpha);
            } else if (sv->alpha <= 0) {
                sv->alpha = (sv->alpha == 0) ? 1 : -sv->alpha;
            }
            sv->ray_wait = (rand() & 7) + 4;
        } else {
            sv->ray_wait = rand() & 7;
        }
    }

    if (sv->alpha == 0) {
        return;
    }
    alpha_step = (short)frame_time_Whole(SHADOW_ALPHA_STEP * 30.0f, frame_time_GetStep());
    if (sv->alpha < 0) {
        sv->alpha += alpha_step;
        if (sv->alpha >= 0) {
            sv->alpha = 0;
        }
    } else {
        sv->alpha += alpha_step;
        if (sv->alpha > SHADOW_ALPHA_MAX) {
            sv->alpha = SHADOW_ALPHA_MAX;
        }
    }

    if (common == NULL) {
        shadows_SetFaceAlpha(&sv->facelist, (int)(FUN_0059f320(sv->alpha) * sv->opacity));
    } else {
        fade = 1.0f - (pos.y - common->pos.y) / sv->fade_dist;
        if (fade < 0.0f) {
            return;
        }
        if (fade > 1.0f) {
            fade = 1.0f;
        }
        opacity = fade * sv->opacity;
        shadows_SetFaceAlpha(&sv->facelist, (int)(FUN_0059f320(sv->alpha) * opacity));
        shadows_BuildVertices(&pos, sv, common, 0.5f, 0.5f);
        hal_mtx_SetTranslate(&sv->part.matrix, pos.x, pos.y, pos.z);
    }

    if (list != NULL) {
        sv->part.next = *list;
        if (sv->part.next != NULL) {
            sv->part.next->prev = &sv->part;
        }
        *list = &sv->part;
        sv->part.prev = NULL;
    }
}

/* Builds the 3 by 3 vertices of a shadow relative to pos: rows from the object's front to its back,
   sv->size_z away from the middle along its direction, columns sv->size_x away from it to the sides,
   which keep their places when the object is upside down. Each vertex lies on the terrain. */
void __cdecl shadows_BuildVertices(hal_vec3 *pos, shadow *sv, obj_common *common, float unused1, float unused2)
{
    float size_x = sv->size_x;
    float size_z = sv->size_z;
    hal_vec3 *verts = sv->vertices;
    hal_vec3 side;

    /* note: side.y is worked out and never read */
    if (common->down.y >= 0.0f) {
        side.x = (common->down.y * common->dir.z - common->down.z * common->dir.y) * size_x;
        side.y = (common->down.z * common->dir.x - common->down.x * common->dir.z) * size_x;
        side.z = (common->down.x * common->dir.y - common->down.y * common->dir.x) * size_x;
    } else {
        side.x = -(common->down.y * common->dir.z - common->down.z * common->dir.y) * size_x;
        side.y = -(common->down.z * common->dir.x - common->down.x * common->dir.z) * size_x;
        side.z = -(common->down.x * common->dir.y - common->down.y * common->dir.x) * size_x;
    }

    /* the corners */
    verts[0].x = common->dir.x * size_z - side.x;
    verts[0].z = common->dir.z * size_z - side.z;
    verts[2].x = common->dir.x * size_z + side.x;
    verts[2].z = common->dir.z * size_z + side.z;
    verts[6].x = -common->dir.x * size_z - side.x;
    verts[6].z = -common->dir.z * size_z - side.z;
    verts[8].x = -common->dir.x * size_z + side.x;
    verts[8].z = -common->dir.z * size_z + side.z;
    verts[0].y = hmap_GetHeight(pos->x + verts[0].x, pos->z + verts[0].z, &hmap_reserved, NULL) - pos->y;
    verts[2].y = hmap_GetHeight(pos->x + verts[2].x, pos->z + verts[2].z, &hmap_reserved, NULL) - pos->y;
    verts[6].y = hmap_GetHeight(pos->x + verts[6].x, pos->z + verts[6].z, &hmap_reserved, NULL) - pos->y;
    verts[8].y = hmap_GetHeight(pos->x + verts[8].x, pos->z + verts[8].z, &hmap_reserved, NULL) - pos->y;

    /* the middles of the sides, and the center */
    verts[1].x = (verts[2].x - verts[0].x) / 2.0f + verts[0].x;
    verts[1].z = (verts[2].z - verts[0].z) / 2.0f + verts[0].z;
    verts[3].x = (verts[6].x - verts[0].x) / 2.0f + verts[0].x;
    verts[3].z = (verts[6].z - verts[0].z) / 2.0f + verts[0].z;
    verts[4].x = (verts[8].x - verts[0].x) / 2.0f + verts[0].x;
    verts[4].z = (verts[8].z - verts[0].z) / 2.0f + verts[0].z;
    verts[5].x = (verts[2].x - verts[8].x) / 2.0f + verts[8].x;
    verts[5].z = (verts[2].z - verts[8].z) / 2.0f + verts[8].z;
    verts[7].x = (verts[6].x - verts[8].x) / 2.0f + verts[8].x;
    verts[7].z = (verts[6].z - verts[8].z) / 2.0f + verts[8].z;
    verts[1].y = hmap_GetHeight(pos->x + verts[1].x, pos->z + verts[1].z, &hmap_reserved, NULL) - pos->y;
    verts[3].y = hmap_GetHeight(pos->x + verts[3].x, pos->z + verts[3].z, &hmap_reserved, NULL) - pos->y;
    verts[4].y = hmap_GetHeight(pos->x + verts[4].x, pos->z + verts[4].z, &hmap_reserved, NULL) - pos->y;
    verts[5].y = hmap_GetHeight(pos->x + verts[5].x, pos->z + verts[5].z, &hmap_reserved, NULL) - pos->y;
    verts[7].y = hmap_GetHeight(pos->x + verts[7].x, pos->z + verts[7].z, &hmap_reserved, NULL) - pos->y;
}

/* Sets the alpha, the color's last byte, of every face of group, whose faces have to be hal_quads. */
void __cdecl shadows_SetFaceAlpha(hal_prim_group *group, int alpha)
{
    hal_quad *face = group->faces;
    uint i;

    for (i = 0; i < group->face_num; i++) {
        face->color.a = (uchar)alpha;
        face++;
    }
}

/* Leaves a mark on the ground below an object, of the given half sizes and shadow type. common is
   read before this returns and not kept. */
void __cdecl shadows_CreateMark(obj_common *common, float size_x, float size_z, ushort type)
{
    shadow_mark_new_msg msg;

    msg.common = common;
    msg.size_x = size_x;
    msg.size_z = size_z;
    msg.type = type;
    message_CreateObject(shadows_MarkHandler, &msg, OBJ_UMEM_SMALL, 10);
}

/* Message handler of a mark on the ground; it returns 1 for every message.
   MSG_NEW (data: shadow_mark_new_msg) builds the mark's shadow under the object and keeps its place.
   MSG_DRAW (data: DRAW_MSG) draws it, or deletes the object once l3d_IsObjectInRange finds the mark
   too far from the view point. MSG_DELETE frees the shadow. */
int __cdecl shadows_MarkHandler(message_obj *obj, ushort msg, void *data)
{
    shadow_mark_vars *vars = obj->data;
    shadow_mark_new_msg *new_msg;
    DRAW_MSG *draw;
    shadow *sv;

    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        sv = shadows_Create(new_msg->size_x, new_msg->size_z, new_msg->type);
        vars->sv = sv;
        if (sv == NULL) {
            message_DeleteObject(obj->id);
            return 1;
        }
        sv->light_shift = 0.0f;
        sv->fade_dist = 100.0f;
        shadows_Draw(NULL, NULL, new_msg->common, sv);
        sv->mesh.format = (sv->mesh.format & ~0xe000000) | 0x8000000;
        vars->pos.x = sv->part.matrix.pos[0];
        vars->pos.y = sv->part.matrix.pos[1];
        vars->pos.z = sv->part.matrix.pos[2];
        message_JoinGroup(group_ids[GROUP_DRAWN_ONLY], obj);
        break;

    case MSG_DELETE:
        gsys_free(vars->sv);
        break;

    case MSG_DRAW:
        draw = data;
        if (!l3d_IsObjectInRange((obj_common *)vars)) {
            message_DeleteObject(obj->id);
            return 1;
        }
        shadows_Draw(draw->lists[1], draw->view, NULL, vars->sv);
        break;
    }
    return 1;
}

/* Leaves a mark on the ground at (x, z), of the given half sizes and shadow type, that fades away
   in about two seconds. */
void __cdecl shadows_CreateFadingMark(float x, float z, float size_x, float size_z, ushort type)
{
    shadow_fading_mark_new_msg msg;

    msg.x = x;
    msg.z = z;
    msg.size_x = size_x;
    msg.size_z = size_z;
    msg.type = type;
    message_CreateObject(shadows_FadingMarkHandler, &msg, OBJ_UMEM_SMALL, 10);
}

/* Message handler of a fading mark on the ground; it returns 1 for every message.
   MSG_NEW (data: shadow_fading_mark_new_msg) builds the mark's shadow at full opacity.
   MSG_UPDATE (data: the time step in seconds, a float) takes half the step off the opacity and
   deletes the object when none is left. MSG_DRAW (data: DRAW_MSG) draws the mark. MSG_DELETE frees
   the shadow. */
int __cdecl shadows_FadingMarkHandler(message_obj *obj, ushort msg, void *data)
{
    shadow_fading_mark_vars *vars = obj->data;
    shadow_fading_mark_new_msg *new_msg;
    float *time_step;
    DRAW_MSG *draw;
    shadow *sv;
    obj_common common;

    switch (msg) {
    case MSG_NEW:
        new_msg = data;
        vars->opacity = 1.0f;
        sv = shadows_Create(new_msg->size_x, new_msg->size_z, new_msg->type);
        vars->sv = sv;
        if (sv == NULL) {
            message_DeleteObject(obj->id);
            return 1;
        }
        sv->opacity = vars->opacity;
        sv->light_shift = 0.0f;
        sv->fade_dist = 100.0f;
        common.pos.x = new_msg->x;
        common.pos.y = 0.0f;
        common.pos.z = new_msg->z;
        common.dir.x = 0.0f;
        common.dir.y = 0.0f;
        common.dir.z = 1.0f;
        common.down.x = 0.0f;
        common.down.y = 1.0f;
        common.down.z = 0.0f;
        shadows_Draw(NULL, NULL, &common, sv);
        sv->mesh.format = (sv->mesh.format & ~0xe000000) | 0x8000000;
        vars->pos.x = sv->part.matrix.pos[0];
        vars->pos.y = sv->part.matrix.pos[1];
        vars->pos.z = sv->part.matrix.pos[2];
        message_JoinGroup(group_ids[GROUP_EFFECTS], obj);
        break;

    case MSG_DELETE:
        gsys_free(vars->sv);
        break;

    case MSG_UPDATE:
        time_step = data;
        vars->opacity -= *time_step * 0.5f;
        if (vars->opacity <= 0.0f) {
            message_DeleteObject(obj->id);
            return 1;
        }
        vars->sv->opacity = vars->opacity;
        break;

    case MSG_DRAW:
        draw = data;
        shadows_Draw(draw->lists[1], draw->view, NULL, vars->sv);
        break;
    }
    return 1;
}

/* Marks every shadow type as not loaded, without freeing a material: for the start of a level. */
void __cdecl shadows_InitMaterials(void)
{
    int i;

    for (i = 0; i < SHADOW_TYPES; i++) {
        shadows_materials[i] = HAL_MATERR;
    }
}
