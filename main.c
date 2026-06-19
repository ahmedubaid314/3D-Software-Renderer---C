#include "include/mat.h"
#include "include/mesh.h"
#include "include/scene.h"

int main() {
    // Camera setup
    Camera camera = {
        .position = {0, 0, 5},
        .forward = {0, 0, -1},
        .up = {0, 1, 0}};

    // Create scene
    Scene *scene = scene_create(&camera, 1920, 1080);

    // Load mesh (same mesh, two instances)
    Mesh *suzanne = mesh_load_OBJ("./assets/models/Suzanne_monkey.obj");

    // Rotation delta (both monkeys rotate the same way)
    Mat4 *rotation_delta = (Mat4 *)malloc(sizeof(Mat4));
    *rotation_delta = mat4_rotation_y(degrees_to_radians(5.0f));

    // First monkey - left side
    Mat4 *initial1 = (Mat4 *)malloc(sizeof(Mat4));
    *initial1 = mat4_translation_matrix(-2.0f, 0.0f, 0.0f);
    SceneObject *obj1 = sceneobject_create(suzanne, initial1, rotation_delta);
    scene_add_sceneobject(scene, obj1);

    // Second monkey - right side
    Mat4 *initial2 = (Mat4 *)malloc(sizeof(Mat4));
    *initial2 = mat4_translation_matrix(2.0f, 0.0f, 0.0f);
    SceneObject *obj2 = sceneobject_create(suzanne, initial2, rotation_delta);
    scene_add_sceneobject(scene, obj2);

    // Render
    scene_render(scene, 60, 1);

    // Cleanup
    sceneobject_free(obj1);
    sceneobject_free(obj2);
    free(initial1);
    free(initial2);
    free(rotation_delta);
    mesh_free(suzanne);
    rendertarget_free(scene->render_target);
    free(scene->objects);
    free(scene);

    return 0;
}
