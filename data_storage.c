/*
 * Copyright (c) 2019-2020, Dmitry (DiSlord) dislordlive@gmail.com
 * Based on TAKAHASHI Tomohiro (TTRFTECH) edy555@gmail.com
 * All rights reserved.
 *
 * This is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation; either version 3, or (at your option)
 * any later version.
 *
 * The software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with GNU Radio; see the file COPYING.  If not, write to
 * the Free Software Foundation, Inc., 51 Franklin Street,
 * Boston, MA 02110-1301, USA.
 */
#include "ch.h"
#include "hal.h"
#include "nanovna.h"
#include <string.h>

_Static_assert(sizeof(properties_t) <= SAVE_PROP_CONFIG_SIZE, "calibration must fit its flash slot");

// Where the calibration area starts, as an absolute linker symbol: the linker
// script checks that its flash regions agree (the two are set separately)
#define DT_STR_(x) #x
#define DT_STR(x)  DT_STR_(x)
__asm__(".global __dt_save_area\n\t.equ __dt_save_area, " DT_STR(SAVE_PROP_CONFIG_ADDR));

uint16_t lastsaveid = 0;
#if SAVEAREA_MAX >= 8
#error "Increase checksum_ok type for save more cache slots"
#endif

// properties CRC check cache (max 8 slots)
static uint8_t checksum_ok = 0;

static uint32_t calibration_slot_area(int id) {
  return SAVE_PROP_CONFIG_ADDR + id * SAVE_PROP_CONFIG_SIZE;
}

static uint32_t checksum(const void *start, size_t len) {
  uint32_t *p = (uint32_t*)start;
  uint32_t value = 0;
  // align by sizeof(uint32_t)
  len = (len + sizeof(uint32_t)-1)/sizeof(uint32_t);
  while (len-- > 0)
    value = __ROR(value, 31) + *p++;
  return value;
}

#ifdef HAMSPOT_VNA
// Extend the existing config page, without changing the stock config_t format
// or any calibration slot addresses. A magic + complemented mask validates
// the optional record; old firmware simply ignores it.
#define HS_FAV_DEFAULT 0x2828u
#define HS_FAV_MAGIC 0x48534631u
uint16_t hs_favs = HS_FAV_DEFAULT;
typedef struct {
  config_t base;
  uint32_t magic, mask;
} hs_saved_config_t;
#if !defined(NANOVNA_F303)
#define HS_S21_MAGIC 0x48533231u
typedef struct {
  uint32_t magic;
  freq_t lo, hi;
  uint32_t mode;
  float terms[2][SWEEP_POINTS_MAX][2];
  uint32_t crc;
} hs_s21_t;
typedef struct { hs_saved_config_t cfg; hs_s21_t s21; } hs_config_page_t;
_Static_assert(sizeof(hs_config_page_t) <= SAVE_CONFIG_SIZE, "S21 fits config page");
_Static_assert(sizeof(hs_config_page_t) <= sizeof spi_buffer, "S21 uses display scratch");
static const hs_config_page_t *const hs_flash = (const hs_config_page_t*)SAVE_CONFIG_ADDR;
static uint32_t hs_s21_mode(void) {
  return ((uint32_t)config._band_mode << 8) | current_props._power;
}
static int hs_config_write(bool store_s21) {
  lcd_bulk_finish();
  hs_config_page_t *p = (hs_config_page_t*)spi_buffer;
  // Read all old S21 bytes before the erase. Keep the stock config and
  // favorite record format at the front of the page.
  memcpy(&p->s21, &hs_flash->s21, sizeof p->s21);
  config.magic = CONFIG_MAGIC;
  config.checksum = checksum(&config, sizeof config - sizeof config.checksum);
  p->cfg = (hs_saved_config_t){config, HS_FAV_MAGIC, (uint32_t)hs_favs | ((uint32_t)(uint16_t)~hs_favs << 16)};
  if (store_s21) {
    p->s21.magic = HS_S21_MAGIC; p->s21.lo = cal_frequency0; p->s21.hi = cal_frequency1;
    p->s21.mode = hs_s21_mode();
    memcpy(p->s21.terms, cal_data[ETERM_ET], sizeof p->s21.terms);
    p->s21.crc = checksum(&p->s21, sizeof p->s21 - sizeof p->s21.crc);
  }
  flash_program_half_word_buffer((uint16_t*)SAVE_CONFIG_ADDR, (uint16_t*)p, sizeof *p);
  return memcmp(hs_flash, p, sizeof *p) != 0;
}
bool hs_s21_save(void) { return hs_config_write(true) == 0; }
bool hs_s21_recall(freq_t lo, freq_t hi) {
  const hs_s21_t *p = &hs_flash->s21;
  if (p->magic != HS_S21_MAGIC || p->mode != hs_s21_mode() ||
      p->lo < FREQUENCY_MIN || p->hi > FREQUENCY_MAX || p->lo >= p->hi ||
      (lo && (lo < p->lo || hi > p->hi)) ||
      p->crc != checksum(p, sizeof *p - sizeof p->crc)) return false;
  cal_frequency0 = p->lo; cal_frequency1 = p->hi;
  cal_sweep_points = SWEEP_POINTS_MAX; cal_power = current_props._power;
  memcpy(cal_data[ETERM_ET], p->terms, sizeof p->terms);
  // Recalled S21 coefficients are already corrected; no second cal_done().
  cal_status = CALSTAT_APPLY | CALSTAT_ET | CALSTAT_ISOLN;
  lastsaveid = NO_SAVE_SLOT;
  return true;
}
#endif
_Static_assert(sizeof(hs_saved_config_t) <= SAVE_CONFIG_SIZE, "HamSpot settings fit config page");
#endif

int config_save(void) {
#if defined(HAMSPOT_VNA) && !defined(NANOVNA_F303)
  return hs_config_write(false);
#else
  // Apply magic word and calculate checksum
  config.magic = CONFIG_MAGIC;
  config.checksum = checksum(&config, sizeof config - sizeof config.checksum);

  // write to flash
#ifdef HAMSPOT_VNA
  hs_saved_config_t record = {config, HS_FAV_MAGIC, (uint32_t)hs_favs | ((uint32_t)(uint16_t)~hs_favs << 16)};
  flash_program_half_word_buffer((uint16_t*)SAVE_CONFIG_ADDR, (uint16_t*)&record, sizeof record);
  return memcmp((const void*)SAVE_CONFIG_ADDR, &record, sizeof record) != 0;
#else
  flash_program_half_word_buffer((uint16_t*)SAVE_CONFIG_ADDR, (uint16_t*)&config, sizeof(config_t));
#endif
  return 0;
#endif
}

int config_recall(void) {
  const config_t *src = (const config_t*)SAVE_CONFIG_ADDR;

#ifdef HAMSPOT_VNA
  hs_favs = HS_FAV_DEFAULT;
#endif
  if (src->magic != CONFIG_MAGIC || checksum(src, sizeof *src - sizeof src->checksum) != src->checksum)
    return -1;
  // duplicated saved data onto sram to be able to modify marker/trace
  memcpy(&config, src, sizeof(config_t));
#ifdef HAMSPOT_VNA
  const hs_saved_config_t *record = (const hs_saved_config_t*)src;
  uint32_t mask = record->mask;
  if (record->magic == HS_FAV_MAGIC && (uint16_t)(mask ^ (mask >> 16)) == 0xffff)
    hs_favs = (uint16_t)mask;
#endif
  return 0;
}

int caldata_save(uint32_t id) {
  if (id >= SAVEAREA_MAX)
    return -1;

  // Apply magic word and calculate checksum
  current_props.magic = PROPERTIES_MAGIC;
  current_props.checksum = checksum(&current_props, sizeof current_props - sizeof current_props.checksum);

  // write to flash
  uint16_t *dst = (uint16_t*)calibration_slot_area(id);
  flash_program_half_word_buffer(dst, (uint16_t*)&current_props, sizeof(properties_t));

  lastsaveid = id;
  return 0;
}

// DipStick: read a slot back after saving. False if flash does not hold what was
// written (on H4s whose chip reports 128 KB, the upper flash is not guaranteed)
#ifdef HAMSPOT_VNA
__attribute__((used,noipa))
#endif
bool caldata_verify(uint32_t id) {
  if (id >= SAVEAREA_MAX)
    return false;
  return memcmp((const void *)calibration_slot_area(id), &current_props, sizeof(properties_t)) == 0;
}

const properties_t * get_properties(uint32_t id) {
  if (id >= SAVEAREA_MAX)
    return NULL;
  // point to saved area on the flash memory
  properties_t *src = (properties_t*)calibration_slot_area(id);
  // Check crc cache mask (made it only 1 time)
  if (checksum_ok&(1<<id))
    return src;
  if (src->magic != PROPERTIES_MAGIC || checksum(src, sizeof *src - sizeof src->checksum) != src->checksum)
    return NULL;
  checksum_ok|=1<<id;
  return src;
}

int caldata_recall(uint32_t id) {
  lastsaveid = NO_SAVE_SLOT;
  if (id == NO_SAVE_SLOT)
    return 0;
  // point to saved area on the flash memory
  const properties_t *src = get_properties(id);
  if (src == NULL){
//  load_default_properties();
    return 1;
  }
  // active configuration points to save data on flash memory
  lastsaveid = id;
  // duplicated saved data onto sram to be able to modify marker/trace
  memcpy(&current_props, src, sizeof(properties_t));
#ifdef __DT_LITE__
  // Lite shows frequency-domain readings only. A slot saved by the stock firmware with TDR on
  // (or one saved from it) keeps that bit: cleared here, in RAM only, or every sweep is turned
  // into time domain samples and SWR reads a flat 1.0 (jnicola, #218). The slot is not rewritten.
  props_mode &= ~DOMAIN_MODE;
#endif
  return 0;
}

void clear_all_config_prop_data(void) {
  lastsaveid = NO_SAVE_SLOT;
  checksum_ok = 0;
  // unlock and erase flash pages
  flash_erase_pages(SAVE_PROP_CONFIG_ADDR, SAVE_FULL_AREA_SIZE);
}

