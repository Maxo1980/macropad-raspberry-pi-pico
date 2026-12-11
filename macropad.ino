// Macropad 12 teclas + encoder (volumen) + pulsador (mute)
// Raspberry Pi Pico - Arduino IDE (core arduino-pico de Earle Philhower)
// Tools -> USB Stack -> "Adafruit TinyUSB"

#include <Adafruit_TinyUSB.h>

// ---------- Pines ----------
const uint8_t KEY_PINS[12] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11};
const uint8_t ENC_A = 12;   // CLK
const uint8_t ENC_B = 13;   // DT
const uint8_t ENC_SW = 14;  // pulsador = mute

// ---------- HID ----------
enum { RID_KEYBOARD = 1, RID_CONSUMER };

uint8_t const desc_hid_report[] = {
  TUD_HID_REPORT_DESC_KEYBOARD(HID_REPORT_ID(RID_KEYBOARD)),
  TUD_HID_REPORT_DESC_CONSUMER(HID_REPORT_ID(RID_CONSUMER))
};

Adafruit_USBD_HID usb_hid;

// Cada tecla manda Ctrl+Alt+Shift + letra (A a L)
const uint8_t MODS = KEYBOARD_MODIFIER_LEFTCTRL |
                     KEYBOARD_MODIFIER_LEFTALT |
                     KEYBOARD_MODIFIER_LEFTSHIFT;
const uint8_t KEYCODES[12] = {
  HID_KEY_A, HID_KEY_B, HID_KEY_C, HID_KEY_D,
  HID_KEY_E, HID_KEY_F, HID_KEY_G, HID_KEY_H,
  HID_KEY_I, HID_KEY_J, HID_KEY_K, HID_KEY_L
};

// ---------- Estado ----------
bool keyState[12];
uint32_t keyTime[12];
bool swState = false;
uint32_t swTime = 0;
uint8_t encState = 0;
int8_t encAcc = 0;

const uint32_t DEBOUNCE_MS = 8;

void sendConsumer(uint16_t code) {
  while (!usb_hid.ready()) delay(1);
  usb_hid.sendReport16(RID_CONSUMER, code);
  delay(5);
  while (!usb_hid.ready()) delay(1);
  usb_hid.sendReport16(RID_CONSUMER, 0);
}

void sendKeyboard() {
  uint8_t keycodes[6] = {0};
  uint8_t n = 0;
  for (uint8_t i = 0; i < 12 && n < 6; i++) {
    if (keyState[i]) keycodes[n++] = KEYCODES[i];
  }
  while (!usb_hid.ready()) delay(1);
  if (n > 0) {
    usb_hid.keyboardReport(RID_KEYBOARD, MODS, keycodes);
  } else {
    usb_hid.keyboardRelease(RID_KEYBOARD);
  }
}

void setup() {
  usb_hid.setPollInterval(2);
  usb_hid.setReportDescriptor(desc_hid_report, sizeof(desc_hid_report));
  usb_hid.begin();

  for (uint8_t i = 0; i < 12; i++) {
    pinMode(KEY_PINS[i], INPUT_PULLUP);
    keyState[i] = false;
    keyTime[i] = 0;
  }
  pinMode(ENC_A, INPUT_PULLUP);
  pinMode(ENC_B, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);

  encState = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);

  while (!TinyUSBDevice.mounted()) delay(1);
}

void loop() {
  uint32_t now = millis();

  // --- Teclas de macro ---
  bool changed = false;
  for (uint8_t i = 0; i < 12; i++) {
    bool pressed = (digitalRead(KEY_PINS[i]) == LOW);
    if (pressed != keyState[i] && (now - keyTime[i]) > DEBOUNCE_MS) {
      keyState[i] = pressed;
      keyTime[i] = now;
      changed = true;
    }
  }
  if (changed) sendKeyboard();

  // --- Pulsador del encoder = mute ---
  bool sw = (digitalRead(ENC_SW) == LOW);
  if (sw != swState && (now - swTime) > 20) {
    swState = sw;
    swTime = now;
    if (sw) sendConsumer(HID_USAGE_CONSUMER_MUTE);
  }

  // --- Giro del encoder = volumen ---
  static const int8_t table[16] = {0, -1, 1, 0, 1, 0, 0, -1,
                                   -1, 0, 0, 1, 0, 1, -1, 0};
  uint8_t cur = (digitalRead(ENC_A) << 1) | digitalRead(ENC_B);
  if (cur != (encState & 0x03)) {
    encState = ((encState << 2) | cur) & 0x0F;
    encAcc += table[encState];
    if (encAcc >= 4) {
      encAcc = 0;
      sendConsumer(HID_USAGE_CONSUMER_VOLUME_INCREMENT);
    } else if (encAcc <= -4) {
      encAcc = 0;
      sendConsumer(HID_USAGE_CONSUMER_VOLUME_DECREMENT);
    }
  }
}
