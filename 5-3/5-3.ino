#define R 9
#define G 10
#define B 11
#define BTN 2

int mode = 1;                 // 模式1~3
int prevMode = 1;             // 記錄長按前的模式
int colorIndex = 0;           // 模式1顏色索引
bool ledOn = false;           // 模式2/3閃爍用
bool breathing = false;       // 是否進入紅藍呼吸燈
bool lastBtnState = HIGH;
unsigned long lastChangeTime = 0;
unsigned long pressStartTime = 0;

void setup() {
  pinMode(R, OUTPUT);
  pinMode(G, OUTPUT);
  pinMode(B, OUTPUT);
  pinMode(BTN, INPUT_PULLUP);
}

void loop() {
  bool btnState = digitalRead(BTN);

  // ---- 按下瞬間 ----
  if (btnState == LOW && lastBtnState == HIGH) {
    pressStartTime = millis();
  }

  // ---- 長按判斷 (>1.5秒) ----
  if (btnState == LOW && !breathing && millis() - pressStartTime > 1500) {
    breathing = true;
    prevMode = mode; // 記錄長按前的模式
  }

  // ---- 放開按鈕 ----
  if (btnState == HIGH && lastBtnState == LOW) {
    if (breathing) {
      // 結束呼吸燈，回到長按前的模式
      breathing = false;
      mode = prevMode;
      lastChangeTime = millis();
    } else {
      // 短按切換模式
      if (millis() - pressStartTime < 1500) {
        mode++;
        if (mode > 3) mode = 1;
        lastChangeTime = millis();
      }
    }
  }

  lastBtnState = btnState;

  // ---- 呼吸燈模式 ----
  if (breathing) {
    breathingEffect();
    return;
  }

  // ---- 按住但未進入呼吸燈 → LED 熄滅 ----
  if (btnState == LOW) {
    turnOff();
    return;
  }

  // ---- 各模式執行 ----
  if (mode == 1) mode1();
  else if (mode == 2) mode2();
  else if (mode == 3) mode3();
}

// ---- 模式1：綠→黃→紅，每2秒 ----
void mode1() {
  if (millis() - lastChangeTime >= 2000) {
    colorIndex = (colorIndex + 1) % 3;
    lastChangeTime = millis();
  }
  switch (colorIndex) {
    case 0: setColor(0, 255, 0); break;   // 綠
    case 1: setColor(255, 255, 0); break; // 黃
    case 2: setColor(255, 0, 0); break;   // 紅
  }
}

// ---- 模式2：黃燈閃爍 ----
void mode2() {
  if (millis() - lastChangeTime >= 500) {
    ledOn = !ledOn;
    lastChangeTime = millis();
  }
  if (ledOn) setColor(255, 255, 0);
  else turnOff();
}

// ---- 模式3：紅燈閃爍 ----
void mode3() {
  if (millis() - lastChangeTime >= 500) {
    ledOn = !ledOn;
    lastChangeTime = millis();
  }
  if (ledOn) setColor(255, 0, 0);
  else turnOff();
}

// ---- 呼吸燈：紅↔藍交替 ----
void breathingEffect() {
  static bool redPhase = true;
  static int brightness = 0;
  static int direction = 1;

  brightness += direction * 5;
  if (brightness >= 255 || brightness <= 0) {
    direction = -direction;
    if (brightness <= 0) redPhase = !redPhase; // 換顏色
  }

  if (redPhase) setColor(brightness, 0, 0);
  else setColor(0, 0, brightness);

  delay(30); // 呼吸速度
}

// ---- 共陽極：亮度反相 ----
void setColor(int r, int g, int b) {
  analogWrite(R, 255 - r);
  analogWrite(G, 255 - g);
  analogWrite(B, 255 - b);
}

// ---- 熄燈 ----
void turnOff() {
  analogWrite(R, 255);
  analogWrite(G, 255);
  analogWrite(B, 255);
}
