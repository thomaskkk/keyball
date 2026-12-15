# VIA is off: the moNa2 port (combos, Achordion) does not fit in the
# ATmega32U4 flash together with VIA, OLED and RGB. The keymap lives in keymap.c.
VIA_ENABLE       = no
EXTRAKEY_ENABLE  = yes   # Audio control and System control(+470)
OLED_ENABLE      = yes
RGBLIGHT_ENABLE  = yes
COMMAND_ENABLE   = no
CAPS_WORD_ENABLE = yes
COMBO_ENABLE     = yes

# Achordion (https://getreuer.info/posts/keyboards/achordion), Apache-2.0
SRC += achordion.c
