#pragma once

/**
 * TODO:
 * - Исправить синхронизацию звука в платформенном уровне
 * - Функции для работы с файлами
 * - Ввод пользователя с клаво-мыши / контроллера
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

#define Kb(n) ((n) * 1024LL)
#define Mb(n) (Kb(n) * 1024LL)
#define Gb(n) (Mb(n) * 1024LL)
#define Tb(n) (gb(n) * 1024LL)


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

struct GameSoundBuffer { 
  f32 *data = NULL;
  int capacity = 0;
  int count = 0;
};

struct GameMemory { 
  void *data = NULL;
  u64 capacity = 0;
  u64 count = 0;
};

union Color {
  u32 data; // 0x AA BB GG RR
  struct {
    u8 r, g, b, a;
  };
};

struct ButtonState {
  b32 pressed;
};

struct GameInput {
  float cursor_x;
  float cursor_y;

  union {
    ButtonState buttons[7];
    struct { 
      ButtonState up;
      ButtonState down;
      ButtonState left;
      ButtonState right;
      
      ButtonState lmb;
      ButtonState mmb;
      ButtonState rmb;
    };
  };
};

void game_update_and_render(GameMemory *mem, GameInput *input, FrameBuffer *fb, GameSoundBuffer *sb, u64 time);

void framebuffer_draw_pixel(FrameBuffer *fb, int x, int y, Color c);
void framebuffer_draw_pixel(FrameBuffer *fb, int x, int y, u32 color);
void framebuffer_draw_rectangle(FrameBuffer *fb, int x0, int y0, int x1, int y1, Color c);
void framebuffer_clear(FrameBuffer *fb, Color c);
void framebuffer_draw_circle(FrameBuffer *fb, int cx, int cy, int radius, Color c);
