#include QMK_KEYBOARD_H

enum custom_keycodes { 
ACC_IGN = SAFE_RANGE, 
ACC_FLASH, 
ACC_RADIO,
ACC_TC_UP, 
ACC_TC_DN, 
ACC_ABS_UP, 
ACC_ABS_DN, 
ACC_BB_UP, 
ACC_BB_DN, 
ACC_PIT, 
ACC_DASH,
ACC_MAP 
};

static void tap_with_mod(uint8_t mod, uint16_t key) {
  register_code(mod);
  wait_ms(25); 
  tap_code(key);
  wait_ms(25); 
  unregister_code(mod);
} 

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {
[0] = LAYOUT( 
KC_S, ACC_IGN, ACC_FLASH, ACC_RADIO, 
KC_F1, KC_F3, KC_ESC, KC_TAB,
KC_M, KC_V, KC_INS,
ACC_PIT, ACC_DASH, ACC_MAP
)
}; 

#ifdefined(ENCODER_MAP_ENABLE)
  const uint16_t PROGMEM encoder_map[][NUM_ENCODERS][NUM_DIRECTIONS] = {
[0] = {
ENCODER_CCW_CW(ACC_TC_DN,  ACC_TC_UP),
ENCODER_CCW_CW(ACC_ABS_DN, ACC_ABS_UP),
ENCODER_CCW_CW(ACC_BB_DN, ACC_BB_UP)
} 
}; 
#endif

boolprocess_record_user(uint16_t keycode, keyrecord_t *record) {
  if (!record->event.pressed) {
    return true; 
  }
  
  switch (keycode) { 
    case ACC_IGN: 
      tap_with_mod(KC_LSFT, KC_I);
      return false;
    case ACC_FLASH: 
      tap_with_mod(KC_LSFT, KC_L); 
      return false; 
    case ACC_RADIO: 
      tap_with_mod(KC_LALT, KC_P); 
      return false;
    case ACC_TC_UP: 
      tap_with_mod(KC_LSFT, KC_T);
      return false;
    case ACC_TC_DN:
      tap_with_mod(KC_LCTL, KC_T); 
      return false;
    case ACC_ABS_UP: 
      tap_with_mod(KC_LSFT, KC_A); 
      return false;
    case ACC_ABS_DN:
      tap_with_mod(KC_LCTL, KC_A);
      return false;
    case ACC_BB_UP: 
      tap_with_mod(KC_LSFT, KC_B);
      return false;
    case ACC_BB_DN:
      tap_with_mod(KC_LCTL, KC_B); 
      return false;
    case ACC_PIT:
      tap_with_mod(KC_LALT, KC_L);
      return false; 
    case ACC_DASH:
      tap_with_mod(KC_LSFT, KC_D); 
      return false;
    case ACC_MAP:
      tap_with_mod(KC_LSFT, KC_M); 
      return false; 
  }
  return true; 
}
