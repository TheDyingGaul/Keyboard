/* Copyright 2021 Danny Nguyen <danny@keeb.io>

This program is free software: you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation, either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program.  If not, see <http://www.gnu.org/licenses/>.
*/

#include QMK_KEYBOARD_H

int WrpDenom = 2;
bool BenWarpin = false;

enum layer_names {
    _MAC,
    _WINDOWS,
    _TESTMODE,
    _LOWER,
    _RAISE,
    _FKEYS,
    _MOUSE,
    _ADJUST,
};

enum custom_keycodes {
  MAC = SAFE_RANGE,
  WINDOWS,
  TESTMODE,
  LOWER,
  RAISE,
  ADJUST,
  WRPNW,
  WRPNE,
  WRPSW,
  WRPSE,
  WRPLCLK,
  WRPRCLK

};

#define KC_ KC_TRNS

#define KC_CAPW LGUI(LSFT(KC_3))        // Capture whole screen
#define KC_CPYW LGUI(LSFT(LCTL(KC_3)))  // Copy whole screen
#define KC_CAPP LGUI(LSFT(KC_4))        // Capture portion of screen
#define KC_CPYP LGUI(LSFT(LCTL(KC_4)))  // Copy portion of screen
#define KC_ESCC MT(MOD_LCTL, KC_ESC)
#define KC_LOWR LOWER
#define KC_RASE RAISE
#define KC_GRVF LT(_FKEYS, KC_GRV)
#define KC_ENTS MT(MOD_LSFT, KC_ENT)
#define KC_BL_S BL_STEP
#define KC_BL_T BL_TOGG
#define KC_RMOD RGB_MOD
#define KC_L_ LT(_FKEYS,KC_L)
#define KC_SCL_ LT(_FKEYS,KC_SCLN)

#define KC_A_ LT(_MOUSE,KC_A)
#define KC_S_ LT(_MOUSE,KC_S)
#define KC_QUO_ LT(_MOUSE,KC_QUOT)
#define KC_Z_ LT(_MOUSE,KC_Z)
#define KC_Q_ WIN_T(KC_Q)

#ifndef LAYOUT_kc_ortho_4x12
#define LAYOUT_kc_ortho_4x12( \
    L00, L01, L02, L03, L04, L05, R00, R01, R02, R03, R04, R05, \
    L10, L11, L12, L13, L14, L15, R10, R11, R12, R13, R14, R15, \
    L20, L21, L22, L23, L24, L25, R20, R21, R22, R23, R24, R25, \
    L30, L31, L32, L33, L34, L35, R30, R31, R32, R33, R34, R35 \
    ) \
    LAYOUT_ortho_4x12( \
        KC_##L00, KC_##L01, KC_##L02, KC_##L03, KC_##L04, KC_##L05, KC_##R00, KC_##R01, KC_##R02, KC_##R03, KC_##R04, KC_##R05, \
        KC_##L10, KC_##L11, KC_##L12, KC_##L13, KC_##L14, KC_##L15, KC_##R10, KC_##R11, KC_##R12, KC_##R13, KC_##R14, KC_##R15, \
        KC_##L20, KC_##L21, KC_##L22, KC_##L23, KC_##L24, KC_##L25, KC_##R20, KC_##R21, KC_##R22, KC_##R23, KC_##R24, KC_##R25, \
        KC_##L30, KC_##L31, KC_##L32, KC_##L33, KC_##L34, KC_##L35, KC_##R30, KC_##R31, KC_##R32, KC_##R33, KC_##R34, KC_##R35 \
    )

#endif

const uint16_t PROGMEM keymaps[][MATRIX_ROWS][MATRIX_COLS] = {

  [_MAC] = LAYOUT_kc_ortho_4x12(
  //┌────┬────┬────┬────┬────┬────┐    ┌────┬────┬────┬────┬────┬────┐
     GRVF,SCL_,COMM, DOT, P  , Y  ,      F  , G  , C  , R  , L_ ,SLSH,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     TAB,  A_ , O  , E  , U  , I  ,      D  , H  , T  , N  , S_  ,MINS,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     ESCC,QUO_, Q_  , J  , K  , X  ,      B  , M  , W  , V  , Z_  ,ENTS,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     ESCC,   ,LGUI    ,LSFT,BSPC,LCTL,     LALT,SPC,RASE,    ,  ,  ENTS
  //└────┴────┴────┴────┴────┴────┘    └────┴────┴────┴────┴────┴────┘
  ),

  [_WINDOWS] = LAYOUT_kc_ortho_4x12(
  //┌────┬────┬────┬────┬────┬────┐    ┌────┬────┬────┬────┬────┬────┐
     TAB , Q  , W  , E  , R  , T  ,      Y  , U  , I  , O  , P  ,MINS,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     ESCC, A  , S  , D  , F  , G  ,      H  , J  , K  , L  ,SCLN,QUOT,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     LSFT, Z  , X  , C  , V  , B  ,      N  , M  ,COMM,DOT ,SLSH,ENTS,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     GRVF,LALT,LGUI,LCTL,LOWR,SPC ,     BSPC,RASE,LEFT,DOWN, UP ,RGHT
  //└────┴────┴────┴────┴────┴────┘    └────┴────┴────┴────┴────┴────┘
  ),

  [_TESTMODE] = LAYOUT_kc_ortho_4x12(
  //┌────┬────┬────┬────┬────┬────┐    ┌────┬────┬────┬────┬────┬────┐
     TAB , Q  , W  , E  , R  , T  ,      Y  , U  , I  , O  , P  ,MINS,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     RMOD,BL_S, S  , D  , F  , G  ,     RMOD,BL_S, K  , L  ,SCLN,QUOT,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     LSFT, Z  , X  , C  , V  , B  ,      N  , M  ,COMM,DOT ,SLSH,ENTS,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     GRVF,LALT,LGUI,LCTL,LOWR,SPC ,     BSPC,RASE,LEFT,DOWN, UP ,RGHT
  //└────┴────┴────┴────┴────┴────┘    └────┴────┴────┴────┴────┴────┘
  ),

  [_LOWER] = LAYOUT_kc_ortho_4x12(
  //┌────┬────┬────┬────┬────┬────┐    ┌────┬────┬────┬────┬────┬────┐
         , 1  , 2  , 3  , 4  , 5  ,      6  , 7  , 8  , 9  , 0  ,    ,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     DEL ,CAPP,LEFT,RGHT, UP ,LBRC,     RBRC, P4 , P5 , P6 ,PLUS,PIPE,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
         ,CPYP,    ,    ,DOWN,LCBR,     RCBR, P1 , P2 , P3 ,MINS,    ,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     BL_S,BL_T,    ,    ,    ,DEL ,     DEL ,    , P0 ,PDOT,    ,
  //└────┴────┴────┴────┴────┴────┘    └────┴────┴────┴────┴────┴────┘
  ),

  [_RAISE] = LAYOUT_kc_ortho_4x12(
  //┌────┬────┬────┬────┬────┬────┐    ┌────┬────┬────┬────┬────┬────┐
     ,EXLM, AT ,UP  ,DLR ,PERC,         PGUP, 1  , 2  , 3  ,BSLS,BSLS,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     ,LPRN,LEFT,DOWN,RGHT,RPRN,         PGDN, 4  , 5  , 6  ,PLUS,    ,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
     ,LBRC,RBRC,HASH,LCBR,RCBR,         ASTR, 7  , 8  , 9  ,    , EQL,
  //├────┼────┼────┼────┼────┼────┤    ├────┼────┼────┼────┼────┼────┤
         ,    ,    ,    ,    ,    ,         ,  0  ,    , DOT,EQL, 
  //└────┴────┴────┴────┴────┴────┘    └────┴────┴────┴────┴────┴────┘
  ),


    [_FKEYS] = LAYOUT_ortho_4x12(
  //,-----------------------------------------------------.                    ,-----------------------------------------------------.
      KC_VOLU,  KC_INS, KC_HOME,   KC_UP,  KC_END, KC_PGUP,                        KC_UP,   KC_F1,   KC_F2,   KC_F3,  KC_F10, KC_PSCR,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      KC_VOLD,  KC_DEL, KC_LEFT, KC_DOWN, KC_RGHT, KC_PGDN,                      KC_DOWN,   KC_F4,   KC_F5,   KC_F6,  KC_F11, KC_SCRL,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      XXXXXXX, KC_MUTE, KC_NO ,   KC_NO, KC_BRID, KC_BRIU,                        KC_NO,   KC_F7,   KC_F8,   KC_F9,  KC_F12,  KC_ENT,
  //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
       QK_BOOT,XXXXXXX,XXXXXXX,    SC_LSPO, KC_BSPC,KC_LCTL,    KC_RALT, KC_SPC, SC_RSPC, XXXXXXX,XXXXXXX,QK_BOOT
                                      //`--------------------------'  `--------------------------'

  ),

  [_MOUSE] = LAYOUT_ortho_4x12(
      KC_NO  ,  KC_INS, KC_MPRV, KC_WH_U,KC_MNXT, KC_PERC,                  G(KC_PGUP),XXXXXXX,WRPNW ,WRPNE   , KC_MS_R,   KC_NO,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
      KC_NO  ,  KC_DEL,XXXXXXX , KC_WH_D,  KC_WH_U,A(KC_TAB),                  G(KC_PGDN), KC_MS_L,WRPSW   ,WRPSE   ,   KC_NO,   KC_NO,
  //|--------+--------+--------+--------+--------+--------|                    |--------+--------+--------+--------+--------+--------|
     KC_NO   , KC_HOME,  KC_END, KC_MS_D, KC_MS_U,A(KC_F4),                        KC_NO, KC_MSTP, KC_MPLY,    KC_NO,XXXXXXX ,   KC_NO,
  //|--------+--------+--------+--------+--------+--------+--------|  |--------+--------+--------+--------+--------+--------+--------|
      XXXXXXX,XXXXXXX,XXXXXXX,                                      SC_LSPO,WRPRCLK,KC_NO,      SC_RSPC,WRPLCLK,   KC_NO,XXXXXXX,XXXXXXX,XXXXXXX
  ),

/* Adjust (Lower + Raise)
 * ,-----------------------------------------------------------------------------------.
 * |      | Reset|RGB Tg|RGB Md|Hue Up|Hue Dn|Sat Up|Sat Dn|Val Up|Val Dn|      |      |
 * |------+------+------+------+------+-------------+------+------+------+------+------|
 * |      |      |      |Aud on|Audoff|AGnorm|AGswap|Qwerty|Colemk|Dvorak|      |      |
 * |------+------+------+------+------+------|------+------+------+------+------+------|
 * |      |      |      |      |      |      |      |      |      |      |      |      |
 * |------+------+------+------+------+------+------+------+------+------+------+------|
 * |      |      |      |      |      |             |      |      |      |      |      |
 * `-----------------------------------------------------------------------------------'
 */
  [_ADJUST] = LAYOUT_ortho_4x12(
    _______, QK_BOOT, RGB_TOG, RGB_MOD, RGB_HUD, RGB_HUI,          RGB_SAD, RGB_SAI, RGB_VAD, RGB_VAI, _______, _______,
    _______, _______, _______, AU_ON,   AU_OFF,  AG_NORM,          AG_SWAP, MAC,     WINDOWS, TESTMODE,_______, _______,
    _______, _______, _______, _______, _______, _______,          _______, _______, _______, _______, _______, _______,
    _______, _______, _______, _______, _______, _______,          _______, _______, _______, _______, _______, _______
  )


};

bool process_record_user(uint16_t keycode, keyrecord_t *record) {
  switch (keycode) {
    case MAC:
      if (record->event.pressed) {
        set_single_persistent_default_layer(_MAC);
      }
      return false;
      break;
    case WINDOWS:
      if (record->event.pressed) {
        set_single_persistent_default_layer(_WINDOWS);
      }
      return false;
      break;
    case TESTMODE:
      if (record->event.pressed) {
        set_single_persistent_default_layer(_TESTMODE);
      }
      return false;
      break;
    case LOWER:
      if (record->event.pressed) {
        layer_on(_LOWER);
        update_tri_layer(_LOWER, _RAISE, _ADJUST);
      } else {
        layer_off(_LOWER);
        update_tri_layer(_LOWER, _RAISE, _ADJUST);
      }
      return false;
      break;
    case RAISE:
      if (record->event.pressed) {
        layer_on(_RAISE);
        update_tri_layer(_LOWER, _RAISE, _ADJUST);
      } else {
        layer_off(_RAISE);
        update_tri_layer(_LOWER, _RAISE, _ADJUST);
      }
      return false;
      break;
    case ADJUST:
      if (record->event.pressed) {
        layer_on(_ADJUST);
      } else {
        layer_off(_ADJUST);
      }
      return false;
      break;
    case KC_MS_R:
      if (record->event.pressed) {
	      BenWarpin = false;
	      register_code(KC_MS_R);
	      if(digitizer_state.in_range) {
	      	digitizer_in_range_off();
	      }
      } else {
	      unregister_code(KC_MS_R);
      }
      return false;
    case KC_MS_U:
      if (record->event.pressed) {
	      BenWarpin = false;
	      register_code(KC_MS_U);
	      if(digitizer_state.in_range) {
	      	digitizer_in_range_off();
	      }
      } else {
	      unregister_code(KC_MS_U);
      }
      return false;
    case KC_MS_D:
      if (record->event.pressed) {
	      BenWarpin = false;
	      register_code(KC_MS_D);
	      if(digitizer_state.in_range) {
	      	digitizer_in_range_off();
	      }
      } else {
	      unregister_code(KC_MS_D);
      }
      return false;
    case KC_MS_L:
      if (record->event.pressed) {
	      BenWarpin = false;
	      register_code(KC_MS_L);
	      if(digitizer_state.in_range) {
	      	digitizer_in_range_off();
	      }
      } else {
	      unregister_code(KC_MS_L);
      }
      return false;
    case WRPNW:
      if (record->event.pressed) {
        if(!digitizer_state.in_range) {
	  digitizer_in_range_on();
	  digitizer_set_position(0.5,0.5);
	  WrpDenom = 4;
       	}
	  digitizer_set_position(digitizer_state.x - (float)1/WrpDenom, digitizer_state.y - (float)1/WrpDenom);
	  WrpDenom *= 2;
	  BenWarpin = true;
      }
      return false;
    case WRPNE:
      if (record->event.pressed) {
        if(!digitizer_state.in_range) {
	  digitizer_in_range_on();
	  digitizer_set_position(0.5,0.5);
	  WrpDenom = 4;
       	}
	  digitizer_set_position(digitizer_state.x + (float)1/WrpDenom, digitizer_state.y - (float)1/WrpDenom);
	  WrpDenom *= 2;
	  BenWarpin = true;
      }
      return false;
    case WRPSW:
      if (record->event.pressed) {
        if(!digitizer_state.in_range) {
	  digitizer_in_range_on();
	  digitizer_set_position(0.5,0.5);
	  WrpDenom = 4;
       	}
	  digitizer_set_position(digitizer_state.x - (float)1/WrpDenom, digitizer_state.y + (float)1/WrpDenom);
	  WrpDenom *= 2;
	  BenWarpin = true;
      }
      return false;
    case WRPSE:
      if (record->event.pressed) {
        if(!digitizer_state.in_range) {
	  digitizer_in_range_on();
	  digitizer_set_position(0.5,0.5);
	  WrpDenom = 4;
       	}
	  digitizer_set_position(digitizer_state.x + (float)1/WrpDenom, digitizer_state.y + (float)1/WrpDenom);
	  WrpDenom *= 2;
	  BenWarpin = true;
      }
      return false;
    case WRPLCLK:
      if (record->event.pressed) {
	      if (BenWarpin) {
	      	digitizer_tip_switch_on();
	      } else {
		      register_code(KC_BTN1);
	      }
      } else {
	      if (BenWarpin) {
	      	digitizer_tip_switch_off();
	      } else {
		unregister_code(KC_BTN1);
	      }
      }
      return false;
    case WRPRCLK:
      if (record->event.pressed) {
	      if (BenWarpin) {
	      	digitizer_barrel_switch_on();
	      	digitizer_tip_switch_on();
	      }
	      else {
		      register_code(KC_BTN2);
	      }
      } else {
	      if (BenWarpin) {
	      	digitizer_tip_switch_off();
	      	digitizer_barrel_switch_off();
	      } else {
		unregister_code(KC_BTN2);
	      }
      }
      return false;
    default:
      switch (keycode) {
        case WRPNE:break;
        case WRPNW:break;
        case WRPSE:break;
        case WRPSW:break; 
        default: 
		   WrpDenom = 0.5;
		   digitizer_in_range_off();
      }

  }
  return true;
}
