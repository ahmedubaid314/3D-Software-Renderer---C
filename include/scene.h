
#ifndef SCENE_H
#define SCENE_H

#include "camera.h"
#include "mat.h"
#include "mesh.h"
#include "render.h"
#include "render_target.h"
#include "texture.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#define FONT_SIZE 24

/*
    Represnets an object in a scene
    Initial holds a model transform matrix that describes the initial transform
    Delta holds a model transform matrix that describes the transform after every frame
*/
typedef struct {
    Mesh *mesh;
    Texture *texture;

    Mat4 *initial;
    Mat4 *delta;
} SceneObject;

// Creates a Scene object
SceneObject *sceneobject_create(Mesh *mesh, Texture *texture, Mat4 *initial, Mat4 *delta);

// Allows to change an existing scene object's delta matrix
void sceneobject_delta(SceneObject *object, Mat4 *delta);

// Releases Memory for a Scene Object. Note induvidual memory for meshes must be manually cleared
void sceneobject_free(SceneObject *object);

#define INITIAL_SCENE_OBJECTS 10

// Represents a scene that is to be rendered
typedef struct {
    SceneObject **objects;
    RenderTarget *render_target;
    Camera *camera;

    int num_objects;
    int max_scene_objects;

} Scene;

// Creates a scene
Scene *scene_create(Camera *camera, int screen_width, int screen_height);

// Adds a Scene Object to an existing scene
void scene_add_sceneobject(Scene *scene, SceneObject *object);

// Changes the camera for a scene
void scene_camera(Scene *scene, Camera *camera);

// Changes the Render Target for an existing scene
void scene_add_rendertarget(Scene *scene, RenderTarget *render_target);

// Initializes the SDL2 Window as per defined screen resolution for the scene's render target to render a scene
void scene_render(Scene *scene, const int FPS, const int DEBUG_MODE);

#endif
