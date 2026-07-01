#include "frame.h"
#include "clock.h"
#include "lcd_driver.h"
#include <nuttx/config.h>
#include <stdio.h>
#include <string.h>
#include "segger_rtt.h"

#define FRAME_MAGIC             0x4b434c46  /* "FLCK" */
#define FRAME_MAX_CONCURRENT    2
#define FRAME_PHASE_SKIP        10
#define FRAME_ROW_BUF_SIZE      480

typedef struct __attribute__((packed))
{
  uint32_t magic;
  uint16_t version;
  uint16_t frame_count;
  uint16_t frame_ms;
  uint16_t img_w;
  uint16_t img_h;
  uint16_t inner_gap;
  uint16_t outer_gap;
  uint16_t area_h;
  int16_t  font_ofs_x;
  int16_t  font_ofs_y;
  uint16_t file_count;
} flipclock_cfg_t;

typedef struct
{
  uint8_t  digit;
  uint8_t  new_digit;
  uint8_t  frame_idx;
  uint32_t last_tick;
  bool     is_wrap;
  bool     pending;
} frame_slot_t;

static frame_slot_t    g_slots[FRAME_SLOT_COUNT];
static flipclock_cfg_t g_cfg;
static bool            g_cfg_loaded;
static uint8_t         g_phase;
static int             g_slot_x[FRAME_SLOT_COUNT];
static int             g_slot_y;
static bool            g_transfer_active;
static uint8_t         g_active_count;
static uint8_t         g_row_buf[FRAME_ROW_BUF_SIZE];

static void blit_frame(uint8_t digit, uint8_t frame_idx,
                       int x, int y, bool is_wrap)
{
  char path[48];
  if (is_wrap)
    {
      snprintf(path, sizeof(path), "/tmp/lfs/frames/%uw/%uw_%u.bin",
               digit, digit, frame_idx);
    }
  else
    {
      snprintf(path, sizeof(path), "/tmp/lfs/frames/%u/%u_%u.bin",
               digit, digit, frame_idx);
    }

  FILE *fp = fopen(path, "rb");
  if (!fp)
    {
      return;
    }

  fseek(fp, 0, SEEK_END);
  long fsize = ftell(fp);
  if (fsize < 4)
    {
      fclose(fp);
      return;
    }

  int img_w = (int)g_cfg.img_w;
  int img_h = (int)g_cfg.img_h;

  if (x + img_w <= 0 || y + img_h <= 0 || x >= LCD_WIDTH || y >= LCD_HEIGHT)
    {
      fclose(fp);
      return;
    }

  int draw_x = x;
  int draw_y = y;
  int draw_w = img_w;
  int draw_h = img_h;
  int src_x  = 0;

  if (draw_x < 0)
    {
      src_x  = -draw_x;
      draw_w += draw_x;
      draw_x  = 0;
    }

  if (draw_x + draw_w > LCD_WIDTH)
    {
      draw_w = LCD_WIDTH - draw_x;
    }

  if (draw_y < 0)
    {
      draw_h += draw_y;
      draw_y  = 0;
    }

  if (draw_y + draw_h > LCD_HEIGHT)
    {
      draw_h = LCD_HEIGHT - draw_y;
    }

  if (draw_w * 2 > FRAME_ROW_BUF_SIZE)
    {
      fclose(fp);
      return;
    }

  for (int row = 0; row < draw_h; row++)
    {
      fseek(fp, 4 + ((draw_y - y + row) * img_w * 2) + (src_x * 2),
            SEEK_SET);
      size_t n = fread(g_row_buf, 2, draw_w, fp);
      if (n < (size_t)draw_w)
        {
          break;
        }

      lcd_flush(draw_x, draw_y + row, draw_x + draw_w - 1,
                draw_y + row, (const uint16_t *)g_row_buf);
    }

  fclose(fp);
}

static void compute_layout(void)
{
  int img_w = (int)g_cfg.img_w;
  int img_h = (int)g_cfg.img_h;
  int inner = (int)g_cfg.inner_gap;
  int outer = (int)g_cfg.outer_gap;
  int area_h = (int)g_cfg.area_h;

  int total_w = FRAME_SLOT_COUNT * img_w + 3 * inner + 2 * outer;
  int margin  = (LCD_WIDTH - total_w) / 2;
  if (margin < 0)
    {
      margin = 0;
    }

  g_slot_y = (area_h - img_h) / 2 + (int)g_cfg.font_ofs_y;
  if (g_slot_y < 0)
    {
      g_slot_y = 0;
    }

  int x = margin + (int)g_cfg.font_ofs_x;
  for (int i = 0; i < FRAME_SLOT_COUNT; i++)
    {
      g_slot_x[i] = x;
      x += img_w;
      if (i == FRAME_SLOT_HT || i == FRAME_SLOT_MT || i == FRAME_SLOT_ST)
        {
          x += inner;
        }
      else if (i == FRAME_SLOT_HO || i == FRAME_SLOT_MO)
        {
          x += outer;
        }
    }
}

static bool load_config(void)
{
  FILE *fp = fopen("/tmp/lfs/flipclock.cfg", "rb");
  if (!fp)
    {
      g_cfg = (flipclock_cfg_t)
        {
          .magic = 0, .version = 1, .frame_count = 1,
          .frame_ms = 1000, .img_w = 50, .img_h = 90,
          .inner_gap = 4, .outer_gap = 12, .area_h = 100,
          .font_ofs_x = 0, .font_ofs_y = 0, .file_count = 0
        };
      return false;
    }

  fseek(fp, 0, SEEK_END);
  long fsize = ftell(fp);
  fseek(fp, 0, SEEK_SET);

  memset(&g_cfg, 0, sizeof(g_cfg));
  g_cfg.version = 1;

  size_t to_read = (fsize < (long)sizeof(g_cfg)) ?
                   (size_t)fsize : sizeof(g_cfg);
  fread(&g_cfg, 1, to_read, fp);
  fclose(fp);

  if (to_read < sizeof(g_cfg))
    {
      g_cfg.file_count = 0;
    }

  if (g_cfg.magic != FRAME_MAGIC)
    {
      return false;
    }

  Segger_RTT_printf(0,
                    "[FRAME] cfg: %ux%u, %u frames @ %ums, files=%u\n",
                    g_cfg.img_w, g_cfg.img_h, g_cfg.frame_count,
                    g_cfg.frame_ms, g_cfg.file_count);
  return true;
}

static bool is_wrap_transition(int slot_idx, uint8_t old_digit,
                               uint8_t new_digit)
{
  if (new_digit != 0)
    {
      return false;
    }

  if (slot_idx == FRAME_SLOT_HT && old_digit == 2) return true;
  if (slot_idx == FRAME_SLOT_HO && old_digit == 3) return true;
  if (slot_idx == FRAME_SLOT_MT && old_digit == 5) return true;
  if (slot_idx == FRAME_SLOT_ST && old_digit == 5) return true;
  return false;
}

void frame_init(void)
{
  for (int i = 0; i < FRAME_SLOT_COUNT; i++)
    {
      g_slots[i].digit     = 0xff;
      g_slots[i].new_digit = 0;
      g_slots[i].frame_idx = 0;
      g_slots[i].last_tick = 0;
      g_slots[i].is_wrap   = false;
      g_slots[i].pending   = false;
    }

  g_transfer_active = false;
  g_active_count    = 0;

  g_cfg = (flipclock_cfg_t)
    {
      .magic = FRAME_MAGIC, .version = 1, .frame_count = 1,
      .frame_ms = 1000, .img_w = 50, .img_h = 90,
      .inner_gap = 4, .outer_gap = 12, .area_h = 100,
      .font_ofs_x = 0, .font_ofs_y = 0, .file_count = 0
    };
  compute_layout();

  g_cfg_loaded = load_config();
  if (g_cfg_loaded)
    {
      compute_layout();
    }

  Segger_RTT_printf(0, "[FRAME] init OK\n");
}

void frame_process(void)
{
  frame_slot_t *slots = g_slots;
  uint32_t now;

  if (g_transfer_active)
    {
      return;
    }

  if (!g_cfg_loaded)
    {
      g_cfg_loaded = load_config();
      if (g_cfg_loaded)
        {
          compute_layout();
        }
    }

  if (g_phase < FRAME_PHASE_SKIP)
    {
      g_phase++;
      return;
    }

  now = g_clock.time.stamp * 1000;

  for (int i = 0; i < FRAME_SLOT_COUNT; i++)
    {
      frame_slot_t *s = &slots[i];
      if (s->frame_idx == 0)
        {
          continue;
        }

      if (now - s->last_tick < g_cfg.frame_ms)
        {
          continue;
        }

      s->last_tick = now;
      uint8_t next = s->frame_idx + 1;

      if (next >= g_cfg.frame_count)
        {
          s->digit     = s->new_digit;
          s->frame_idx = 0;
          s->is_wrap   = false;
          s->pending   = false;
          if (g_active_count > 0)
            {
              g_active_count--;
            }

          blit_frame(s->digit, 0, g_slot_x[i], g_slot_y, false);
        }
      else
        {
          s->frame_idx = next;
          blit_frame(s->digit, next, g_slot_x[i], g_slot_y, s->is_wrap);
        }
    }

  uint8_t want[FRAME_SLOT_COUNT];
  {
    uint8_t h = g_clock.time.hour;
    uint8_t m = g_clock.time.minute;
    uint8_t s = g_clock.time.second;
    if (h > 23) h = 0;
    if (m > 59) m = 0;
    if (s > 59) s = 0;
    want[FRAME_SLOT_HT] = h / 10;
    want[FRAME_SLOT_HO] = h % 10;
    want[FRAME_SLOT_MT] = m / 10;
    want[FRAME_SLOT_MO] = m % 10;
    want[FRAME_SLOT_ST] = s / 10;
    want[FRAME_SLOT_SO] = s % 10;
  }

  for (int i = FRAME_SLOT_COUNT - 1; i >= 0; i--)
    {
      frame_slot_t *s = &slots[i];

      if (s->frame_idx > 0)
        {
          continue;
        }

      if (s->pending)
        {
          if (want[i] != s->digit && want[i] != s->new_digit)
            {
              s->new_digit = want[i];
              s->is_wrap   = is_wrap_transition(i, s->digit, want[i]);
            }

          continue;
        }

      if (s->digit == 0xff)
        {
          s->digit     = want[i];
          s->new_digit = want[i];
          blit_frame(s->digit, 0, g_slot_x[i], g_slot_y, false);
          continue;
        }

      if (want[i] != s->digit)
        {
          s->new_digit = want[i];
          s->is_wrap   = is_wrap_transition(i, s->digit, want[i]);

          if (g_active_count < FRAME_MAX_CONCURRENT)
            {
              s->frame_idx = 1;
              s->last_tick = now;
              g_active_count++;
              blit_frame(s->digit, 1, g_slot_x[i], g_slot_y, s->is_wrap);
            }
          else
            {
              s->pending = true;
            }
        }
    }

  if (g_active_count < FRAME_MAX_CONCURRENT)
    {
      for (int i = FRAME_SLOT_COUNT - 1; i >= 0; i--)
        {
          if (g_active_count >= FRAME_MAX_CONCURRENT)
            {
              break;
            }

          frame_slot_t *s = &slots[i];
          if (!s->pending)
            {
              continue;
            }

          s->pending   = false;
          s->frame_idx = 1;
          s->last_tick = now;
          g_active_count++;
          blit_frame(s->digit, 1, g_slot_x[i], g_slot_y, s->is_wrap);
        }
    }
}

void frame_reset_slot(int slot_idx)
{
  if (slot_idx < 0 || slot_idx >= FRAME_SLOT_COUNT)
    {
      return;
    }

  frame_slot_t *s = &g_slots[slot_idx];

  if (s->frame_idx > 0 && g_active_count > 0)
    {
      g_active_count--;
    }

  s->frame_idx = 0;
  s->pending   = false;

  if (s->digit != 0xff)
    {
      blit_frame(s->digit, 0, g_slot_x[slot_idx], g_slot_y, false);
    }
}

int frame_get_slot_x(int slot_idx)
{
  if (slot_idx < 0 || slot_idx >= FRAME_SLOT_COUNT)
    {
      return 0;
    }

  return g_slot_x[slot_idx];
}

int16_t frame_get_font_ofs_x(void)
{
  return g_cfg.font_ofs_x;
}

int frame_get_card_width(void)
{
  return (int)g_cfg.img_w - (2 * (int)g_cfg.font_ofs_x);
}

void frame_set_transfer(bool active)
{
  g_transfer_active = active;
}

bool frame_is_download_active(void)
{
  return g_transfer_active;
}

void frame_tick_download_animation(void)
{
  /* LVGL download animation not available without UI framework */
}

void frame_on_cfg_downloaded(void)
{
  g_cfg_loaded = load_config();
  if (g_cfg_loaded)
    {
      compute_layout();
      Segger_RTT_printf(0, "[FRAME] cfg reloaded, files=%u\n",
                        g_cfg.file_count);
    }
}

void frame_on_file_received(void)
{
  /* LVGL progress update not available without UI framework */
}
