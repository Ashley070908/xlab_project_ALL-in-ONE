#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- OLED 配置 ---
#define SCREEN_WIDTH 128    // OLED 屏幕宽度（像素）
#define SCREEN_HEIGHT 64    // OLED 屏幕高度（像素）
#define OLED_RESET -1       // 复位引脚
#define SCREEN_ADDRESS 0x3C // OLED I2C 地址

// 自定义的 I2C 引脚（GPIO 23 和 22）
#define I2C_SDA 23
#define I2C_SCL 22

// 声明 OLED 对象
Adafruit_SSD1306 OLED(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- 计时器全局变量 ---
unsigned long startTime = 0;  // 记录系统启动时间
unsigned long lastUpdate = 0; // 记录上一次屏幕刷新的时间

// --- 步进电机配置 ---
const int pin1 = 13;
const int pin2 = 12;
const int pin3 = 14;
const int pin4 = 27;

const int stepsPerRevolution = 2048; // 28BYJ-48步进电机通常为2048步
int rotationSpeed = 2;               // 旋转速度（延迟毫秒）

// 步进电机 4 步经典控制函数
void stepMotor(int step)
{
  switch (step)
  {
  case 0: // 0011
    digitalWrite(pin1, LOW);
    digitalWrite(pin2, LOW);
    digitalWrite(pin3, HIGH);
    digitalWrite(pin4, HIGH);
    break;
  case 1: // 0110
    digitalWrite(pin1, LOW);
    digitalWrite(pin2, HIGH);
    digitalWrite(pin3, HIGH);
    digitalWrite(pin4, LOW);
    break;
  case 2: // 1100
    digitalWrite(pin1, HIGH);
    digitalWrite(pin2, HIGH);
    digitalWrite(pin3, LOW);
    digitalWrite(pin4, LOW);
    break;
  case 3: // 1001
    digitalWrite(pin1, HIGH);
    digitalWrite(pin2, LOW);
    digitalWrite(pin3, LOW);
    digitalWrite(pin4, HIGH);
    break;
  }
}

// 逆时针旋转指定步数
void rotateCounterClockwise(int steps)
{
  for (int i = 0; i < steps; i++)
  {
    stepMotor((3 - (i % 4))); // 恢复标准的 4 步反向控制
    delay(rotationSpeed);
  }
}

// 刷新 OLED 屏幕显示正计时的函数
void updateOLEDDisplay()
{
  // 计算系统运行过去的总秒数
  unsigned long currentMillis = millis();
  unsigned long totalSeconds = (currentMillis - startTime) / 1000;

  int hours = totalSeconds / 3600;
  int minutes = (totalSeconds % 3600) / 60;
  int seconds = totalSeconds % 60;

  // 清屏
  OLED.clearDisplay();

  // 1. 绘制顶部小标题 (字号 1)
  OLED.setTextSize(1);
  OLED.setTextColor(SSD1306_WHITE);
  OLED.setCursor(25, 4);
  OLED.println("TIMER RUNNING");

  // 2. 绘制大字号时间 (字号 2，格式如 00:00:00)
  OLED.setTextSize(2);
  OLED.setCursor(16, 32);

  if (hours < 10)
    OLED.print("0");
  OLED.print(hours);
  OLED.print(":");
  if (minutes < 10)
    OLED.print("0");
  OLED.print(minutes);
  OLED.print(":");
  if (seconds < 10)
    OLED.print("0");
  OLED.print(seconds);

  // 刷新显示
  OLED.display();
}

void setup()
{
  // 初始化电机控制引脚
  pinMode(pin1, OUTPUT);
  pinMode(pin2, OUTPUT);
  pinMode(pin3, OUTPUT);
  pinMode(pin4, OUTPUT);

  Serial.begin(115200);
  Serial.println("步进电机控制初始化完成");

  // 手动初始化 I2C 总线并指定引脚 (SDA=23, SCL=22)
  Wire.begin(I2C_SDA, I2C_SCL);

  // OLED 初始化
  if (!OLED.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS))
  {
    Serial.println("OLED 初始化失败，请检查接线！");
    for (;;)
      ;
  }

  OLED.clearDisplay();
  OLED.display();

  startTime = millis(); // 记录启动时的时间戳
  Serial.println("OLED 初始化完成，开始自动运行与正计时...");
}

void loop()
{
  // 每隔 500 毫秒刷新一次屏幕时间（防止高频刷新导致屏幕闪烁）
  if (millis() - lastUpdate >= 500)
  {
    updateOLEDDisplay();
    lastUpdate = millis();
  }

  // 核心自动动作：无需任何按键触发，上电直接循环执行
  Serial.println("步进电机逆时针旋转...");
  rotateCounterClockwise(205);
  delay(590);
}