#include QMK_KEYBOARD_H
#include "muse.h"
#include "eeprom.h"
#include "keymap_swedish.h"
#include "led_tables.h"
#include "rgb_matrix_types.h"

#define KC_MAC_UNDO LGUI(KC_Z)
#define KC_MAC_CUT LGUI(KC_X)
#define KC_MAC_COPY LGUI(KC_C)
#define KC_MAC_PASTE LGUI(KC_V)
#define KC_PC_UNDO LCTL(KC_Z)
#define KC_PC_CUT LCTL(KC_X)
#define KC_PC_COPY LCTL(KC_C)
#define KC_PC_PASTE LCTL(KC_V)
#define NO_TH ALGR(KC_T)
#define NO_ETH ALGR(KC_D)

enum planck_keycodes {
  RGB_SLD = EZ_SAFE_RANGE,
  GRAVE_NORDIC,
  TILDE_NORDIC,
  CIRC_NORDIC,
  CLEAR_EEPROM,
  MOMENTARY_REMOVE_GAMING,
  TOGGLE_FORCE_OTHER_SHIFT,
  TOGGLE_MAC_MODE,
  GENERIC_CUT,
  GENERIC_COPY,
  GENERIC_PASTE,
  AE_DANISH,
  OE_DANISH,
  U_GERMAN,
  C_CEDILJ,
  SZ_GERMAN,
  N_SPANISH,
  CENT_SIGN,
  MICRO_SIGN,
  DEGREE_SIGN,
  INV_QUESTION,
  INV_EXCLAMATION,
  REGISTERED_SIGN,
  TRADEMARK_SIGN,
  COPYRIGHT_SIGN,
  LONG_DASH,
  SUPERSCRIPT_TWO,
  SUPERSCRIPT_THREE,
  HALF_SIGN,
  QUARTER_SIGN,
  THREE_QUARTERS_SIGN,
  MULTIPLY_SIGN,
  DIVISION_SIGN,
  ELLIPSIS_SIGN,
  PERMILLE_SIGN,
  BULLET_SIGN,
  MIDDLE_DOT,
  PLUSMINUS_SIGN,
  NO_BREAK_SPACE,
  SOFT_HYPHEN,
  ALT_TAB_OPEN,
  CTRL_TAB_OPEN
};

enum planck_layers {
  _BASE,
  _GAMING,
  _LOWER,
  _RAISE,
  _ADJUST,
  _FUNCTION,
  _SPECIALCHARS,
  _MIDIPAD,
  _MIDISCALE2,
  _MIDISCALE,
  _MOUSE
};

#define LOWER MO(_LOWER)
#define RAISE MO(_RAISE)

#ifndef BUILD_PLANCK_EZ
  #define LAYOUT_rev6_grid( \
      k00, k01, k02, k03, k04, k05, k06, k07, k08, k09, k0a, k0b, \
      k10, k11, k12, k13, k14, k15, k16, k17, k18, k19, k1a, k1b, \
      k20, k21, k22, k23, k24, k25, k26, k27, k28, k29, k2a, k2b, \
      k30, k31, k32, k33, k34, k35, k36, k37, k38, k39, k3a, k3b \
  ) \
  { \
      { k00, k01, k02, k03, k04, k05 }, \
      { k10, k11, k12, k13, k14, k15 }, \
      { k20, k21, k22, k23, k24, k25 }, \
      { k30, k31, k32, k39, k3a, k3b }, \
      { k06, k07, k08, k09, k0a, k0b }, \
      { k16, k17, k18, k19, k1a, k1b }, \
      { k26, k27, k28, k29, k2a, k2b }, \
      { k35, k37, k38, k33, k34, k36 } \
  }

  #undef LAYOUT_planck_grid
  #define LAYOUT_planck_grid LAYOUT_rev6_grid
#endif

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
  [_LOWER] = LAYOUT_planck_grid(
            SE_LCBR, SE_RCBR, SE_LBRC, SE_RBRC, SE_DLR, KC_PSCREEN,
            KC_RBRACKET, SE_APOS, SE_QUES, SE_AMPR, SE_LESS, SE_GRTR,
            SE_SCLN, SE_SLSH, SE_LPRN, SE_RPRN, SE_PIPE, ALT_TAB_OPEN,
            KC_DELETE, LSFT(KC_3), SE_MINS, GRAVE_NORDIC, SE_QUO2, TILDE_NORDIC,
            SE_COLN, SE_EQL, SE_AT, LSFT(KC_1), SE_BSLS, SE_UNDS,
            KC_ENTER, LSFT(KC_5), SE_PLUS, LSFT(SE_APOS), CIRC_NORDIC, SE_HALF,
            KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,KC_TRANSPARENT,
            KC_NO, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_APP, SE_UNDS),

  [_BASE] = LAYOUT_planck_grid(
            SE_AM, SE_AE, SE_OSLH, KC_P, KC_Y, KC_ESCAPE,
            SE_ACUT, KC_F, KC_G, KC_C, KC_R, KC_L,
            KC_A, KC_O, KC_E, KC_U, KC_I, KC_TAB,
            KC_BSPACE, KC_D, KC_H, KC_T, KC_N, KC_S,
            KC_DOT, KC_Q, KC_J, KC_K, KC_X, KC_COMMA,
            KC_ENTER, KC_B, KC_M, KC_W, KC_V, KC_Z,
            MO(_FUNCTION), KC_LCTRL, KC_LALT, KC_LSHIFT, LOWER, KC_SPACE,
            KC_NO, RAISE, KC_RSHIFT, KC_RALT, KC_LGUI, LT(_SPECIALCHARS, SE_MINS)),


  [_RAISE] = LAYOUT_planck_grid(
            KC_1, KC_2, KC_3, KC_4, KC_5, KC_BRK,
            KC_INSERT, KC_6, KC_7, KC_8, KC_9, KC_0,
            KC_F1, KC_F2, KC_F3, KC_F4, KC_F5, CTRL_TAB_OPEN,
            KC_TRANSPARENT, KC_PGUP, KC_HOME, KC_UP, KC_END, KC_F11,
            KC_F6, KC_F7, KC_F8, KC_F9, KC_F10, KC_TRANSPARENT,
            KC_TRANSPARENT, KC_PGDOWN, KC_LEFT, KC_DOWN, KC_RIGHT, KC_ENTER,
            LWIN_T(KC_DOT), KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
            KC_NO, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_F12),

  [_ADJUST] = LAYOUT_planck_grid(
    MO(_MOUSE), TO(_MIDIPAD), KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,LGUI(KC_BRK),
    KC_TRANSPARENT,RGB_SAI,RGB_SAD,KC_CALCULATOR,KC_TRANSPARENT,KC_TRANSPARENT,
    TO(_MIDISCALE2),TG(_GAMING),AU_TOG,MU_TOG,MU_MOD,KC_TRANSPARENT,
    KC_TRANSPARENT,RGB_TOG,RGB_VAI,RGB_VAD,KC_TRANSPARENT,RESET,
    TO(_MIDISCALE),TOGGLE_MAC_MODE,TOGGLE_FORCE_OTHER_SHIFT,KC_CAPSLOCK,LED_LEVEL,KC_TRANSPARENT,
    TOGGLE_LAYER_COLOR,RGB_MOD,RGB_HUI,RGB_HUD,KC_TRANSPARENT,CLEAR_EEPROM,
    TG(_FUNCTION),KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,LCA(KC_DELETE),
    KC_NO,KC_TRANSPARENT,KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT),

  [_FUNCTION] = LAYOUT_planck_grid(
    LCTL(KC_Q), LCTL(KC_W), LCTL(KC_E),LCTL(KC_R), KC_AUDIO_VOL_UP, KC_MEDIA_PREV_TRACK,
    KC_TRANSPARENT,KC_NUMLOCK,KC_KP_7,KC_KP_8,KC_KP_9,KC_KP_ASTERISK,
    LCTL(KC_A), LCTL(KC_S), LCTL(KC_D), LCTL(KC_F), KC_AUDIO_VOL_DOWN, KC_MEDIA_NEXT_TRACK,
    KC_TRANSPARENT,KC_KP_SLASH,KC_KP_4,KC_KP_5,KC_KP_6,KC_KP_MINUS,
    LCTL(KC_Z), LCTL(KC_X), LCTL(KC_C), LCTL(KC_V), KC_AUDIO_MUTE, KC_MEDIA_PLAY_PAUSE,
    KC_TRANSPARENT,KC_NO,KC_KP_1,KC_KP_2,KC_KP_3,KC_KP_PLUS,
      TG(_FUNCTION),GENERIC_CUT,GENERIC_COPY,GENERIC_PASTE, LGUI(KC_V), KC_TRANSPARENT,
    KC_NO,KC_COMMA,KC_KP_0,KC_DOT,KC_KP_DOT,KC_KP_ENTER),

  [_SPECIALCHARS] = LAYOUT_planck_grid(
    HALF_SIGN, SUPERSCRIPT_TWO, SUPERSCRIPT_THREE, QUARTER_SIGN, THREE_QUARTERS_SIGN, KC_NO,
    PLUSMINUS_SIGN, KC_NO, INV_QUESTION, C_CEDILJ, REGISTERED_SIGN, KC_NO,
    AE_DANISH, OE_DANISH, SE_EURO, U_GERMAN, KC_NO, SOFT_HYPHEN,
    KC_NO, DEGREE_SIGN, LONG_DASH, TRADEMARK_SIGN, N_SPANISH, SZ_GERMAN,
    ELLIPSIS_SIGN, KC_NO, KC_NO, INV_EXCLAMATION, MULTIPLY_SIGN, DIVISION_SIGN,
    BULLET_SIGN, PERMILLE_SIGN, SE_MU, COPYRIGHT_SIGN, KC_NO, CENT_SIGN,
    KC_NO, KC_RCTRL, KC_RALT, KC_RSHIFT, KC_NO, NO_BREAK_SPACE,
    KC_NO, KC_NO, KC_LSHIFT, KC_NO, KC_NO, KC_NO
  ),


  [_MIDIPAD] = LAYOUT_planck_grid(
    MI_C_3, MI_Cs_3, MI_D_3, MI_Ds_3, MI_E_3, MI_F_3, MI_Fs_3, MI_G_3, MI_Gs_3, MI_A_3, MI_As_3, MI_B_3,
    MI_C_2, MI_Cs_2, MI_D_2, MI_Ds_2, MI_E_2, MI_F_2, MI_Fs_2, MI_G_2, MI_Gs_2, MI_A_2, MI_As_2, MI_B_2,
    MI_C_1, MI_Cs_1, MI_D_1, MI_Ds_1, MI_E_1, MI_F_1, MI_Fs_1, MI_G_1, MI_Gs_1, MI_A_1, MI_As_1, MI_B_1,
    TO(_BASE), KC_NO, KC_NO, KC_NO, MI_OCTD, MI_ALLOFF, KC_NO, MI_OCTU, KC_NO, KC_NO, MI_TRNSD, MI_TRNSU
  ),

  [_MIDISCALE2] = LAYOUT_planck_grid(
    MI_F_3, MI_G_3, MI_A_3, MI_B_3, MI_C_4, MI_D_4, MI_E_4, MI_F_4, MI_G_4, MI_A_4, MI_B_4, MI_C_5,
    MI_A_1, MI_B_1, MI_C_2, MI_D_2, MI_E_2, MI_F_2, MI_G_2, MI_A_2, MI_B_2, MI_C_3, MI_D_3, MI_E_3,
    MI_C, MI_D, MI_E, MI_F, MI_G, MI_A, MI_B, MI_C_1, MI_D_1, MI_E_1, MI_F_1, MI_G_1,
    TO(_BASE), KC_NO, KC_NO, KC_NO, MI_OCTD, MI_ALLOFF, KC_NO, MI_OCTU, KC_NO, KC_NO, MI_TRNSD, MI_TRNSU
  ),

  [_MIDISCALE] = LAYOUT_planck_grid(
    MI_B_1, MI_C_2, MI_D_2, MI_E_2, MI_F_2, MI_G_2, MI_A_2, MI_B_2, MI_C_3, MI_D_3, MI_E_3, MI_F_3,
    MI_F_1, MI_G_1, MI_A_1, MI_B_1, MI_C_2, MI_D_2, MI_E_2, MI_F_2, MI_G_2, MI_A_2, MI_B_2, MI_C_3,
    MI_C_1, MI_D_1, MI_E_1, MI_F_1, MI_G_1, MI_A_1, MI_B_1, MI_C_2, MI_D_2, MI_E_2, MI_F_2, MI_G_2,
    TO(_BASE), KC_NO, KC_NO, KC_NO, MI_OCTD, MI_ALLOFF, KC_NO, MI_OCTU, KC_NO, KC_NO, MI_TRNSD, MI_TRNSU
  ),

  [_MOUSE] = LAYOUT_planck_grid(
    TO(_BASE),KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,TO(_BASE),
    KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_MS_BTN3,KC_MS_ACCEL1,KC_MS_ACCEL2,
    KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,
    KC_TRANSPARENT,KC_MS_WH_UP,KC_NO,KC_MS_UP,KC_NO,KC_MS_ACCEL0,
    KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,
    KC_TRANSPARENT,KC_MS_WH_DOWN,KC_MS_LEFT,KC_MS_DOWN,KC_MS_RIGHT,KC_MS_BTN2,
    TO(_BASE),KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_MS_ACCEL1,KC_MS_ACCEL0,
    KC_NO,KC_MS_BTN1,KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT,KC_TRANSPARENT
  ),

  [_GAMING] = LAYOUT_planck_grid(
    KC_Q, KC_W, KC_E, KC_R, KC_T, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_Y, KC_U, KC_I, KC_O, KC_P,
    KC_A, KC_S, KC_D, KC_F, KC_G, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_H, KC_J, KC_K, KC_L, SE_AE,
    KC_Z, KC_X, KC_C, KC_V, KC_B, KC_N,
    KC_TRANSPARENT, KC_N, KC_M, KC_COMMA, KC_DOT, SE_MINS,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT,
    KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, KC_TRANSPARENT, MOMENTARY_REMOVE_GAMING
  )
};

#ifdef COMBO_ENABLE
    const uint16_t PROGMEM escape_combo[] = {SE_AM, SE_AE, COMBO_END};
    const uint16_t PROGMEM tab_combo[] = {SE_AE, SE_OSLH, COMBO_END};
    const uint16_t PROGMEM comma_combo[] = {KC_R, KC_L, COMBO_END};
    const uint16_t PROGMEM dash_combo[] = {KC_M, KC_W, COMBO_END};
    const uint16_t PROGMEM underscore_combo[] = {KC_D, KC_H, COMBO_END};

    combo_t key_combos[COMBO_COUNT] = {COMBO(escape_combo, KC_ESC),
                                       COMBO(tab_combo, KC_TAB),
                                       COMBO(dash_combo, SE_MINS),
                                       COMBO(underscore_combo, SE_UNDS),
                                       COMBO(comma_combo, KC_COMMA)};
#endif


extern bool g_suspend_state;
extern rgb_config_t rgb_matrix_config;

void keyboard_post_init_user(void) {
  rgb_matrix_enable();
}

const uint8_t PROGMEM ledmap[][DRIVER_LED_TOTAL][3] = {
    [_BASE] = { {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {134,255,213},
            {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255},
            {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {134,255,213},
            {134,255,213}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255},
            {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255},
            {134,255,213}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255},
            {85,203,128}, {32,176,255}, {32,176,255}, {32,176,255}, {243,222,234}, {0,0,0},
            {243,222,234}, {32,176,255}, {32,176,255}, {32,176,255}, {0,0,255} },

    [_LOWER] = { {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {205,200,255},
            {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255},
            {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {134,255,213},
            {249,228,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255},
            {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255},
            {134,255,213}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255},
            {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {243,222,234}, {0,0,0},
            {0,0,0}, {0,0,0}, {0,0,0}, {85,203,158}, {32,176,255} },

    [_RAISE] = { {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {205,200,255},
            {134,255,213}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255}, {0,0,255},
            {85,203,158}, {85,203,158}, {85,203,158}, {85,203,158}, {85,203,158}, {141,255,233},
            {141,255,233}, {0,205,155}, {0,205,155}, {134,255,213}, {0,205,155}, {85,203,158},
            {85,203,158}, {85,203,158}, {85,203,158}, {85,203,158}, {85,203,158}, {0,0,255},
            {0,0,0}, {0,205,155}, {134,255,213}, {134,255,213}, {134,255,213}, {141,255,233},
            {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {243,222,234}, {0,0,0},
            {243,222,234}, {32,176,255}, {32,176,255}, {32,176,255}, {85,203,158} },

    [_ADJUST] = { {31,255,255}, {134,255,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0},
            {0,0,0}, {0,0,0}, {33,255,255}, {33,255,255}, {0,0,0}, {0,0,0},
            {134,255,255}, {0,0,255}, {243,222,234}, {32,176,255}, {134,255,213}, {0,0,0},
            {0,0,0}, {14,255,255}, {33,255,255}, {33,255,255}, {0,0,0}, {243,222,234},
            {134,255,255}, {0,0,0}, {0,0,255}, {243,222,140}, {30,96,255}, {0,0,0},
            {0,0,255}, {30,96,255}, {33,255,255}, {33,255,255}, {0,0,0}, {243,222,234},
            {85,203,158}, {0,0,0}, {0,0,0}, {0,0,0}, {243,222,234}, {0,0,0},
            {243,222,234}, {34,119,255}, {34,119,255}, {34,119,255}, {0,0,0} },

    [_FUNCTION] = { {0,0,128}, {0,0,128}, {0,0,128}, {0,0,128}, {205,200,255}, {0,0,255},
            {0,0,0}, {243,222,140}, {0,0,255}, {0,0,255}, {0,0,255}, {32,176,255},
            {0,0,128}, {0,0,128}, {0,0,128}, {0,0,128}, {205,200,255}, {0,0,255},
            {134,255,213}, {32,176,255}, {0,0,255}, {0,0,255}, {0,0,255}, {32,176,255},
            {0,0,128}, {0,0,128}, {0,0,128}, {0,0,128}, {205,200,255}, {85,203,128},
            {134,255,213}, {0,0,0}, {0,0,255}, {0,0,255}, {0,0,255}, {32,176,255},
            {0,0,0}, {134,255,213}, {134,255,213}, {134,255,213}, {134,255,213}, {0,0,0},
            {0,0,0}, {0,0,255}, {32,176,255}, {32,176,255}, {134,255,213} },

    [_SPECIALCHARS] = { {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {0,0,0},
            {32,176,255}, {0,0,0}, {32,176,255}, {32,176,255}, {32,176,255}, {0,0,0},
            {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {0,0,0}, {32,176,255},
            {0,0,0}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255},
            {32,176,255}, {0,0,0}, {0,0,0}, {32,176,255}, {32,176,255}, {32,176,255},
            {32,176,255}, {32,176,255}, {32,176,255}, {32,176,255}, {0,0,0}, {32,176,255},
            {0,0,0}, {0,0,0}, {0,0,0}, {32,176,255}, {0,0,0}, {0,0,0},
            {0,0,0}, {32,176,255}, {0,0,0}, {0,0,0}, {85,203,128} },

    [_MIDIPAD] = { {134,255,128},{134,255,128},{134,255,128},{134,255,128},{134,255,128},{134,255,128},
                {134,255,128},{134,255,128},{134,255,128},{134,255,128},{134,255,128},{134,255,128},
                {134,255,96},{134,255,96},{134,255,96},{134,255,96},{134,255,96},{134,255,96},
                {134,255,96},{134,255,96},{134,255,96},{134,255,96},{134,255,96},{134,255,96},
                {134,255,64},{134,255,64},{134,255,64},{134,255,64},{134,255,64},{134,255,64},
                {134,255,64},{134,255,64},{134,255,64},{134,255,64},{134,255,64},{134,255,64},
                {85,203,158},{0,0,0},{0,0,0},{0,0,0},{243,222,234},{0,0,0},
                {243,222,234},{0,0,0},{0,0,0},{32,176,255},{32,176,255} },

    [_MIDISCALE2] = { {0,0,255},{30,96,255},{0,0,255},{0,0,255},{134,255,213},{0,0,255},
                {0,0,255},{0,0,255},{30,96,255},{0,0,255},{0,0,255},{134,255,213},
                {0,0,255},{0,0,255},{134,255,213},{0,0,255},{0,0,255},{0,0,255},
                {30,96,255},{0,0,255},{0,0,255},{134,255,213},{0,0,255},{0,0,255},
                {134,255,213},{0,0,255},{0,0,255},{0,0,255},{30,96,255},{0,0,255},
                {0,0,255},{134,255,213},{0,0,255},{0,0,255},{0,0,255},{30,96,255},
                {85,203,158},{0,0,0},{0,0,0},{0,0,0},{243,222,234},{0,0,0},
                {243,222,234},{0,0,0},{0,0,0},{32,176,255},{32,176,255} },

    [_MIDISCALE] = { {0,0,255},{134,255,213},{0,0,255},{0,0,255},{0,0,255},{0,0,255},
                {0,0,255},{0,0,255},{134,255,213},{0,0,255},{0,0,255},{0,0,255},
                {0,0,255},{0,0,255},{0,0,255},{0,0,255},{134,255,213},{0,0,255},
                {0,0,255},{0,0,255},{0,0,255},{0,0,255},{0,0,255},{134,255,213},
                {134,255,213},{0,0,255},{0,0,255},{0,0,255},{0,0,255},{0,0,255},
                {0,0,255},{134,255,213},{0,0,255},{0,0,255},{0,0,255},{0,0,255},
                {85,203,158},{0,0,0},{0,0,0},{0,0,0},{243,222,234},{0,0,0},
                {243,222,234},{0,0,0},{0,0,0},{32,176,255},{32,176,255} },

    [_MOUSE] = { {85,203,158}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {85,203,158},
            {0,0,0}, {0,0,0}, {0,0,0}, {35,255,255}, {243,222,180}, {243,222,235},
            {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0},
            {0,183,238}, {33,255,255}, {0,0,0}, {31,255,255}, {0,0,0}, {243,222,100},
            {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0},
            {141,255,233}, {33,255,255}, {31,255,255}, {31,255,255}, {31,255,255}, {85,203,158},
            {85,203,158}, {32,176,255}, {32,176,255}, {32,176,255}, {243,222,180}, {0,0,0},
            {169,120,255}, {0,0,0}, {0,0,0}, {0,0,0}, {0,0,0} },

    [_GAMING] = {
      {249,228,255},{134,255,213},{32,176,255},{32,176,255},{0,0,10},{134,255,213},
      {0,0,10},{0,0,10},{0,0,10},{0,0,10},{0,0,10},{0,0,10},
      {134,255,213},{134,255,213},{134,255,213},{0,0,10},{0,0,10},{0,0,10},
      {0,0,10},{0,0,10},{0,0,10},{0,0,10},{0,0,10},{0,0,10},
      {0,0,10},{0,0,10},{0,0,10},{0,0,10},{0,0,10},{0,0,10},
      {0,0,10},{0,0,10},{0,0,10},{0,0,10},{0,0,10},{0,0,10},
      {0,0,10},{0,0,10},{0,0,10},{32,176,255},{0,0,10},{0,0,0},
      {0,0,10},{0,0,10},{0,0,10},{0,0,10},{0,0,10},
    },
};

RGB old_hsv_to_rgb(HSV hsv) {
    RGB      rgb;
    uint8_t  region, remainder, p, q, t;
    uint16_t h, s, v;

    if (hsv.s == 0) {
        rgb.r = hsv.v;
        rgb.g = hsv.v;
        rgb.b = hsv.v;
        return rgb;
    }

    h = hsv.h;
    s = hsv.s;
    v = hsv.v;

    region    = h * 6 / 255;
    remainder = (h * 2 - region * 85) * 3;

    p = (v * (255 - s)) >> 8;
    q = (v * (255 - ((s * remainder) >> 8))) >> 8;
    t = (v * (255 - ((s * (255 - remainder)) >> 8))) >> 8;

    switch (region) {
        case 6:
        case 0:
            rgb.r = v;
            rgb.g = t;
            rgb.b = p;
            break;
        case 1:
            rgb.r = q;
            rgb.g = v;
            rgb.b = p;
            break;
        case 2:
            rgb.r = p;
            rgb.g = v;
            rgb.b = t;
            break;
        case 3:
            rgb.r = p;
            rgb.g = q;
            rgb.b = v;
            break;
        case 4:
            rgb.r = t;
            rgb.g = p;
            rgb.b = v;
            break;
        default:
            rgb.r = v;
            rgb.g = p;
            rgb.b = q;
            break;
    }

#ifdef USE_CIE1931_CURVE
    rgb.r = pgm_read_byte(&CIE1931_CURVE[rgb.r]);
    rgb.g = pgm_read_byte(&CIE1931_CURVE[rgb.g]);
    rgb.b = pgm_read_byte(&CIE1931_CURVE[rgb.b]);
#endif

    return rgb;
}

void set_layer_color(int layer) {
  for (int i = 0; i < DRIVER_LED_TOTAL; i++) {
    HSV hsv = {
      .h = pgm_read_byte(&ledmap[layer][i][0]),
      .s = pgm_read_byte(&ledmap[layer][i][1]),
      .v = pgm_read_byte(&ledmap[layer][i][2]),
    };
    if (!hsv.h && !hsv.s && !hsv.v) {
        rgb_matrix_set_color(i, 0, 0, 0);
    } else {
        RGB rgb = old_hsv_to_rgb(hsv);
        float f = (float)rgb_matrix_config.hsv.v / UINT8_MAX;
        rgb_matrix_set_color( i, f * rgb.r, f * rgb.g, f * rgb.b );
    }
  }
}

void rgb_matrix_indicators_user(void) {
  if (g_suspend_state || keyboard_config.disable_layer_led) { return; }

  set_layer_color(biton32(layer_state));
}

static bool isForceAltShift = false;
static bool isFirstShiftedCharacter = false;
static bool isAltTabActive = false;
static bool isCtrlTabActive = false;
static bool isMacMode = false;
static bool isMacModeCmdEmulateActive = false;

static bool register_translated_keyrecord(const keyrecord_t *original_record, uint16_t modifiers, uint16_t keycode) {
  if (original_record->event.pressed) {
    if (modifiers != 0) {
      register_mods(modifiers);
    }
    register_code(keycode);
  } else {
    if (modifiers != 0) {
      unregister_mods(modifiers);
    }
    unregister_code(keycode);
  }
  return false;
}

static bool process_record_user_mac(uint16_t keycode, const keyrecord_t *record) {
  switch (keycode) {
    case GENERIC_CUT:
      return register_translated_keyrecord(record, MOD_MASK_GUI, KC_X);
    case GENERIC_COPY:
      return register_translated_keyrecord(record, MOD_MASK_GUI, KC_C);
    case GENERIC_PASTE:
      return register_translated_keyrecord(record, MOD_MASK_GUI, KC_V);
    case SE_LCBR:
      return register_translated_keyrecord(record, MOD_MASK_SA, KC_8);
    case SE_RCBR:
      return register_translated_keyrecord(record, MOD_MASK_SA, KC_9);
    case SE_PIPE:
      return register_translated_keyrecord(record, MOD_MASK_ALT, KC_7);
    case SE_BSLS:
      return register_translated_keyrecord(record, MOD_MASK_SA, KC_7);
    case GRAVE_NORDIC:
      return register_translated_keyrecord(record, MOD_MASK_SA, SE_ACUT);
    case CIRC_NORDIC:
      return register_translated_keyrecord(record, MOD_MASK_SA, SE_QUOT);
    case TILDE_NORDIC:
      if (record->event.pressed) {
        SEND_STRING(SS_DOWN(X_LALT)SS_TAP(X_RBRACKET)SS_UP(X_LALT)SS_TAP(X_SPACE));
      }
      return false;
    case KC_HOME:
      return register_translated_keyrecord(record, MOD_MASK_GUI, KC_LEFT);
    case KC_END:
      return register_translated_keyrecord(record, MOD_MASK_GUI, KC_RIGHT);
    case SE_HALF:
      return register_translated_keyrecord(record, 0, KC_NUBS);
    case SE_LESS:
      return register_translated_keyrecord(record, 0, SE_LESS_MAC);
    case SE_GRTR:
      return register_translated_keyrecord(record, MOD_MASK_SHIFT, SE_LESS_MAC);
  }

  return true;
}

static bool process_record_user_normal(uint16_t keycode, const keyrecord_t* record) {
  switch (keycode) {
    case GENERIC_CUT:
      return register_translated_keyrecord(record, MOD_MASK_SHIFT, KC_DELETE);
    case GENERIC_COPY:
      return register_translated_keyrecord(record, MOD_MASK_CTRL, KC_INSERT);
    case GENERIC_PASTE:
      return register_translated_keyrecord(record, MOD_MASK_SHIFT, KC_INSERT);
    case GRAVE_NORDIC:
      if (record->event.pressed) {
        SEND_STRING(SS_DOWN(X_LSHIFT)SS_TAP(X_EQUAL)SS_UP(X_LSHIFT)SS_TAP(X_SPACE));
      }
      return false;
    case TILDE_NORDIC:
      if (record->event.pressed) {
        SEND_STRING(SS_DOWN(X_RALT)SS_TAP(X_RBRACKET)SS_UP(X_RALT)SS_TAP(X_SPACE));
      }
      return false;
    case CIRC_NORDIC:
      if (record->event.pressed) {
        SEND_STRING(SS_DOWN(X_LSHIFT)SS_TAP(X_RBRACKET)SS_UP(X_LSHIFT)SS_TAP(X_SPACE));
      }
      return false;
    case AE_DANISH:
      if (record->event.pressed) {
        if (get_mods() & MOD_BIT(KC_LSHIFT))
          SEND_STRING(SS_UP(X_LSHIFT)SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_9)SS_TAP(X_KP_8))SS_DOWN(X_LSHIFT));
        else
          SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_2)SS_TAP(X_KP_3)SS_TAP(X_KP_0)));
      }
      return false;
    case OE_DANISH:
       if (record->event.pressed) {
        if (get_mods() & MOD_BIT(KC_LSHIFT))
          SEND_STRING(SS_UP(X_LSHIFT)SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_2)SS_TAP(X_KP_1)SS_TAP(X_KP_6))SS_DOWN(X_LSHIFT));
        else
          SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_2)SS_TAP(X_KP_4)SS_TAP(X_KP_8)));
      }
      return false;
    case U_GERMAN:
      if (record->event.pressed) {
        if (get_mods() & MOD_BIT(KC_LSHIFT))
          SEND_STRING(SS_UP(X_LSHIFT)SS_TAP(X_RBRACKET)SS_DOWN(X_LSHIFT)SS_TAP(X_U));
        else
          SEND_STRING(SS_TAP(X_RBRACKET)SS_TAP(X_U));
      }
      return false;
    case C_CEDILJ:
      if (record->event.pressed) {
        if (get_mods() & MOD_BIT(KC_LSHIFT))
          SEND_STRING(SS_UP(X_LSHIFT)SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_9)SS_TAP(X_KP_9))SS_DOWN(X_LSHIFT));
        else
          SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_2)SS_TAP(X_KP_3)SS_TAP(X_KP_1)));
      }
      return false;
    case SZ_GERMAN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_2)SS_TAP(X_KP_2)SS_TAP(X_KP_3)));
      }
      return false;
    case N_SPANISH:
      if (record->event.pressed) {
        if (get_mods() & MOD_BIT(KC_LSHIFT))
          SEND_STRING(SS_UP(X_LSHIFT)SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_2)SS_TAP(X_KP_0)SS_TAP(X_KP_9))SS_DOWN(X_LSHIFT));
        else
          SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_2)SS_TAP(X_KP_4)SS_TAP(X_KP_1)));
      }
      return false;
    case CENT_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_6)SS_TAP(X_KP_2)));
      }
      return false;
    case DEGREE_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_7)SS_TAP(X_KP_6)));
      }
      return false;
    case INV_QUESTION:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_9)SS_TAP(X_KP_1)));
      }
      return false;
    case INV_EXCLAMATION:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_6)SS_TAP(X_KP_1)));
      }
      return false;
    case REGISTERED_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_7)SS_TAP(X_KP_4)));
      }
      return false;
    case TRADEMARK_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_5)SS_TAP(X_KP_3)));
      }
      return false;
    case COPYRIGHT_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_6)SS_TAP(X_KP_9)));
      }
      return false;
    case LONG_DASH:
      if (record->event.pressed) {
        if (get_mods() & MOD_BIT(KC_LSHIFT))
          SEND_STRING(SS_UP(X_LSHIFT)SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_5)SS_TAP(X_KP_0))SS_DOWN(X_LSHIFT));
        else
          SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_5)SS_TAP(X_KP_1)));
      }
      return false;
    case SUPERSCRIPT_TWO:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_7)SS_TAP(X_KP_8)));
      }
      return false;
    case SUPERSCRIPT_THREE:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_7)SS_TAP(X_KP_9)));
      }
      return false;
    case HALF_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_8)SS_TAP(X_KP_9)));
      }
      return false;
    case QUARTER_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_8)SS_TAP(X_KP_8)));
      }
      return false;
    case THREE_QUARTERS_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_9)SS_TAP(X_KP_0)));
      }
      return false;
    case MULTIPLY_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_2)SS_TAP(X_KP_1)SS_TAP(X_KP_5)));
      }
      return false;
    case DIVISION_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_2)SS_TAP(X_KP_4)SS_TAP(X_KP_7)));
      }
      return false;
    case ELLIPSIS_SIGN:
      if (record->event.pressed) {
        if (get_mods() & MOD_BIT(KC_LSHIFT))
          SEND_STRING(SS_UP(X_LSHIFT)SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_8)SS_TAP(X_KP_3))SS_DOWN(X_LSHIFT));
        else
          SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_3)SS_TAP(X_KP_3)));
      }
      return false;
    case PERMILLE_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_3)SS_TAP(X_KP_7)));
      }
      return false;
    case BULLET_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_4)SS_TAP(X_KP_9)));
      }
      return false;
    case PLUSMINUS_SIGN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_7)SS_TAP(X_KP_7)));
      }
      return false;
    case NO_BREAK_SPACE:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_6)SS_TAP(X_KP_0)));
      }
      return false;
    case SOFT_HYPHEN:
      if (record->event.pressed) {
        SEND_STRING(SS_LALT(SS_TAP(X_KP_0)SS_TAP(X_KP_1)SS_TAP(X_KP_7)SS_TAP(X_KP_3)));
      }
      return false;
  }

  return true;
}

bool process_record_user(uint16_t keycode, keyrecord_t *record) {

  if (isMacMode) {
    if (!process_record_user_mac(keycode, record)) {
      return false;
    }
  } else {
    if (!process_record_user_normal(keycode, record)) {
      return false;
    }
  }

  switch (keycode) {
    case RGB_SLD:
      if (record->event.pressed) {
        rgblight_mode(1);
      }
      return false;
    case CLEAR_EEPROM:
      if (record->event.pressed) {
        eeconfig_init();
      }
      return false;
    case MOMENTARY_REMOVE_GAMING:
      if (record->event.pressed) {
        layer_off(_GAMING);
      } else {
        layer_on(_GAMING);
      }
      return false;
    case TOGGLE_FORCE_OTHER_SHIFT:
      if (record->event.pressed) {
        isForceAltShift = !isForceAltShift;
      }
      break;
    case TOGGLE_MAC_MODE:
      if (record->event.pressed) {
        isMacMode = !isMacMode;
      }
      break;
    case KC_LSFT:
    case KC_RSFT:
      isFirstShiftedCharacter = (record->event.pressed);
      break;
    case ALT_TAB_OPEN:
      if (record->event.pressed) {
        if (!isAltTabActive) {
          isAltTabActive = true;
          register_code(isMacMode ? KC_LCMD : KC_LALT);
        }
        register_code(KC_TAB);
      } else {
        unregister_code(KC_TAB);
      }
      break;
    case CTRL_TAB_OPEN:
      if (record->event.pressed) {
        if (!isCtrlTabActive) {
          isCtrlTabActive = true;
          register_code(KC_LCTRL);
        }
        register_code(KC_TAB);
      } else {
        unregister_code(KC_TAB);
      }
      break;
  }

  if (isMacMode) {
    /*
     * This thing makes Ctrl+Alt pressed act as Cmd in Mac mode
     */
    if ((keycode == KC_LCTRL && (isMacModeCmdEmulateActive || (get_mods() & MOD_MASK_ALT))) ||
        (keycode == KC_LALT && (isMacModeCmdEmulateActive || (get_mods() & MOD_MASK_CTRL)))) {
      if (record->event.pressed) {
        del_mods(MOD_MASK_CA);
        isMacModeCmdEmulateActive = true;
        register_code(KC_LCMD);
      } else {
        unregister_code(KC_LCMD);
        isMacModeCmdEmulateActive = false;
        set_mods(keycode == KC_LCTRL ? MOD_BIT(KC_LALT) : MOD_BIT(KC_LCTRL));
      }
      return false;
    }
  }

  if (!IS_LAYER_ON(_GAMING) && isForceAltShift && isFirstShiftedCharacter)
  {
    const bool anyOtherModifierPressed = (get_mods() & MOD_MASK_CAG);
    switch (keycode) {
      case KC_A:
      case KC_O:
      case KC_E:
      case KC_U:
      case KC_I:
      case SE_AM:
      case SE_AE:
      case SE_OSLH:
      case KC_P:
      case KC_Y:
      case KC_Q:
      case KC_J:
      case KC_K:
      case KC_X:
        isFirstShiftedCharacter = false;
        if ((get_mods() & MOD_BIT(KC_LSHIFT)) && !anyOtherModifierPressed)
        {
          return false;
        }
        break;
      case KC_F:
      case KC_G:
      case KC_C:
      case KC_R:
      case KC_L:
      case KC_D:
      case KC_H:
      case KC_T:
      case KC_N:
      case KC_S:
      case KC_B:
      case KC_M:
      case KC_W:
      case KC_V:
      case KC_Z:
        isFirstShiftedCharacter = false;
        if ((get_mods() & MOD_BIT(KC_RSHIFT)) && !anyOtherModifierPressed)
        {
          return false;
        }
        break;
    }
  }

  return true;
}

bool muse_mode = false;
uint8_t last_muse_note = 0;
uint16_t muse_counter = 0;
uint8_t muse_offset = 70;
uint16_t muse_tempo = 50;

void encoder_update(bool clockwise) {
    if (muse_mode) {
        if (IS_LAYER_ON(_RAISE)) {
            if (clockwise) {
                muse_offset++;
            } else {
                muse_offset--;
            }
        } else {
            if (clockwise) {
                muse_tempo+=1;
            } else {
                muse_tempo-=1;
            }
        }
    } else {
        if (clockwise) {
        #ifdef MOUSEKEY_ENABLE
            register_code(KC_MS_WH_DOWN);
            unregister_code(KC_MS_WH_DOWN);
        #else
            register_code(KC_PGDN);
            unregister_code(KC_PGDN);
        #endif
        } else {
        #ifdef MOUSEKEY_ENABLE
            register_code(KC_MS_WH_UP);
            unregister_code(KC_MS_WH_UP);
        #else
            register_code(KC_PGUP);
            unregister_code(KC_PGUP);
        #endif
        }
    }
}

void matrix_scan_user(void) {
#ifdef AUDIO_ENABLE
    if (muse_mode) {
        if (muse_counter == 0) {
            uint8_t muse_note = muse_offset + SCALE[muse_clock_pulse()];
            if (muse_note != last_muse_note) {
                stop_note(compute_freq_for_midi_note(last_muse_note));
                play_note(compute_freq_for_midi_note(muse_note), 0xF);
                last_muse_note = muse_note;
            }
        }
        muse_counter = (muse_counter + 1) % muse_tempo;
    }
#endif
}

bool music_mask_user(uint16_t keycode) {
    switch (keycode) {
    case RAISE:
    case LOWER:
        return false;
    default:
        return true;
    }
}

uint32_t layer_state_set_user(uint32_t state) {
    if (isAltTabActive)
    {
      unregister_code(isMacMode ? KC_LCMD : KC_LALT);
      isAltTabActive = false;
    }
    if (isCtrlTabActive)
    {
      unregister_code(KC_LCTRL);
      isCtrlTabActive = false;
    }
    return update_tri_layer_state(state, _LOWER, _RAISE, _ADJUST);
}

void led_set_user(uint8_t usb_led)
{
  if (usb_led & (1 << USB_LED_CAPS_LOCK)) {
    planck_ez_left_led_on();
  } else {
    planck_ez_left_led_off();
  }
  if (usb_led & (1 << USB_LED_NUM_LOCK)) {
    planck_ez_right_led_off();
  } else {
    planck_ez_right_led_on();
  }
}
