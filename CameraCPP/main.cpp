#define SDL_MAIN_USE_CALLBACKS 1
#include <iostream>
#include <string>
#include <windows.h>
#include <SDL3/SDL.h>
#include <SDL3/SDL_main.h>


static SDL_Window *window = NULL;
static SDL_Renderer *renderer = NULL;
static SDL_Camera *camera = NULL;
static SDL_Texture *texture = NULL;

extern "C" {
SDL_AppResult LogError() {
    SDL_Log("Falha ao incializar SDL: %s", SDL_GetError());
    return SDL_APP_FAILURE;
}

SDL_AppResult SDL_AppInit(void **appstate, int argc, char *argv[]) {
    SDL_CameraID *devices = NULL;
    int devices_count = 0;

    SDL_SetAppMetadata("Examplo de yan tentando usar c++ para farmar aura", "0.1","yan.Java");
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_CAMERA)) {
        LogError();
    }

    if (!SDL_CreateWindowAndRenderer("Webcam", 800, 600, SDL_WINDOW_RESIZABLE, &window, &renderer)) {
        LogError();
    }

    devices = SDL_GetCameras(&devices_count);
    if (devices == nullptr || devices_count == 0) {
        LogError();
    }
    if (devices != nullptr) {
        camera = SDL_OpenCamera(devices[0], NULL);
    }

    return SDL_APP_CONTINUE;
}

SDL_AppResult SDL_AppEvent(void *appstate, SDL_Event *event) {
    switch (event->type) {
        case SDL_EVENT_QUIT:
            return SDL_APP_SUCCESS;
        case SDL_EVENT_CAMERA_DEVICE_APPROVED:
            return SDL_APP_CONTINUE;
        case SDL_EVENT_CAMERA_DEVICE_DENIED:
            return SDL_APP_FAILURE;
        default: return SDL_APP_CONTINUE;
    }
}

SDL_AppResult SDL_AppIterate(void *appstate) {
    Uint64 timestamNS = 0;
    SDL_Surface *frame = SDL_AcquireCameraFrame(camera, &timestamNS);
    if (frame != nullptr) {
        if (!texture) {
            SDL_SetWindowSize(window, frame->w, frame->h);
            SDL_SetRenderLogicalPresentation(renderer, frame->w, frame->h,
                SDL_LOGICAL_PRESENTATION_LETTERBOX);
            texture = SDL_CreateTexture(renderer, frame->format, SDL_TEXTUREACCESS_STREAMING,
                frame->w, frame->h);
        }
        if (texture) {
            SDL_UpdateTexture(texture, NULL, frame->pixels, frame->pitch);
        }
        SDL_ReleaseCameraFrame(camera, frame);
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    if (texture) {
        SDL_RenderTexture(renderer, texture, NULL, NULL);
    }
    SDL_RenderPresent(renderer);
    return SDL_APP_CONTINUE;
}

void SDL_AppQuit(void *appstate, SDL_AppResult result) {
    SDL_CloseCamera(camera);
    SDL_DestroyTexture(texture);
}
}