#ifndef __APPS_EXAMPLES_FLIPCLOCK_CLOCK_FRAME_H
#define __APPS_EXAMPLES_FLIPCLOCK_CLOCK_FRAME_H

#include <stdint.h>
#include <stdbool.h>

enum
{
  FRAME_SLOT_HT,
  FRAME_SLOT_HO,
  FRAME_SLOT_MT,
  FRAME_SLOT_MO,
  FRAME_SLOT_ST,
  FRAME_SLOT_SO,
  FRAME_SLOT_COUNT
};

void    frame_init(void);
void    frame_process(void);
void    frame_reset_slot(int slot_idx);
int     frame_get_slot_x(int slot_idx);
int16_t frame_get_font_ofs_x(void);
int     frame_get_card_width(void);
void    frame_set_transfer(bool active);
bool    frame_is_download_active(void);
void    frame_tick_download_animation(void);
void    frame_on_cfg_downloaded(void);
void    frame_on_file_received(void);

#endif /* __APPS_EXAMPLES_FLIPCLOCK_CLOCK_FRAME_H */
