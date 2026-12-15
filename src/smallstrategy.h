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
 * - 
 */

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

#define Assert(expr) if (!(expr)) { *((int *)0) = 0; }

struct FrameBuffer { 
  u32 *pixels = NULL;
  int width = 0;
  int height = 0;
};

struct SoundBuffer { 
  i16 *data = NULL;
  int capacity = 0;
  int count = 0;
};

union Color {
  u32 data;
  struct {
    u8 r, g, b, a;
  };
};

void game_update_and_render(FrameBuffer *fb, SoundBuffer *sb, u64 time);

