# VK_RA6M3 LVGL fonts with Cyrillic

These files replace LVGL's built-in `lib/lv_bindings/lib/lvgl/src/font/lv_font_montserrat_NN.c`
for NN = 8, 10, 12, 14 (the default font), 16, 18, 20, 22, 24, 26 and 28. The port Makefile builds
every `*.c` here and leaves out LVGL's file of the same name, so the symbols (`lv_font_montserrat_NN`,
`lv.font_montserrat_NN` in MicroPython) and `LV_FONT_DEFAULT` stay the same.
Sizes 30 to 38 remain LVGL's Latin-only files because of the flash budget.

Contents: the glyphs of the LVGL files (ASCII 0x20-0x7F, U+00B0, U+2022 and the 61 FontAwesome symbols)
plus Cyrillic U+0400-U+045F, U+2013, U+2014, U+2018, U+2019, U+201C, U+201D, U+201E (quotation marks) and U+2116 (numero sign).
T609 added U+00B1 (plus-minus), U+00B5 (micro) and U+00D7 (multiplication sign) for measured values such as
"22.0 °C ± 0.5 µA × 3"; every glyph, kerning pair, line_height and base_line of the T605 files stayed the same.

How they were made:
- converter: `lv_font_conv` 1.5.2 (npm), with the options LVGL used for its files. The `Opts:` line of each
  file holds the full command. Only the Montserrat range is extended.
- font files: `lib/lv_bindings/lib/lvgl/scripts/built_in_font/Montserrat-Medium.ttf`
  (sha256 421f26b2...cbed53) and `FontAwesome5-Solid+Brands+Regular.woff` (sha256 f4e42f6c...da95f4).
  Licences: SIL Open Font License 1.1, see `lib/lv_bindings/lib/lvgl/scripts/built_in_font/font_license/`
  (Montserrat/OFL.txt and FontAwesome5/LICENSE.txt).
- The converter output was put into LVGL's file template (data arrays replaced, everything else kept).
  Running the same step with LVGL's original options gives LVGL's files back byte for byte, for every size.
- `line_height` and `base_line` keep LVGL's values. Without that, 14 px and 20 px would get a line
  1 px taller because of the capitals with a mark above (Й, Ѝ, Ў, Ѐ, Ѓ, Ќ), and every existing screen
  would move. Those few glyphs reach 1 px above the line box. A label's extra draw area
  (font height / 4, `lv_label.c`) keeps them visible.

Every glyph of the original files has the same metrics and bitmap bytes, and every kerning pair between
them has the same value.
