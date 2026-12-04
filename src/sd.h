//sd.h 


#ifndef SD_H
#define SD_H

#include <stdbool.h>
void init_spi_sdcard(void);
void disable_sdcard(void);
void enable_sdcard(void);
void sdcard_io_high_speed(void);
void init_sdcard_io(void);

bool init_sd_card(void);
bool sd_save_waveforms(const char *filename);

#endif