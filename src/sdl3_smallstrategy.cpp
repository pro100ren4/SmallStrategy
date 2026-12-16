#include "sdl3_smallstrategy.h"

#include <cstdint>
#include <cstdio>

#include <SDL3/SDL.h>

#include "smallstrategy.h"


// TODO:

static u32 framebuffer_data[SCREEN_WIDTH * SCREEN_HEIGHT];

// NOTE: Здесь места на 1 секунду звука или на 60/30 кадров игры. Учитывая, что
// мы будем записывать туда данные каждый кадр, то как будто этого должно
// хватить
f32 soundbuffer_data[SAMPLE_RATE * CHANNELS_NUMBER];

int main(int argc, char* argv[]) {

  (void)argc;
  (void)argv;

  FrameBuffer framebuffer = {};
  framebuffer.pixels = framebuffer_data;
  framebuffer.width =  SCREEN_WIDTH;
  framebuffer.height = SCREEN_HEIGHT;

  SoundBuffer soundbuffer = {};
  soundbuffer.data = soundbuffer_data;
  soundbuffer.capacity = SAMPLE_RATE * CHANNELS_NUMBER;
  soundbuffer.count = 0;


  if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
    SDL_Log("SDL_Init failed: %s", SDL_GetError());
    return 1;
  }

  SDL_Window* window = SDL_CreateWindow(
      "SDL3 Software Renderer",
      SCREEN_WIDTH,
      SCREEN_HEIGHT,
      SDL_WINDOW_RESIZABLE);

  if (!window) {
    SDL_Log("SDL_CreateWindow failed: %s", SDL_GetError());
    SDL_Quit();
    return 1;
  }

  SDL_Renderer* renderer = SDL_CreateRenderer(window, nullptr);

  if (!renderer) {
    SDL_Log("SDL_CreateRenderer failed: %s", SDL_GetError());
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  SDL_Texture* texture = SDL_CreateTexture(
      renderer,
      SDL_PIXELFORMAT_RGBA32,
      SDL_TEXTUREACCESS_STREAMING,
      SCREEN_WIDTH,
      SCREEN_HEIGHT);

  if (!texture) {
    SDL_Log("SDL_CreateTexture failed: %s", SDL_GetError());
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  SDL_AudioSpec spec;
  spec.channels = CHANNELS_NUMBER;
  spec.format = SDL_AUDIO_F32;
  spec.freq = SAMPLE_RATE;

  SDL_AudioStream *stream = NULL;
  stream = SDL_OpenAudioDeviceStream(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, &spec, NULL, NULL);

  if (!stream) {
    SDL_Log("Couldn't create audio stream: %s", SDL_GetError());
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  /* SDL_OpenAudioDeviceStream starts the device paused. You have to tell it to start! */
  SDL_ResumeAudioStreamDevice(stream);


  bool running = true;
  SDL_Event event;

  while (running) {



    // FIXME: Починить вывод звука.
    const int bytes_per_frame =
      (SAMPLE_RATE / FPS) * CHANNELS_NUMBER * 2 * (int)sizeof(f32);
    int queued = SDL_GetAudioStreamQueued(stream);
    int need_bytes = bytes_per_frame - queued;
    if (need_bytes < 0) need_bytes = 0;

    soundbuffer.count = need_bytes / sizeof(f32);

    printf("bps %d, bytes to fill %d, queued %d\n", bytes_per_frame, need_bytes, queued);

    // u64 time = SDL_GetTicks();


    static int sample_index = 0;
    f32 volume = 0.03f;  
    int frequency = 440;  

    for (int i = 0; i < soundbuffer.count; i++) { 
      f32 t = (f32)sample_index / SAMPLE_RATE;
      soundbuffer.data[i] = volume * sinf(2 * SDL_PI_F * frequency * t);
      sample_index++;
    }
    sample_index %= SAMPLE_RATE;

    u64 frame_start_ns = SDL_GetTicksNS();

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
      // TODO: Создать input_state или что-то подобное, чтобы передавать в
      // game_update_and_render
    }

    u64 ticks = SDL_GetTicks();



    game_update_and_render(&framebuffer, &soundbuffer, ticks);

    SDL_UpdateTexture(
        texture,
        nullptr,
        framebuffer.pixels,
        SCREEN_WIDTH * 4);

    SDL_RenderClear(renderer);
    SDL_RenderTexture(renderer, texture, nullptr, nullptr);
    SDL_RenderPresent(renderer);

    SDL_PutAudioStreamData(
        stream,
        soundbuffer.data,
        soundbuffer.count);
    
    u64 frame_elapsed_ns = SDL_GetTicksNS() - frame_start_ns;  
    if (frame_elapsed_ns < FRAME_TIME_NS) {
        SDL_DelayNS(FRAME_TIME_NS - frame_elapsed_ns);
    }
    u64 frame_elapsed_ns_after_sleep = SDL_GetTicksNS() - frame_start_ns;  
    // printf("dt: %.4f, frame time: %.4f, FRAME_TIME %.4f\n",
    //        frame_elapsed_ns_after_sleep / 1000000.0,
    //        frame_elapsed_ns / 1000000.0,
    //        FRAME_TIME_NS / 1000000.0);
  }

  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);

  SDL_Quit();

  return 0;
}

