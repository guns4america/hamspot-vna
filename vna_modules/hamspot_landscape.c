/*
 * HamSpot VNA landscape UI preview for NanoVNA-H.
 * Based on DipStick Lite by Dude Tested and Friends, NanoVNA-D and NanoVNA.
 * GPL v3 or later. Included by dtl_ui.c; no framebuffer or extra sweep storage.
 */
#define HS_GRAPH_X 142
#define HS_GRAPH_Y 53
#define HS_GRAPH_W 170
#define HS_GRAPH_H 110
#define HS_CHART_X 24
#define HS_CHART_Y 52
#define HS_CHART_W 288
#define HS_CHART_H 125
#define HS_GRID_Y 20

// Compact original 20x20 one-bit launcher icons, drawn directly to the LCD.
static const uint32_t hs_icons[12][20] = {
  {0x00000,0x00000,0x00000,0x03800,0x03800,0x06c00,0x06c00,0x0cc00,0x0cc00,0x18600,0x7867e,0x7867e,0x003c0,0x003c0,0x00380,0x00380,0x00380,0x00380,0x00000,0x00000},
  {0x00000,0x00000,0x00018,0x0003c,0x0003c,0x0003c,0x0003c,0x0063c,0x00f3c,0x00f3c,0x00f3c,0x00f3c,0x18f3c,0x3cf3c,0x3cf3c,0x3cf3c,0x3cf3c,0x3cf3c,0x18618,0x00000},
  {0x00000,0x00000,0x08208,0x08208,0x1c208,0x3e208,0x3e21c,0x3e23e,0x1c23e,0x0823e,0x0821c,0x08708,0x08f88,0x08f88,0x08f88,0x08708,0x08208,0x08208,0x08208,0x00000},
  {0x00000,0x00200,0x00200,0x00700,0x00700,0x00700,0x00f80,0x7ffff,0x3fffe,0x0fff8,0x07ff0,0x03fe0,0x03fe0,0x03fe0,0x03fe0,0x078f0,0x07070,0x04010,0x00000,0x00000},
  {0x00000,0x03f80,0x07fe0,0x0e070,0x1e038,0x3901c,0x311fc,0x60a0e,0x60407,0x60b06,0x7fffe,0x60b06,0x60407,0x30a0c,0x391fc,0x1d038,0x0e070,0x07fe0,0x03f80,0x02000},
  {0x00200,0x01f80,0x07fe0,0x0e270,0x1c038,0x38f1c,0x31f8c,0x630c6,0x66066,0x66266,0x66766,0x66266,0x630c6,0x31f8c,0x38f1c,0x1c038,0x0e270,0x07fe0,0x01f80,0x00200},
  {0x00000,0x020e0,0x071e0,0x07fe0,0x07fe0,0x07ffe,0x7ffff,0x7f8fe,0x7f07e,0x3e03c,0x1e03c,0x1e03e,0x3f07f,0x3f8ff,0x7ffff,0x3fff0,0x03ff0,0x03ff0,0x03c70,0x03820},
  {0x18f8c,0x31fc6,0x23262,0x06730,0x00700,0x00700,0x00700,0x00700,0x00700,0x00d80,0x00d80,0x00880,0x018c0,0x01fc0,0x03fe0,0x03060,0x03060,0x06030,0x07ff0,0x07ff0},
  {0x00000,0x00000,0x30000,0x30000,0x30004,0x3400e,0x3e00c,0x3701c,0x33038,0x33830,0x31c60,0x30ee0,0x307c0,0x30380,0x30380,0x30100,0x30000,0x3fffe,0x3fffe,0x00000},
  {0x00000,0x00000,0x00000,0x3fffc,0x7fffe,0x60006,0x6ccc6,0x6ccc6,0x60006,0x60006,0x6ccc6,0x6ccc6,0x60006,0x67fe6,0x67fe6,0x7fffe,0x3fffc,0x00000,0x00000,0x00000},
  {0x00000,0x00000,0x00000,0xf0000,0xf0000,0xff000,0xff000,0xf3000,0x03000,0x03fe0,0x03fe0,0x00060,0x0006f,0x0006f,0x0007f,0x0007f,0x0000f,0x00000,0x00000,0x00000},
  {0x00000,0x01f80,0x07fe0,0x0e070,0x1c038,0x38f1c,0x31f8c,0x630c6,0x66666,0x66f66,0x66f66,0x66666,0x630c6,0x31f8c,0x38f1c,0x1c038,0x0e070,0x07fe0,0x01f80,0x00000},
};

#ifdef DT_LITE_SMITH
#define HS_SMITH_ITEM LM_SMITH
#define HS_SMITH_LABEL "Smith"
#else
#define HS_SMITH_ITEM LM_CHART
#define HS_SMITH_LABEL "Chart"
#endif
// Page-major launcher: six features, gear, page navigation for touch and jog.
static const uint8_t hs_home_items[] = {LM_CHECK, LM_HF, LM_DUAL, LM_FAV, LM_TUNE, LM_CAL, LM_SET, LM_ADV};
static const uint8_t hs_advanced_items[] = {HS_SMITH_ITEM, LM_CHART, LM_CUSTOM, LM_CABLE, LM_COAX, LM_HF_OVERVIEW, LM_SET, LM_HOME, LM_FILTER};
static const char *const hs_home_labels[] = {"SWR", "All Bands", "2m/70cm", "Favorites", "Tune", "Calibrate"};
static const char *const hs_advanced_labels[] = {HS_SMITH_LABEL, "SWR\nChart", "Custom", "Cable\nCheck", "Coax Test", "HF\nOverview"};
static const uint8_t hs_icon_ids[] = {0,1,7,3,2,5,4,8,9,10,11,1};
static const pixel_t hs_icon_colors[] = {C_ACCENT, C_GOOD, C_ACCENT, RGB565(255,218,90), RGB565(255,184,70), RGB565(36,212,204),
  RGB565(190,158,250), C_ACCENT, C_ACCENT, RGB565(255,184,70), C_GOOD, RGB565(36,212,204)};

static bool hs_cal_saved(int range) {
  freq_t lo = l_cal_lo(range), hi = l_cal_hi(range);
  return hi > lo && dt_cal_slot_for(lo, hi) >= 0;
}
static int hs_cal_count(void) {
  int count = 0;
  for (int i = 0; i < L_CAL_PRESETS; i++) if (hs_cal_saved(i)) count++;
  return count;
}
static void hs_icon(int x, int y, int icon, int scale, pixel_t color) {
  // Batch contiguous lit pixels into horizontal spans; no extra RAM buffer.
  for (int r = 0; r < 20; r++) {
    uint32_t bits = hs_icons[icon][r];
    for (int c = 0; c < 20;) {
      if (!(bits & (1u << (19 - c)))) { c++; continue; }
      int start = c++;
      while (c < 20 && (bits & (1u << (19 - c)))) c++;
      l_fill(x + start * scale, y + r * scale, (c - start) * scale, scale, color);
    }
  }
}
static void hs_launcher_move(int dir) {
  const uint8_t *items = L.view == LV_MENU ? hs_home_items : hs_advanced_items;
  int n = L.view == LV_ADVANCED ? 9 : 8, i = 0;
  while (i < n && items[i] != L.sel) i++;
  if (i >= n) i = dir > 0 ? n - 1 : 0;
  L.sel = items[(i + dir + n) % n];
  L.dirty = true;
}
static int hs_launcher_hit(int x, int y) {
  bool advanced = L.view == LV_ADVANCED;
  const uint8_t *items = advanced ? hs_advanced_items : hs_home_items;
  if (y < 30 && x >= 278) return LM_SET;
  if (y >= 200 && x >= 4 && x < 316) return advanced ? (x < 160 ? LM_HOME : LM_FILTER) : LM_ADV;
  if (y < 32 || y >= 195 || x < 4 || x >= 316) return -1;
  int col = (x - 4) / 106, row = (y - 32) / 83;
  if (col > 2 || row > 1 || (x - 4) % 106 >= 100 || (y - 32) % 83 >= 80) return -1;
  return items[row * 3 + col];
}
static void hs_launcher(void) {
  char b[28];
  bool advanced = L.view == LV_ADVANCED;
  const uint8_t *items = advanced ? hs_advanced_items : hs_home_items;
  const char *const *labels = advanced ? hs_advanced_labels : hs_home_labels;
  int page = advanced ? 6 : 0;
  l_fill(0, 0, L_W, L_H, C_BG);
  l_fill(0, 0, L_W, 29, C_HEADER);
  l_text(8, 5, 0, 2, C_ACCENT, C_HEADER, "HamSpot VNA");
  l_battery();
  l_text(222, 10, 2, 1, C_MUTED, C_HEADER, advanced ? "2/2" : "1/2");
  l_fill(279, 1, 39, 27, L.sel == LM_SET ? C_ACCENT : C_KEY);
  hs_icon(289, 4, 6, 1, L.sel == LM_SET ? C_BG : C_TEXT);
  for (int i = 0; i < 6; i++) {
    int x = 4 + i % 3 * 106, y = 32 + i / 3 * 83;
    bool selected = L.sel == items[i];
    l_fill(x, y + 2, 100, 76, C_KEY);
    l_fill(x + 2, y, 96, 80, C_KEY);
    if (selected) l_fill(x + 2, y + 3, 3, 74, C_ACCENT);
    // Use two large-font lines instead of shrinking long feature names.
    const char *second = strchr(labels[i], '\n');
    l_fill(x + 26, y, 48, 40, C_HEADER);
    hs_icon(x + 30, y, hs_icon_ids[page + i], 2, hs_icon_colors[page + i]);
    if (second) {
      int h = l_font_h(2);
      l_text(x + 50, y + 80 - 2 * h, 1, 2, C_TEXT, C_KEY, labels[i]);
      l_text(x + 50, y + 80 - h, 1, 2, C_TEXT, C_KEY, second + 1);
    } else l_text(x + 50, y + 49, 1, 2, C_TEXT, C_KEY, labels[i]);
    if (!advanced && i == 0) {
      if (dt_band >= 0 && dt_band < DT_BANDS_ALL) {
        bool saved = dt_band_cal_slot(dt_band) >= 0;
        plot_printf(b, sizeof b, "%s %s", dt_bands[dt_band].name, saved ? "CAL OK" : "NEEDS CAL");
        if (l_width_f(&dt_font_smallb, b) > 96) strcpy(b, saved ? "CAL SAVED" : "NEEDS CAL");
        l_text(x + 50, y + 66, 1, 1, saved ? C_GOOD : C_WARN, C_KEY, b);
      } else l_text(x + 50, y + 66, 1, 1, C_MUTED, C_KEY, "Select band");
    } else if (!advanced && i == 2) {
      bool saved = dt_band_cal_slot(11) >= 0 && dt_band_cal_slot(13) >= 0;
      l_text(x + 50, y + 66, 1, 1, saved ? C_GOOD : C_WARN, C_KEY, saved ? "CAL SAVED" : "NEEDS CAL");
    } else if (!advanced && i == 5) {
      int saved = hs_cal_count();
      plot_printf(b, sizeof b, "%d/4 SAVED", saved);
      l_text(x + 50, y + 66, 1, 1, saved == L_CAL_PRESETS ? C_GOOD : C_WARN, C_KEY, b);
    } else if (advanced && i == 2) {
      bool saved = dt_custom_hi > dt_custom_lo && dt_band_cal_slot(DT_BAND_CUSTOM) >= 0;
      l_text(x + 50, y + 66, 1, 1, saved ? C_GOOD : dt_custom_hi ? C_WARN : C_MUTED,
        C_KEY, dt_custom_hi ? saved ? "CAL SAVED" : "NEEDS CAL" : "SET RANGE");
    }
  }
  bool nav = L.sel == (advanced ? LM_HOME : LM_ADV);
  l_fill(4, 201, advanced ? 152 : 312, 35, nav ? C_ACCENT : C_KEY);
  l_text(advanced ? 80 : 160, 210, 1, 2, nav ? C_BG : C_TEXT, nav ? C_ACCENT : C_KEY, advanced ? "< Home" : "More tools >");
  if (advanced) {
    bool sel = L.sel == LM_FILTER;
    l_fill(164, 201, 152, 35, sel ? C_ACCENT : C_KEY);
    l_text(240, 210, 1, 2, sel ? C_BG : C_TEXT, sel ? C_ACCENT : C_KEY, "Filter S21");
  }
  const char *keys[4] = {NULL,NULL,NULL,NULL}; L_KEYS_HOOK(keys); (void)keys;
}
static int hs_grid_cols(void) { return L.view == LV_BANDS ? 4 : 2; }
static int hs_grid_h(void) { return L.view == LV_BANDS || L.view == LV_CAL_SETUP ? 40 : 34; }
static int hs_grid_hit(int x, int y, int n) {
  int cols = hs_grid_cols(), w = L_W / cols, h = hs_grid_h();
  if (y < HS_GRID_Y) return -1;
  int row = (y - HS_GRID_Y) / h, col = x / w;
  if (row >= L_ROWS / cols || col >= cols || x % w < 2 || x % w >= w - 2 ||
      (y - HS_GRID_Y) % h < 2 || (y - HS_GRID_Y) % h >= h - 2) return -1;
  int i = L.top + row * cols + col;
  return i < n ? i : -1;
}

static void hs_grid(const char *title, int n, const char *(*label)(int), const char *(*value)(int)) {
  int cols = hs_grid_cols(), cw = L_W / cols, rh = hs_grid_h();
  L.top = L.sel - L.sel % L_ROWS;
  l_title(title, NULL);
  l_fill(0, L_BAR_H, L_W, L_KEYS_Y - L_BAR_H, C_BG);
  for (int r = 0; r < L_ROWS; r++) {
    int i = L.top + r;
    if (i >= n) break;
    int x = r % cols * cw + 2, y = HS_GRID_Y + r / cols * rh + 2;
    bool selected = i == L.sel;
    const char *name = label(i), *val = value ? value(i) : NULL;
    char detail[40];
    pixel_t vc = C_MUTED;
    if (L.view == LV_BANDS) {
      bool saved = dt_band_cal_slot(i) >= 0;
      val = i == DT_BAND_CUSTOM && !dt_custom_hi ? "SET RANGE" : saved ? "CAL SAVED" : "NEEDS CAL";
      vc = saved ? C_GOOD : C_WARN;
    } else if (L.view == LV_CAL_SETUP) {
      bool saved = hs_cal_saved(i);
      const char *status = i == L_CAL_PRESETS && !dt_custom_hi ? "SET IN BANDS" : saved ? "SAVED" : "NEEDED";
      if (i == L_CAL_PRESETS && !dt_custom_hi) val = status;
      else {
        plot_printf(detail, sizeof detail, "%s / %s", val, status);
        val = l_width_f(&dt_font_smallb, detail) <= cw - 10 ? detail : status;
      }
      vc = saved ? C_GOOD : C_WARN;
    }
    // Keep the compact band grid legible without rendering a long label beyond its cell.
    int size = l_width_f(&dt_font_big, name) <= cw - 12 ? 2 : 1;
    pixel_t fg = selected ? C_ACCENT : C_TEXT;
    l_fill(x, y, cw - 4, rh - 4, C_KEY);
    if (selected) l_fill(x, y, 3, rh - 4, C_ACCENT);
    l_text(x + (cw - 4) / 2, y + (val ? 3 : (rh - 4 - l_font_h(size)) / 2), 1, size, fg, C_KEY, name);
    if (val) l_text(x + (cw - 4) / 2, y + rh - 17, 1, 1, vc, C_KEY, val);
  }
  // The band grid allows all 16 amateur presets on the first page, additional
  // service presets and Custom on the second. Jog scrolls across the same ordering.
  if (L.view == LV_BANDS) {
    l_text(6, 183, 0, 1, C_MUTED, C_BG, L.top ? "Other bands" : "Amateur bands");
    l_text(L_W - 6, 183, 2, 1, C_ACCENT, C_BG, L.top ? "2/2" : "1/2");
    l_fill(112, 181, 96, 17, C_KEY);
    l_text(L_W / 2, 183, 1, 1, C_ACCENT, C_KEY, "CUSTOM");
  }
}

// Fixed-width instrument digits: every numeric SWR has the same height and
// width. No large proportional glyph can make the readout shrink to tiny text.
static void hs_digit(int x, int y, unsigned d, pixel_t c) {
  static const uint8_t masks[10] = {0x3f,0x06,0x5b,0x4f,0x66,0x6d,0x7d,0x07,0x7f,0x6f};
  static const uint8_t rect[7][4] = {
    {5,0,16,5}, {21,5,5,13}, {21,23,5,14}, {5,37,16,5},
    {0,23,5,14}, {0,5,5,13}, {5,18,16,5}
  };
  for (int i = 0; i < 7; i++) if (masks[d] & (1u << i))
    l_fill(x + rect[i][0], y + rect[i][1], rect[i][2], rect[i][3], c);
}

static void hs_swr_value(int x, int y, int width, float swr, bool valid, bool calibrated) {
  pixel_t c = valid && calibrated ? l_swr_color(swr) : C_MUTED;
  l_fill(x - width / 2, y, width, 42, C_BG);
  if (!valid || !(swr >= 1.0f)) {
    l_fill(x - 16, y + 19, 32, 5, C_MUTED);
  } else if (!(swr < 9.995f)) {
    l_text(x, y + 11, 1, 2, c, C_BG, "HIGH");
  } else {
    unsigned v = (unsigned)(swr * 100.0f + 0.5f);
    if (v >= 1000) { l_text(x, y + 11, 1, 2, c, C_BG, "HIGH"); return; }
    // 3 digits plus decimal point and gaps, centered (100 pixels).
    int a = x - 50;
    hs_digit(a, y, v / 100, c);
    l_fill(a + 30, y + 36, 6, 6, c);
    hs_digit(a + 40, y, v / 10 % 10, c);
    hs_digit(a + 70, y, v % 10, c);
  }
}

// Minimum of actual acquired points inside the configured band, not the
// additional half-band margins. Region and custom limits follow DipStick.
static bool hs_band_min(float *best, freq_t *at) {
  if (dt_band < 0 || dt_band >= DT_BANDS_ALL || sweep_points < 2) return false;
  freq_t lo = dt_band_lo(dt_band), hi = dt_band_hi(dt_band);
  if (hi <= lo) return false;
  bool found = false;
  for (int i = 0; i < sweep_points; i++) {
    freq_t f = getFrequency(i);
    if (f < lo) continue;
    if (f > hi) break;
    float v = dt_swr_point(i);
    if (!(v >= 1.0f)) continue;
    if (!found || v < *best) { *best = v; *at = f; found = true; }
  }
  return found;
}

static const char *hs_sweep_edge(uint8_t flags) {
  if (flags & 0x20) return "FLAT";
  if (flags & 0x01) return "LOW EDGE";
  if (flags & 0x02) return "HIGH EDGE";
  return "";
}

// User-requested dip search; never expand beyond the loaded calibration,
// never write calibration or custom range, and stop after three expansions.
static void hs_wide_expand(void) {
  if (!L.have) return;
  if (!l_cal_ok() || !(L.res.flags & 0x80) || (L.res.flags & 0x60)) { hs_wide = 2; return; }
  unsigned edge = L.res.flags & 3;
  if (!edge && hs_wide_steps) { hs_wide = 3; return; }
  if (hs_wide_steps >= 3) { hs_wide = 2; return; }
  freq_t lo = frequency0, hi = frequency1, span = hi - lo;
  if (!span || lo < cal_frequency0 || hi > cal_frequency1) { hs_wide = 2; return; }
  freq_t floor = cal_frequency0 > FREQUENCY_MIN ? cal_frequency0 : FREQUENCY_MIN;
  freq_t ceil = cal_frequency1 < FREQUENCY_MAX ? cal_frequency1 : FREQUENCY_MAX;
  if (lo < floor || hi > ceil) { hs_wide = 2; return; }
  if (!edge || (edge & 1)) lo -= span < lo - floor ? span : lo - floor;
  if (!edge || (edge & 2)) hi += span < ceil - hi ? span : ceil - hi;
  if (lo == frequency0 && hi == frequency1) { hs_wide = 2; return; }
  hs_wide_steps++;
  set_sweep_frequency(ST_START, lo);
  set_sweep_frequency(ST_STOP, hi);
  L.have = false; L.dirty = true;
}

static const char *const hs_span_names[] = {"Normal", "2x", "5x", "Wide"};
static void hs_span_apply(int mode) {
  freq_t t = dt_target_freq;
  if (dt_band >= 0) dt_select_band(dt_band);
  hs_wide = hs_wide_steps = 0;
  hs_span_mode = 0;
  if (mode && l_cal_ok()) {
    freq_t lo = frequency0, hi = frequency1;
    freq_t floor = cal_frequency0 > FREQUENCY_MIN ? cal_frequency0 : FREQUENCY_MIN;
    freq_t ceil = cal_frequency1 < FREQUENCY_MAX ? cal_frequency1 : FREQUENCY_MAX;
    freq_t extra = (hi - lo) / 2;
    if (mode == 2) extra *= 4;
    if (mode == 3 || extra >= lo - floor) lo = floor; else lo -= extra;
    if (mode == 3 || extra >= ceil - hi) hi = ceil; else hi += extra;
    set_sweep_frequency(ST_START, lo); set_sweep_frequency(ST_STOP, hi);
    hs_span_mode = mode;
  }
  if (t >= frequency0 && t <= frequency1) dt_target_freq = t;
  L.have = false; l_go(LV_CHECK, 0);
}
static void hs_span_screen(void) {
  l_title("SWEEP WIDTH", NULL);
  l_fill(0, L_BAR_H, L_W, L_KEYS_Y - L_BAR_H, C_BG);
  for (int i = 0; i < 4; i++) {
    int x = 4 + (i % 2) * 160, y = 30 + (i / 2) * 72;
    pixel_t bg = i == L.sel ? C_ACCENT : C_KEY;
    l_fill(x, y, 152, 66, bg);
    l_text(x + 76, y + 20, 1, 2, i == L.sel ? C_BG : C_TEXT, bg, hs_span_names[i]);
  }
  l_text(160, 181, 1, 1, l_cal_ok() ? C_MUTED : C_WARN, C_BG,
    l_cal_ok() ? "Limited to calibrated range" : "Calibrate to widen sweep");
  l_keys("BACK", NULL, NULL, NULL);
}

static void hs_wide_toggle(void) {
  if (dt_band < 0) return;
  if (hs_wide) {
    freq_t t = dt_target_freq;
    dt_select_band(dt_band);
    if (t >= frequency0 && t <= frequency1) dt_target_freq = t;
    hs_wide = hs_wide_steps = hs_span_mode = 0;
    L.have = false; L.dirty = true;
  } else if (L.have && l_cal_ok() && (L.res.flags & 0x80) && !(L.res.flags & 0x60)) {
    hs_wide = 1; hs_wide_steps = 0;
    hs_wide_expand(); L.dirty = true;
  }
}

// Favorites are saved in an optional record on the existing config page.
extern uint16_t hs_favs;
static uint16_t hs_fav_original;
static bool hs_edit_fav, hs_fav_error;
static void hs_fav_finish(void) {
  if (hs_edit_fav && (hs_favs != hs_fav_original || hs_fav_error)) {
    hs_fav_error = config_save() != 0;
  }
  hs_edit_fav = false;
}
static int hs_tile_band(int tile, int filter) {
  for (int b = 0; b < 16; b++)
    if (!filter || (filter == 1 ? (hs_favs & (1u << b)) : (b == 11 || b == 13))) {
      if (tile-- == 0) return b;
    }
  return -1;
}
static void hs_fav_open(void) {
  hs_edit_fav = false; int b = hs_tile_band(0, true); l_go(LV_FAV, b < 0 ? 0 : b);
}
static void hs_fav_move(int dir) {
  for (int i = 0; i < 16; i++) {
    L.sel = (L.sel + 16 + dir) % 16;
    if (hs_edit_fav || (hs_favs & (1u << L.sel))) break;
  }
  L.dirty = true;
}
static void hs_fav_select(int b) {
  if (b < 0 || b >= 16) return;
  L.sel = b;
  if (hs_edit_fav) { hs_favs ^= (1u << b); L.dirty = true; }
  else if (hs_favs & (1u << b)) { l_open_band(b); l_go(LV_CHECK, 0); }
}
static void hs_fav_key(int k) {
  if (k == 0) { hs_fav_finish(); l_go(LV_MENU, LM_FAV); }
  else if (k == 1) {
    if (hs_edit_fav) hs_fav_finish();
    else { hs_edit_fav = true; hs_fav_original = hs_favs; }
    if (!hs_edit_fav && !(hs_favs & (1u << L.sel))) hs_fav_move(1);
    L.dirty = true;
  }
  else if (k == 2 && hs_edit_fav) { hs_favs = 0xffff; L.dirty = true; }
  else if (k == 3) { if (hs_edit_fav) { hs_fav_finish(); if (!(hs_favs & (1u << L.sel))) hs_fav_move(1); L.dirty = true; } else hs_fav_select(L.sel); }
}

#define HS_NOCAL 65535u
#define HS_HIGH  65534u
#define HS_OPEN  65533u
static struct {
  uint16_t result[16], points;
  freq_t lo, hi, target;
  int8_t index, cal_slot;
  uint8_t mode; // 0 all, 1 favorites, 2 dual band
  bool running, had_cal;
} hs_scan;

// A separate calibrated 101-point sweep per band; no config or cal saves.
// Restore the previous range when stopped or done, including USB takeover.
static void hs_multi_stop(void) {
  if (!hs_scan.running) return;
  hs_scan.running = false;
  if (dt_band >= 0) {
    dt_select_band(dt_band);
    if (hs_scan.lo >= cal_frequency0 && hs_scan.hi <= cal_frequency1 && l_cal_ok()) {
      set_sweep_frequency(ST_START, hs_scan.lo);
      set_sweep_frequency(ST_STOP, hs_scan.hi);
    }
  } else {
    if (hs_scan.cal_slot >= 0) load_properties(hs_scan.cal_slot);
    else cal_status &= ~CALSTAT_APPLY;
    set_sweep_frequency(ST_START, hs_scan.lo);
    set_sweep_frequency(ST_STOP, hs_scan.hi);
  }
  if (!hs_scan.had_cal) cal_status &= ~CALSTAT_APPLY;
  set_sweep_points(hs_scan.points);
  if (hs_scan.target >= frequency0 && hs_scan.target <= frequency1) dt_target_freq = hs_scan.target;
  L.have = false; L.dirty = true;
}
static void hs_multi_next(void) {
  while (++hs_scan.index < 16) {
    int b = hs_scan.index;
    if (hs_scan.mode == 1 && !(hs_favs & (1u << b))) continue;
    if (hs_scan.mode == 2 && b != 11 && b != 13) continue;
    freq_t lo = dt_band_lo(b), hi = dt_band_hi(b);
    int slot = dt_cal_slot_for(lo, hi);
    if (slot < 0 || load_properties(slot) != 0 || !l_cal_ok()) {
      hs_scan.result[b] = HS_NOCAL; continue;
    }
    set_sweep_points(SWEEP_POINTS_MAX);
    set_sweep_frequency(ST_START, lo);
    set_sweep_frequency(ST_STOP, hi);
    dt_enter();
    L.have = false; L.dirty = true;
    return;
  }
  hs_multi_stop();
}
static void hs_multi_start(void) {
  if (hs_scan.running) return;
  memset(hs_scan.result, 0, sizeof hs_scan.result);
  hs_scan.lo = frequency0; hs_scan.hi = frequency1;
  hs_scan.points = sweep_points; hs_scan.target = dt_target_freq;
  hs_scan.had_cal = l_cal_ok();
  hs_scan.cal_slot = hs_scan.had_cal ? dt_cal_slot_for(frequency0, frequency1) : -1;
  hs_scan.index = -1; hs_scan.running = true;
  hs_multi_next();
}
static void hs_multi_result(void) {
  int b = hs_scan.index;
  if (b < 0 || b >= 16 || frequency0 != dt_band_lo(b) || frequency1 != dt_band_hi(b) ||
      sweep_points != SWEEP_POINTS_MAX || !l_cal_ok()) { hs_multi_stop(); return; }
  dt_analyze(&L.res);
  float v = L.res.swr;
  hs_scan.result[b] = (L.res.flags & 0x40) ? HS_OPEN :
      !(L.res.flags & 0x80) || !(v >= 1.0f && v < 100.0f) ? HS_HIGH :
      (uint16_t)(v * 100.0f + 0.5f);
  hs_multi_next();
}
static void hs_multi_open(int mode) { hs_scan.mode = mode; memset(hs_scan.result, 0, sizeof hs_scan.result); l_go(LV_MULTI, 0); }
// Always-visible direct scan-scope controls.
#define HS_SCOPE_Y 21
#define HS_SCOPE_H 21
#define HS_SCAN_GRID_Y 45
#define HS_SCAN_GRID_RH 35
static void hs_multi_mode(int mode) {
  if (hs_scan.running || hs_scan.mode == mode) return;
  hs_scan.mode = mode;
  memset(hs_scan.result, 0, sizeof hs_scan.result);
  L.dirty = true;
}
static void hs_multi_key(int k) {
  if (k == 0) { hs_multi_stop(); l_go(LV_MENU, LM_HF); }
  else if (k == 3) { if (hs_scan.running) hs_multi_stop(); else hs_multi_start(); }
  else if (!hs_scan.running && k == 1) { hs_hf_launcher = false; l_hf_open(); }
}
static void hs_multi_grid(bool favorites) {
  char b[20];
  l_title(favorites ? (hs_edit_fav ? "EDIT FAVORITES" : "FAVORITES") :
          (hs_scan.running ? "SCANNING" : hs_scan.mode == 2 ? "2m / 70cm" : "MULTI-BAND"), NULL);
  l_fill(0, L_BAR_H, L_W, L_KEYS_Y - L_BAR_H, C_BG);
  int filtered = favorites ? !hs_edit_fav : hs_scan.mode;
  bool dual = !favorites && hs_scan.mode == 2;
  if (!favorites) {
    static const char *const modes[] = {"ALL", "FAVORITES", "2m/70cm"};
    for (int m = 0; m < 3; m++) {
      int x = m * 106 + 2;
      bool active = hs_scan.mode == m;
      pixel_t bg = active ? C_ACCENT : C_KEY;
      l_fill(x, HS_SCOPE_Y, 102, HS_SCOPE_H, bg);
      l_text(x + 51, HS_SCOPE_Y + 5, 1, 1, active ? C_BG : hs_scan.running ? C_MUTED : C_TEXT, bg, modes[m]);
    }
  }
  for (int tile = 0; tile < 16; tile++) {
    int i = hs_tile_band(tile, filtered);
    if (i < 0) break;
    bool fav = (hs_favs & (1u << i)) != 0;
    int x = dual ? tile * 160 + 4 : tile % 4 * 80 + 2;
    int y = dual ? HS_SCAN_GRID_Y : favorites ? 24 + tile / 4 * 40 : HS_SCAN_GRID_Y + tile / 4 * HS_SCAN_GRID_RH;
    int w = dual ? 152 : 76, h = dual ? 135 : favorites ? 36 : HS_SCAN_GRID_RH - 3;
    pixel_t bg = favorites && hs_edit_fav && fav ? C_HEADER : C_KEY;
    l_fill(x, y, w, h, bg);
    if ((favorites && L.sel == i) || (!favorites && hs_scan.running && hs_scan.index == i))
      l_fill(x, y, 3, h, C_ACCENT);
    l_text(x + w / 2, y + (dual ? 12 : 1), 1, 2, fav ? C_ACCENT : C_TEXT, bg, dt_bands[i].name);
    pixel_t c = C_MUTED;
    if (favorites) {
      bool saved = dt_band_cal_slot(i) >= 0;
      strcpy(b, hs_edit_fav ? (fav ? "ON" : "OFF") : (saved ? "CAL SAVED" : "NEEDS CAL"));
      if (!hs_edit_fav) c = saved ? C_GOOD : C_WARN;
    }
    else {
      unsigned v = hs_scan.result[i];
      if (v == HS_NOCAL) { strcpy(b, "NO CAL"); c = C_WARN; }
      else if (v == HS_OPEN) { strcpy(b, "HIGH/OPEN"); c = C_WARN; }
      else if (v == HS_HIGH) { strcpy(b, "HIGH"); c = C_BAD; }
      else if (!v) {
        if (hs_scan.running && hs_scan.index == i) strcpy(b, "SCAN...");
        else if (dt_band_cal_slot(i) < 0) { strcpy(b, "NO CAL"); c = C_WARN; }
        else strcpy(b, "-");
      }
      else { plot_printf(b, sizeof b, "%.2f", ARG_F((float)v / 100.0f)); c = l_swr_color((float)v / 100.0f); }
    }
    l_text(x + w / 2, y + (dual ? 57 : favorites ? 22 : 19), 1, dual ? 2 : 1, c, bg, b);
    if (dual) {
      bool saved = dt_band_cal_slot(i) >= 0;
      l_text(x + w / 2, y + 102, 1, 1, saved ? C_GOOD : C_WARN, bg, saved ? "CAL SAVED" : "NEEDS CAL");
    }
  }
  l_text(6, 187, 0, 1, C_MUTED, C_BG, favorites ? (hs_fav_error ? "SAVE FAILED" : !hs_favs && !hs_edit_fav ? "No favorites - EDIT" : hs_edit_fav ? "DONE to save" : "Saved favorites") :
         hs_scan.running ? "Minimum SWR / band" : hs_scan.mode == 1 ? "Favorite bands" : hs_scan.mode == 2 ? "2m / 70cm minimum SWR" : "All amateur bands");
  if (favorites)
    l_keys("MENU", hs_edit_fav ? "VIEW" : "EDIT", hs_edit_fav ? "ALL" : NULL, hs_edit_fav ? "DONE" : "OPEN");
  else l_keys("MENU", hs_scan.running ? NULL : "HF", NULL, hs_scan.running ? "STOP" : "SCAN");
}

static void hs_graph(int gx, int gy, int gw, int gh, int marker, bool have) {
  int16_t grid[4];
  pixel_t colors[4];
  for (int i = 0; i < 4; i++) {
    grid[i] = gy + gh - 1 - i * (gh - 1) / 3;
    colors[i] = i == 1 ? C_WARN : C_LINE;
  }
  if (!l_live) {
    char b[2];
    for (int i = 0; i < 4; i++) {
      b[0] = '1' + i; b[1] = 0;
      l_text(gx - 5, grid[i] - 5, 2, 1, C_MUTED, C_BG, b);
    }
  }
  if (have && sweep_points > 1) l_curve(gx, gy, gw, gh, 4.0f, grid, colors, 4, marker);
  else for (int k = 0; k < 4; k++) l_fill(gx, grid[k], gw, 1, colors[k]);
}

static void hs_check(void) {
  char b[40];
  bool cal = l_cal_ok();
  bool ok = L.have && (L.res.flags & 0x80) && !(L.res.flags & 0x40);
  int mode = !L.have ? 0 : !ok ? 1 : 2;
  if (mode != L.mode) l_live = false;
  L.mode = mode;
  freq_t target = dt_target_freq ? dt_target_freq : get_sweep_frequency(ST_CENTER);
  float ts = 99, tr = 0, tx = 0, best = 0;
  freq_t best_f = 0;
  bool have_band = ok && hs_band_min(&best, &best_f);
  if (ok) dt_at_freq(target, &ts, &tr, &tx);
  l_title("SWR", dt_band >= 0 ? dt_bands[dt_band].name : NULL);
  if (!l_live) {
    l_fill(0, L_BAR_H, L_W, L_KEYS_Y - L_BAR_H, C_BG);
    l_text(8, 27, 0, 1, C_MUTED, C_BG, "BAND MIN SWR");
    l_text(8, 106, 0, 1, C_MUTED, C_BG, "TARGET (TAP)");
    l_text(8, 153, 0, 1, C_MUTED, C_BG, "MODE");
    l_fill(129, 26, 1, 166, C_LINE);
  }
  hs_swr_value(64, 41, 124, best, have_band, cal);
  if (have_band) l_fmt_mhz(b, sizeof b, best_f);
  else strcpy(b, ok ? "No band samples" : L.have ? "No load" : "Measuring...");
  l_textf(64, 90, 1, 1, have_band ? C_TEXT : C_MUTED, C_BG, 120, b);
  l_fmt_mhz(b, sizeof b, target);
  l_textf(8, 118, 0, 1, C_ACCENT, C_BG, 116, b);
  if (ok && ts < 10.0f) plot_printf(b, sizeof b, "%.2f", ARG_F(ts));
  else strcpy(b, ok ? "HIGH" : "-");
  l_textf(124, 131, 2, 2, ok && cal ? l_swr_color(ts) : C_MUTED, C_BG, 112, b);
  l_textf(124, 153, 2, 1, C_ACCENT, C_BG, 70, dt_mode_name(dt_mode));
  l_textf(8, 174, 0, 1, cal ? C_GOOD : C_WARN, C_BG, 118, cal ? "CALIBRATED" : "CAL NEEDED");
  l_textf(8, 187, 0, 1, C_ACCENT, C_BG, 118, hs_wide ? (hs_wide == 2 ? "LIMIT - RESET" : hs_wide == 1 ? "SEARCHING..." : "NORMAL (TAP)") :
      ok && cal && !(L.res.flags & 0x60) ? "FIND DIP (TAP)" : "");

  // Left/right band limits, plot, and 2:1 bandwidth. The bandwidth is clipped to
  // this sweep if it reaches an edge, so do not present it as a full out-of-band BW.
  if (!l_live) {
    l_text(312, 27, 2, 1, C_WARN, C_BG, "2:1");
    plot_printf(b, sizeof b, "%.3f", ARG_F((float)frequency0 / 1e6f));
    l_text(HS_GRAPH_X, 166, 0, 1, C_MUTED, C_BG, b);
    plot_printf(b, sizeof b, "%.3f", ARG_F((float)frequency1 / 1e6f));
    l_text(312, 166, 2, 1, C_MUTED, C_BG, b);
    plot_printf(b, sizeof b, "SPAN %s", hs_span_mode ? hs_span_names[hs_span_mode] : "1x");
    l_text(227, 166, 1, 1, C_ACCENT, C_BG, b);
  }
  if (ok && L.res.swr < 10.0f) plot_printf(b, sizeof b, "SWEEP MIN %.2f", ARG_F(L.res.swr));
  else strcpy(b, ok ? "SWEEP MIN HIGH" : "SWEEP MIN -");
  l_textf(HS_GRAPH_X, 26, 0, 1, ok && cal ? l_swr_color(L.res.swr) : C_MUTED, C_BG, 143, b);
  const char *edge = hs_sweep_edge(L.res.flags);
  if (ok) plot_printf(b, sizeof b, "%.3f %s", ARG_F((float)L.res.f_dip / 1e6f), edge);
  else strcpy(b, "");
  l_textf(HS_GRAPH_X, 39, 0, 1, ok && *edge ? C_WARN : C_MUTED, C_BG, HS_GRAPH_W, b);
  int mark = -1;
  if (frequency1 > frequency0 && target >= frequency0 && target <= frequency1)
    mark = HS_GRAPH_X + (int)((uint64_t)(target - frequency0) * (HS_GRAPH_W - 2) / (frequency1 - frequency0));
  hs_graph(HS_GRAPH_X, HS_GRAPH_Y, HS_GRAPH_W, HS_GRAPH_H, mark, L.have);
  if (cal && ok && (L.res.flags & 0x04) && L.res.bw_hi >= L.res.bw_lo)
    plot_printf(b, sizeof b, "SWEEP BW %.0f kHz%s", ARG_F((float)(L.res.bw_hi - L.res.bw_lo) / 1e3f),
        (L.res.flags & 0x18) ? "+" : "");
  else strcpy(b, "SWEEP BW -");
  l_textf(HS_GRAPH_X, 182, 0, 1, C_TEXT, C_BG, HS_GRAPH_W, b);
  l_keys("MENU", "BANDS", "TUNE", cal ? "CHART" : "CAL");
}

static void hs_tune(void) {
  char b[32];
  bool cal = l_cal_ok();
  l_title("TUNE", cal ? "CAL OK" : "NEEDS CAL");
  if (!l_live) {
    l_fill(0, L_BAR_H, L_W, L_KEYS_Y - L_BAR_H, C_BG);
    l_text(8, 27, 0, 1, C_MUTED, C_BG, "LIVE SWR");
    l_text(154, 27, 0, 1, C_MUTED, C_BG, "FREQUENCY (TAP)");
    l_text(154, 76, 0, 1, C_MUTED, C_BG, "STEP");
    l_text(8, 98, 0, 1, C_MUTED, C_BG, "BEST");
    l_text(8, 118, 0, 1, C_MUTED, C_BG, "IMPEDANCE");
  }
  hs_swr_value(72, 40, 128, L.tune_swr, L.tune_swr > 0, cal);
  if (L.tune_best > 0) plot_printf(b, sizeof b, "%.2f", ARG_F(L.tune_best));
  else strcpy(b, "-");
  l_textf(134, 98, 2, 1, cal ? C_GOOD : C_MUTED, C_BG, 62, b);
  l_fmt_mhz(b, sizeof b, L.tune_f);
  l_textf(154, 42, 0, 2, C_ACCENT, C_BG, 158, b);
  plot_printf(b, sizeof b, "%u kHz", (unsigned)(l_tune_steps[L.tune_step] / 1000));
  l_textf(312, 76, 2, 1, C_TEXT, C_BG, 100, b);
  if (L.tune_swr > 0)
    plot_printf(b, sizeof b, "%.1f %c j%.1f", ARG_F(L.tune_r), L.tune_x < 0 ? '-' : '+', ARG_F(L.tune_x < 0 ? -L.tune_x : L.tune_x));
  else strcpy(b, "-");
  l_textf(312, 118, 2, 1, C_TEXT, C_BG, 190, b);
  int mx = 8, mw = 304, my = 150, mh = 20;
  float v = L.tune_swr > 0 && L.tune_swr < 3.0f ? L.tune_swr : 3.0f;
  int w = L.tune_swr > 0 ? (int)((v - 1.0f) * mw / 2.0f) : 0;
  if (w < 0) w = 0;
  if (w > mw) w = mw;
  l_fill(mx, my - 3, mw, 3, C_BG);
  l_fill(mx, my + mh, mw, 3, C_BG);
  if (w) l_fill(mx, my, w, mh, cal ? l_swr_color(v) : C_MUTED);
  if (w < mw) l_fill(mx + w, my, mw - w, mh, C_KEY);
  if (L.tune_best >= 1.0f && L.tune_best < 3.0f)
    l_fill(mx + (int)((L.tune_best - 1.0f) * (mw - 2) / 2.0f), my - 3, 2, mh + 6, C_TEXT);
  l_text(8, 178, 0, 1, C_MUTED, C_BG, "1");
  l_text(84, 178, 1, 1, C_MUTED, C_BG, "1.5");
  l_text(160, 178, 1, 1, C_MUTED, C_BG, "2");
  l_text(312, 178, 2, 1, C_MUTED, C_BG, "3+");
  l_keys_plain("BACK", "STEP", "-", "+");
}

static void hs_chart(void) {
  char b[32];
  bool cal = l_cal_ok();
  l_title("SWR CHART", cal ? "CAL OK" : "NEEDS CAL");
  if (!l_live) l_fill(0, L_BAR_H, L_W, L_KEYS_Y - L_BAR_H, C_BG);
  int n = sweep_points;
  if (L.marker < 0) L.marker = 0;
  if (n > 0 && L.marker >= n) L.marker = n - 1;
  bool have = L.have && n > 1;
  hs_graph(HS_CHART_X, HS_CHART_Y, HS_CHART_W, HS_CHART_H,
      have ? HS_CHART_X + L.marker * (HS_CHART_W - 2) / (n - 1) : -1, have);
  if (have) l_fmt_mhz(b, sizeof b, getFrequency(L.marker)); else strcpy(b, "Measuring...");
  l_textf(8, 27, 0, 1, C_TEXT, C_BG, 130, b);
  float v = have ? dt_swr_point(L.marker) : 99;
  if (have && v < 10) plot_printf(b, sizeof b, "SWR %.2f", ARG_F(v));
  else strcpy(b, have ? "SWR HIGH" : "SWR -");
  l_textf(312, 23, 2, 2, have && cal ? l_swr_color(v) : C_MUTED, C_BG, 142, b);
  if (!l_live) {
    plot_printf(b, sizeof b, "%.3f MHz", ARG_F((float)frequency0 / 1e6f));
    l_text(24, 181, 0, 1, C_MUTED, C_BG, b);
    plot_printf(b, sizeof b, "%.3f MHz", ARG_F((float)frequency1 / 1e6f));
    l_text(312, 181, 2, 1, C_MUTED, C_BG, b);
  }
  l_keys("BACK", "BAND-", "BAND+", "BANDS");
}

// S21: separate persistent profile, never use S11 slots.
#ifndef NANOVNA_F303
extern bool hs_s21_save(void);
extern bool hs_s21_recall(freq_t lo, freq_t hi);
#endif
static struct {
  freq_t lo, hi, oldlo, oldhi;
  uint16_t points;
  int8_t slot;
  uint8_t stage;
  bool error, saved;
  float offset;
} hs_filter;
static void hs_filter_range(freq_t lo, freq_t hi) {
  hs_filter.error = hs_filter.saved = false;
  cal_status = 0; L.have = false;
#ifndef NANOVNA_F303
  hs_filter.saved = hs_s21_recall(lo, hi);
#endif
  if (!lo) {
    lo = hs_filter.saved ? cal_frequency0 : dt_band >= 0 ? dt_band_lo(dt_band) : 1000000;
    hi = hs_filter.saved ? cal_frequency1 : dt_band >= 0 ? dt_band_hi(dt_band) : 30000000;
  }
  hs_filter.lo = lo; hs_filter.hi = hi;
  hs_filter.stage = hs_filter.saved ? 2 : 0;
  set_sweep_points(SWEEP_POINTS_MAX);
  set_sweep_frequency(ST_START, lo); set_sweep_frequency(ST_STOP, hi);
  set_trace_type(0, TRC_LOGMAG, 1);
  plot_set_measure_mode(MEASURE_NONE);
  s21_offset = 0;
  l_go(LV_FILTER, 0);
}
static void hs_filter_open(void) {
  hs_filter.oldlo = frequency0; hs_filter.oldhi = frequency1;
  hs_filter.points = sweep_points; hs_filter.offset = s21_offset;
  hs_filter.slot = l_cal_ok() ? dt_cal_slot_for(frequency0, frequency1) : -1;
  hs_filter_range(0, 0);
}
static void hs_filter_leave(void) {
  cal_status = 0;
  if (hs_filter.slot >= 0) load_properties(hs_filter.slot);
  set_sweep_points(hs_filter.points);
  set_sweep_frequency(ST_START, hs_filter.oldlo); set_sweep_frequency(ST_STOP, hs_filter.oldhi);
  s21_offset = hs_filter.offset;
  dt_enter(); L.have = false;
  l_go(LV_ADVANCED, LM_FILTER);
}
static bool hs_filter_valid(void) {
  return l_cal_ok() && (cal_status & (CALSTAT_ET | CALSTAT_ISOLN)) == (CALSTAT_ET | CALSTAT_ISOLN) &&
    frequency0 == hs_filter.lo && frequency1 == hs_filter.hi && sweep_points == SWEEP_POINTS_MAX;
}
static void hs_filter_action(void) {
  if (hs_filter.stage == 3) { hs_filter.stage = 0; hs_filter.saved = false; cal_status = 0; L.have = false; L.dirty = true; return; }
  l_busy();
  if (hs_filter.stage == 0) {
    cal_status = 0;
    cal_collect(CAL_ISOLN);
    hs_filter.stage = 1; hs_filter.error = false;
  } else if (hs_filter.stage == 1) {
    cal_collect(CAL_THRU);
    for (int i = 0; i < sweep_points; i++) {
      float r = cal_data[CAL_THRU][i][0] - cal_data[CAL_ISOLN][i][0];
      float x = cal_data[CAL_THRU][i][1] - cal_data[CAL_ISOLN][i][1];
      if (!(r*r + x*x > 1e-8f)) { hs_filter.error = true; L.dirty = true; return; }
    }
    cal_done(); hs_filter.stage = 2; hs_filter.error = false;
#ifndef NANOVNA_F303
    hs_filter.saved = hs_s21_save();
#endif
  } else if (hs_filter_valid()) {
    hs_filter.stage = 3; L.marker = sweep_points / 2; L.have = false;
    dt_sweep_now(hs_filter.lo, hs_filter.hi, SWEEP_POINTS_MAX);
    L.have = true;
  } else hs_filter.stage = 0;
  L.dirty = true;
}
static float hs_filter_db(int i) {
  float r = measured[1][i][0], x = measured[1][i][1], p = r*r+x*x;
  return p > 1e-12f ? vna_log10f_x_10(p) : -120.0f;
}
static void hs_filter_screen(void) {
  char b[40];
  l_title("FILTER S21", NULL);
  l_fill(0, L_BAR_H, L_W, L_KEYS_Y - L_BAR_H, C_BG);
  if (hs_filter.stage < 3) {
    plot_printf(b, sizeof b, "%.3f - %.3f MHz", ARG_F((float)hs_filter.lo / 1e6f), ARG_F((float)hs_filter.hi / 1e6f));
    l_text(160, 26, 1, 2, C_ACCENT, C_BG, b);
    l_text(160, 58, 1, 2, hs_filter.stage == 2 ? C_GOOD : C_WARN, C_BG,
      hs_filter.stage == 2 ? (hs_filter.saved ? "CAL SAVED" : "CAL ACTIVE") : "S21 CAL NEEDED");
    l_lines(8, 90, 2, C_TEXT, 25, hs_filter.stage == 0 ? "1. Disconnect ports" :
      hs_filter.stage == 1 ? "2. Connect thru cable" : "3. Connect filter");
    l_text(8, 155, 0, 1, hs_filter.error ? C_BAD : C_MUTED, C_BG,
      hs_filter.error ? "Weak thru; check cable." : hs_filter.stage == 2 && !hs_filter.saved ? "Not saved; RAM only." : "Antenna cal unchanged.");
    l_keys("BACK", "RANGE", NULL, hs_filter.stage == 0 ? "ISOLATE" : hs_filter.stage == 1 ? "THRU" : "MEASURE");
    return;
  }
  int n = sweep_points;
  if (L.marker < 0) L.marker = 0;
  if (L.marker >= n) L.marker = n - 1;
  bool have = L.have && hs_filter_valid();
  l_text(8, 22, 0, 1, C_GOOD, C_BG, hs_filter.saved ? "CAL SAVED" : "CAL ACTIVE");
  if (have) {
    plot_printf(b, sizeof b, "%.2f dB", ARG_F(hs_filter_db(L.marker)));
    l_text(312, 22, 2, 2, C_TEXT, C_BG, b);
    l_fmt_mhz(b, sizeof b, getFrequency(L.marker)); l_text(8, 38, 0, 1, C_TEXT, C_BG, b);
  }
  static const int16_t grid[] = {62, 89, 116, 143, 170};
  static const pixel_t colors[] = {C_LINE, C_LINE, C_LINE, C_LINE, C_LINE};
  for (int k = 0; k < 5; k++) {
    plot_printf(b, sizeof b, "%d", -k * 20);
    l_text(21, grid[k] - 5, 2, 1, C_MUTED, C_BG, b);
  }
  if (have) l_curve(24, 61, 288, 111, 5.0f, grid, colors, 5, 24 + L.marker * 286 / (n - 1));
  plot_printf(b, sizeof b, "%.3f", ARG_F((float)hs_filter.lo / 1e6f)); l_text(24, 181, 0, 1, C_TEXT, C_BG, b);
  plot_printf(b, sizeof b, "%.3f", ARG_F((float)hs_filter.hi / 1e6f)); l_text(312, 181, 2, 1, C_TEXT, C_BG, b);
  l_keys("BACK", "RANGE", NULL, "RECAL");
}

static void hs_cal_step(void) {
  char b[36];
  l_title("CALIBRATE", l_cal_label(L.cal_range));
  l_fill(0, L_BAR_H, L_W, L_KEYS_Y - L_BAR_H, C_BG);
  plot_printf(b, sizeof b, "Step %d of 3", L.cal_step + 1);
  l_text(8, 27, 0, 1, C_MUTED, C_BG, b);
  l_text(8, 47, 0, 1, C_TEXT, C_BG, "Attach to PORT 1 (CH0)");
  l_text(8, 65, 0, 3, C_ACCENT, C_BG, l_cal_part[L.cal_step]);
  l_lines(8, 95, 1, C_MUTED, 13, "Finger-tight, then MEASURE.");
  for (int i = 0; i < 3; i++) {
    int y = 42 + i * 30;
    pixel_t c = i < L.cal_step ? C_GOOD : i == L.cal_step ? C_ACCENT : C_MUTED;
    l_text(188, y, 0, 2, c, C_BG, l_cal_part[i]);
    l_text(312, y + 4, 2, 1, c, C_BG, i < L.cal_step ? "done" : i == L.cal_step ? "now" : "-");
  }
  if (L.cal_warn) {
    static const char *const looks[5] = {"", "an OPEN", "a SHORT", "a LOAD", "a LOAD"};
    const char *msg;
    if (L.cal_warn == 5) msg = "OPEN and SHORT read alike: redo OPEN.";
    else if (L.cal_warn == 4) msg = L.cal_step == 2 ? "OPEN and LOAD read alike: redo OPEN." : "The OPEN step read a LOAD: redo OPEN.";
    else { plot_printf(b, sizeof b, "That reads like %s.", looks[L.cal_warn]); msg = b; }
    l_text(8, 154, 0, 1, C_WARN, C_BG, msg);
    l_text(8, 170, 0, 1, C_MUTED, C_BG, "Check the part.");
    l_keys("BACK", L.cal_warn == 5 ? NULL : "IGNORE", NULL, L.cal_warn >= 4 ? "REDO" : "MEASURE");
  } else l_keys("BACK", NULL, NULL, "MEASURE");
}

static bool hs_render(void) {
  switch (L.view) {
    case LV_MENU: case LV_ADVANCED: hs_launcher(); return true;
    case LV_SETTINGS:
      hs_grid("SETTINGS", LM_SET_N, l_set_label, l_set_value);
      l_keys("MENU", "UP", "DOWN", "OPEN"); return true;
    case LV_BANDS:
      hs_grid("BANDS", DT_BANDS_ALL, l_band_label, l_band_value);
      l_keys("MENU", "UP", L.sel == DT_BAND_CUSTOM && dt_custom_hi ? "CHANGE" : "DOWN", "OPEN"); return true;
    case LV_CAL_SETUP:
      hs_grid("CALIBRATE", L_CAL_ROWS, l_cal_label, l_cal_value);
      l_keys("MENU", "UP", "DOWN", "START"); return true;
    case LV_MULTI: hs_multi_grid(false); return true;
    case LV_FAV: hs_multi_grid(true); return true;
    case LV_CHECK: hs_check(); return true;
    case LV_SPAN: hs_span_screen(); return true;
    case LV_FILTER: hs_filter_screen(); return true;
    case LV_TUNE: hs_tune(); return true;
    case LV_CHART: hs_chart(); return true;
    case LV_CAL_STEP: hs_cal_step(); return true;
    case LV_ABOUT:
      l_title("ABOUT", NULL);
      l_fill(0, L_BAR_H, L_W, L_KEYS_Y - L_BAR_H, C_BG);
      l_text(8, 30, 0, 2, C_ACCENT, C_BG, "HamSpot VNA");
      l_text(8, 57, 0, 1, C_TEXT, C_BG, "0.7 preview / DipStick Lite 0.18");
      l_lines(8, 82, 1, C_MUTED, 14, "Based on DipStick by Dude Tested and Friends.\nNanoVNA-D by DiSlord; original NanoVNA by edy555.\nFree and open source (GPL).\ngithub.com/guns4america/hamspot-vna");
      l_keys("BACK", NULL, NULL, NULL); return true;
    default: return false; // Smith, keypad and calibration done fit with the adjusted dimensions.
  }
}
