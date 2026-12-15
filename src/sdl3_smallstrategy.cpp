#include "sdl3_smallstrategy.h"

#include <cstdint>

#include <SDL3/SDL.h>

#include "smallstrategy.h"

#define FRAME_TIME_NS (1000000000/60)

// TODO:
// - Функции для работы с файлами
// - Ввод пользователя с клавиатуры и мыши

static const int WIDTH = 1280;
static const int HEIGHT = 720;
static u32 framebuffer_data[WIDTH * HEIGHT];

#define SAMPLE_RATE 48000
#define CHANNELS_NUMBER 2 
#define SAMPLE_SIZE sizeof(i16)

// NOTE: Здесь места на 1 секунду звука или на 60/30 кадров игры. Учитывая, что
// мы будем записывать туда данные каждый кадр, то как будто этого должно
// хватить
i16 soundbuffer_data[SAMPLE_RATE * CHANNELS_NUMBER];

int main(int argc, char* argv[]) {

  FrameBuffer framebuffer = {};
  framebuffer.pixels = framebuffer_data;
  framebuffer.width = WIDTH;
  framebuffer.height = HEIGHT;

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
      WIDTH,
      HEIGHT,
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
      WIDTH,
      HEIGHT);

  if (!texture) {
    SDL_Log("SDL_CreateTexture failed: %s", SDL_GetError());
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 1;
  }

  SDL_AudioSpec spec;
  spec.channels = 2;
  spec.format = SDL_AUDIO_S16LE;
  spec.freq = 48000;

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

    u64 frame_start_ns = SDL_GetTicksNS();

    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
      // TODO: Создать input_state или что-то подобное, чтобы передавать в
      // game_update_and_render
    }

    u64 ticks = SDL_GetTicks();

    // NOTE: Мы даем обещание, что игра НИКОГДА не будет работать с частотой
    // менее 60 кадров поэтому, количество сэмплов для каждого вызова
    // game_update_and_render равно 1/60 * 48000. Это еще можно умножить на 2
    // для безописаности ?
    // TODO: Посчитать сколько надо сэмплов для текущего кадра
    soundbuffer.count = (int) (1.f / 60 * 48000);
    game_update_and_render(&framebuffer, &soundbuffer, ticks);

    SDL_UpdateTexture(
        texture,
        nullptr,
        framebuffer.pixels,
        WIDTH * 4);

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
  }

  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);

  SDL_Quit();

  return 0;
}

