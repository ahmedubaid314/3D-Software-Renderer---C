#include "include/mat.h"
#include "include/mesh.h"
#include "include/scene.h"
#include "include/texture.h"

int main() {
    // Camera setup
    Camera camera = {
        .position = {0, 0, 3},
        .forward = {0, 0, -1},
        .up = {0, 1, 0}};

    // Create scene
    Scene *scene = scene_create(&camera, 1920, 1080);

    // Load mesh and texture
    Mesh *wolf = mesh_load_OBJ("./assets/models/WOLF.obj");
    Texture *wolf_texture = texture_load("./assets/textures/WOLF.png");

    // Rotation delta
    Mat4 *rotation_delta = (Mat4 *)malloc(sizeof(Mat4));
    *rotation_delta = mat4_rotation_y(degrees_to_radians(3.0f));

    // First wolf - left side
    Mat4 *initial1 = (Mat4 *)malloc(sizeof(Mat4));
    *initial1 = mat4_translation_matrix(0.f, -0.5f, 0.f);
    SceneObject *obj1 = sceneobject_create(wolf, wolf_texture, initial1, rotation_delta);
    scene_add_sceneobject(scene, obj1);

    // Render
    scene_render(scene, 60, 1);

    // Cleanup
    sceneobject_free(obj1);
    free(initial1);
    free(rotation_delta);
    mesh_free(wolf);
    texture_free(wolf_texture);
    rendertarget_free(scene->render_target);
    free(scene->objects);
    free(scene);

    return 0;
}
