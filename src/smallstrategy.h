#pragma once

/**
 * TODO:
 * - Ввод с геймпада
 * - Вывод звука
 * ```c
 * if (SDL_GetAudioStreamQueued(stream) < minimum_audio) {
 *   static float samples[512]; 
 *   int i;
 *   for (i = 0; i < SDL_arraysize(samples); i++) {
 *     const int freq = 440;
 *     const float phase = current_sine_sample * freq / 8000.0f;
 *     samples[i] = SDL_sinf(phase * 2 * SDL_PI_F);
 *     current_sine_sample++;
 *   }
 *   current_sine_sample %= 8000;
 *   SDL_PutAudioStreamData(stream, samples, sizeof (samples));
 * }
 * ```
 * - Функции для работы с файлами
 * - Ввод пользователя с клавиатуры и мыши
 * - 
 */

#define FPS 30
#define FRAME_TIME_NS (1000000000 / FPS)

#define SCREEN_WIDTH 1920 / 2
#define SCREEN_HEIGHT 1080 / 2 

#define SAMPLE_RATE 48000
#define CHANNELS_NUMBER 1
#define SAMPLE_SIZE_BYTES 2 

#define ArraySize(array) (sizeof(array) / sizeof(array[0])
#define Assert(expr) if (!(expr)) { *((int *)0) = 0; }


#include <cstdint>
typedef int8_t  i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t  u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float  f32;
typedef double f64;

typedef int32_t b32;


struct FrameBuffer { 
  u32 *pixels = NULL;
  int width = 0;
  int height = 0;
};

struct SoundBuffer { 
  f32 *data = NULL;
  int capacity = 0;
  int count = 0;
};

union Color {
  u32 data; // 0x AA BB GG RR
  struct {
    u8 r, g, b, a;
  };
};

struct GameInput {
  int CursorX;
  int CursorY;

  b32 Buttons[32];
};

void game_update_and_render(FrameBuffer *fb, SoundBuffer *sb, u64 time);

void r_draw_pixel(FrameBuffer *fb, int x, int y, Color c);
void r_draw_pixel(FrameBuffer *fb, int x, int y, u32 color);
void r_draw_rectangle(FrameBuffer *fb, int x0, int y0, int x1, int y1, Color c);
void r_clear(FrameBuffer *fb, Color c);
void r_draw_circle(FrameBuffer *fb, int cx, int cy, int radius, Color c);
