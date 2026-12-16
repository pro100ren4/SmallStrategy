#include "smallstrategy.h"

#include <cmath>

#define M_PI 3.14159265358979323846 

void r_draw_pixel(FrameBuffer *fb, int x, int y, Color c);
void r_draw_pixel(FrameBuffer *fb, int x, int y, u32 color);
void r_draw_rectangle(FrameBuffer *fb, int x0, int y0, int x1, int y1, Color c);
void r_clear(FrameBuffer *fb, Color c);
void r_draw_circle(FrameBuffer *fb, int cx, int cy, int radius, Color c);

void r_draw_pixel(FrameBuffer *fb, int x, int y, Color c) {
  if (x < 0 || x >= fb->width || y < 0 || y >= fb->height)
    return;

  fb->pixels[y * fb->width + x] = c.data;
}

void r_draw_pixel(FrameBuffer *fb, int x, int y, u32 color) {
  if (x < 0 || x >= fb->width || y < 0 || y >= fb->height)
    return;

  fb->pixels[y * fb->width + x] = color;
}

void r_draw_rectangle(FrameBuffer *fb, int x0, int y0, int x1, int y1, Color c) {
  if (x0 < 0) x0 = 0;
  if (y0 < 0) y0 = 0;
  if (x1 >= fb->width) x1 = fb->width;
  if (y1 >= fb->height) y1 = fb->height;


  for (int y = y0; y < y1; y++) {
    for (int x = x0; x < x1; x++) {
      r_draw_pixel(fb, x, y, c);
    }
  }
}

void r_clear(FrameBuffer *fb, Color c) {
  for (int y = 0; y < fb->height; ++y) {
    for (int x = 0; x < fb->width; ++x) {
      r_draw_pixel(fb, x, y, c);
    }
  }
}

void r_draw_circle(FrameBuffer *fb, int cx, int cy, int radius, Color c) {
  const int radius_sq = radius * radius;

  for (int y = -radius; y <= radius; ++y) {
    for (int x = -radius; x <= radius; ++x) {
      if (x * x + y * y <= radius_sq) {
        r_draw_pixel(fb, cx + x, cy + y, c);
      }
    }
  }
}

void render_gradient(FrameBuffer *fb) {
  Color color = {};
  color.a = 255;
  for (int y = 0; y < fb->height; ++y) {
    for (int x = 0; x < fb->width; ++x) {
      color.r = (uint8_t)(y * 255 / fb->height);
      color.g = 40;
      color.b = (uint8_t)(x * 255 / fb->width);

      r_draw_pixel(fb, x, y, color);
    }
  }
}

void fill_sound_buffer(SoundBuffer *sb) {

  // FIXME: Отладить вывод звука
  Assert(sb && sb->data != NULL && sb->capacity > 0);
  Assert(sb->capacity > sb->count);
  
  static int sample_index = 0;
  int volume = 1000;  
  int frequency = 440;  

  // TODO: Попробовать, чтобы сэмплы были f32 в диапазоне 0..1
  for (int i = 0; i < sb->count; i += 1) {
#if 0
    f32 sine_value = volume * sinf(2 * M_PI * frequency * (f32)sample_index / 48000.f);
    sb->data[i + 0] = sine_value;
    sb->data[i + 1] = sine_value;
    sample_index++;
#endif

  }

}


void game_update_and_render(FrameBuffer *fb, SoundBuffer *sb, u64 time) { 
  render_gradient(fb);

  Color rect_color = {};
  rect_color.data = 0xFFFF0000;
  r_draw_rectangle(fb, 40, 40, 80, 80, rect_color);

  fill_sound_buffer(sb);


}
