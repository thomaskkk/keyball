VIA_ENABLE       = yes
EXTRAKEY_ENABLE  = yes   # Audio control and System control(+470)
OLED_ENABLE      = yes
# RGB is off: the moNa2 port (combos, Achordion) does not fit in the
# ATmega32U4 flash together with VIA, OLED and RGB.
RGBLIGHT_ENABLE  = no
COMMAND_ENABLE   = no
CAPS_WORD_ENABLE = yes
COMBO_ENABLE     = yes

# Achordion (https://getreuer.info/posts/keyboards/achordion), Apache-2.0
SRC += achordion.c
