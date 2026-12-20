#include "sdl3_smallstrategy.h"

#include <cstdint>
#include <cstdio>
#include <cstdlib>

#include <SDL3/SDL.h>

#include "smallstrategy.h"


static u32 framebuffer_data[SCREEN_WIDTH * SCREEN_HEIGHT];

//
// NOTE: Здесь места на 1 секунду звука или на 60/30 кадров игры. Учитывая, что
// мы будем записывать туда данные каждый кадр, то как будто этого должно
// хватить
// -- Ren4 (18.12.2026)
//
// TODO: Возможно это следует выделить в одну большую аллокацию вначале игры
// где будет память самой игры, и пямять для кадра и звука.
// -- Ren4 (19.12.2026)
// 
f32 soundbuffer_data[SAMPLE_RATE * CHANNELS_NUMBER];

int main(int argc, char* argv[]) {

  (void)argc;
  (void)argv;

  FrameBuffer framebuffer = {};
  framebuffer.pixels = framebuffer_data;
  framebuffer.width =  SCREEN_WIDTH;
  framebuffer.height = SCREEN_HEIGHT;

  GameSoundBuffer soundbuffer = {};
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

  SDL_ResumeAudioStreamDevice(stream);

  GameMemory game_memory = {};
  game_memory.data = malloc(Gb(4)); // PERF: Это проиходит довольно долго.
                                    // Заменить на VirtualAlloc?
                                    // -- Ren4 (19.12.2026)
  game_memory.capacity = Gb(4);
  game_memory.count = 0;

  bool running = true;
  SDL_Event event;
  // int queued = 0;
  GameInput input = {};
  while (running) {

    u64 frame_start_ns = SDL_GetTicksNS();


    // 
    // TODO: Подумать над тем, чтобы обрабатывать ввод как это сделано в
    // handmade hero, когда считается количество полупереходов
    // -- Ren4 (18.12.2026)
    //
    // TODO: Добавить реплей-файлы для ввода, чтобы можно было записать ввод
    // пользователя и вопсроизводить его
    // -- Ren4 (19.12.2026)
    //
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = false;
      }
      if (event.type == SDL_EVENT_KEY_DOWN || event.type == SDL_EVENT_KEY_UP) {
        switch (event.key.scancode) {
          case SDL_SCANCODE_W:
            input.up.pressed = event.key.down;
            break;
          case SDL_SCANCODE_A:
            input.left.pressed = event.key.down;
            break;
          case SDL_SCANCODE_S:
            input.down.pressed = event.key.down;
            break;
          case SDL_SCANCODE_D:
            input.right.pressed = event.key.down;
            break;
        }
      }

      SDL_MouseButtonFlags mouse_flags = 0;
      float x = 0;
      float y = 0;
      mouse_flags = SDL_GetMouseState(&x, &y);
    
      input.cursor_x = x;
      input.cursor_y = y;

      input.lmb.pressed = (mouse_flags & SDL_BUTTON_LMASK) != 0;
      input.mmb.pressed = (mouse_flags & SDL_BUTTON_MMASK) != 0;
      input.rmb.pressed = (mouse_flags & SDL_BUTTON_RMASK) != 0;

      //
      // TODO: Сделать так, чтобы при переключении на геймпад курсор появлялся
      // в центре экрана и обрабатывать это отдельно.
      // -- Ren4 (18.12.2026)
      // 
    }

    u64 ticks = SDL_GetTicks();

    game_update_and_render(
        &game_memory,
        &input,
        &framebuffer,
        &soundbuffer,
        ticks);

#if 0
    {
      //
      // FIXME: Ебанный рот этого казино блять. У аудио системы непостоянная
      // скорость вопспроизведения из-за чего хуй поймешь сколько надо
      // дописывать сэмплов в буфер звука. Проблема еще в том, что неясно,
      // когда лучше записывать сэмплы в буфер. ААААААААААААА!!!
      // -- Ren4 (16.12.2026)
      // 
      // NOTE: Возможно это следует выделить в отдельный поток, чтобы аудио
      // система сама просила сколько ей нужно сэмплов. Но это тоже такое
      // потому что в момент когда аудиосистема дернет обратный вызов 
      // мы можем быть не готовы выводить звук.
      // -- Ren4 (17.12.2026)
      //
      // TODO: Возможно следует внедрить некоторые практики описанные в видео
      // "Lessons Learned from a Decade of Audio Programming" из GDC
      // https://www.youtube.com/watch?v=Vjm--AqG04Y
      // -- Ren4 (18.12.2026)
      //
      const int bytes_per_frame =
        (SAMPLE_RATE / FPS) * CHANNELS_NUMBER * 6 * (int)sizeof(f32);
      int queued_prev = queued; 
      queued = SDL_GetAudioStreamQueued(stream);
      int need_bytes = bytes_per_frame;
      if (need_bytes < 0) need_bytes = 0;

      soundbuffer.count = need_bytes / sizeof(f32);

      // printf("bps %d, bytes to fill %d, queued %d\n", bytes_per_frame, need_bytes, queued);
      u64 frame_elapsed_ns_before_update = SDL_GetTicksNS() - frame_start_ns;  
      printf("vel %f delta %d elapsed %f \n", (queued / (f32)queued_prev), queued - queued_prev, frame_elapsed_ns_before_update / 1000000.f);

      static int sample_index = 0;
      f32 volume = 0.03f;  
      int frequency = 440;  

      for (int i = 0; i < soundbuffer.count; i++) { 
        f32 t = (f32)sample_index / SAMPLE_RATE;
        soundbuffer.data[i] = volume * sinf(2 * SDL_PI_F * frequency * t);
        sample_index++;
      }
      sample_index %= SAMPLE_RATE;
    }
#endif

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
    // u64 frame_elapsed_ns_after_sleep = SDL_GetTicksNS() - frame_start_ns;  

  }

  SDL_DestroyTexture(texture);
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);

  SDL_Quit();

  return 0;
}

