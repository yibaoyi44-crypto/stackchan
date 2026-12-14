// stare: 平时眨眼，摸一下头顶就慢慢转过来盯着你
#include <Arduino.h>
#include <M5StackChan.h>

// 角度单位：10 = 1 度。上下只用中间一段，不顶到限位
const int REST_PITCH  = 200;
const int STARE_YAW   = 250;
const int STARE_PITCH = 350;

M5Canvas canvas(&M5StackChan.Display());
bool staring = false;
uint32_t stareUntil = 0;
uint32_t nextBlink = 0;
int side = 1;

// open: 眼睛睁开的高度
void drawFace(int open)
{
    canvas.fillScreen(TFT_BLACK);
    for (int x : {95, 225}) {
        canvas.fillEllipse(x, 100, 18, open, TFT_WHITE);
    }
    canvas.fillRect(135, 170, 50, 5, TFT_WHITE);
    canvas.pushSprite(0, 0);
}

void setup()
{
    M5StackChan.begin();
    canvas.setColorDepth(8);
    canvas.setPsram(true);
    canvas.createSprite(320, 240);
    M5StackChan.Motion.move(0, REST_PITCH, 200);
    drawFace(18);
}

void loop()
{
    M5StackChan.update();
    uint32_t now = millis();

    if (!staring && M5StackChan.TouchSensor.wasPressed()) {
        staring = true;
        stareUntil = now + 5000;
        side = -side;  // 左右轮着来
        drawFace(6);   // 眯眼
        M5StackChan.Motion.move(side * STARE_YAW, STARE_PITCH, 120);
    }

    if (staring && now > stareUntil) {
        staring = false;
        drawFace(18);
        M5StackChan.Motion.move(0, REST_PITCH, 200);
    }

    if (!staring && now > nextBlink) {
        drawFace(2);
        delay(120);
        drawFace(18);
        nextBlink = millis() + random(2000, 6000);
    }

    delay(20);
}
