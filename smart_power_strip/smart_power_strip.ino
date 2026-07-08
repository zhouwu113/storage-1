#define BLINKER_WIFI   //WIFI模式
#include <Blinker.h>
#include <Freenove_WS2812_Lib_for_ESP32.h>

/*===========测试用ESP32板载RGB变量============*/
#define LEDS_COUNT  8
#define LEDS_PIN	38
#define CHANNEL		0

Freenove_ESP32_WS2812 strip = Freenove_ESP32_WS2812(LEDS_COUNT, LEDS_PIN, CHANNEL, TYPE_GRB);

uint8_t m_color[3] = {255, 0, 0};

/*===========定时器相关变量============*/
unsigned long last_time = 0;  // 上次触发的时间
const unsigned long interrupt_time = 1000;  // 触发间隔（1000毫秒 = 1秒）

/*===========物联网相关变量============*/
char auth[] = "50eba5fe9f49";   //设备密钥
char ssid[] = "OnePlus 13";     //WiFi名
char pswd[] = "1234567890";     //WiFi密码

/*===========GPIO定义============*/
#define key_all   10
#define key_1     14
#define key_2     13
#define key_3     11

#define temp_all  6

/*===========高温断电阈值============*/
#define high_temp 50

/*===========点灯科技AAP界面设置============*/
/*===========总开关============*/
BlinkerButton Button_all("btn_all");

BlinkerButton Button_total("btn_total");

/*===========开关1============*/
BlinkerButton Button_one("btn_one");

BlinkerButton Button_first("btn_first");

/*===========开关2============*/
BlinkerButton Button_two("btn_two");

BlinkerButton Button_second("btn_second");

/*===========开关3============*/
BlinkerButton Button_three("btn_three");

BlinkerButton Button_third("btn_third");

/*===========温度============*/
BlinkerNumber Number_all("temp_all");

/*===========NTC温度转换函数============*/
float readtemp(int pinNo)
{
  int sensorValue = analogRead(pinNo);
  float voltage = (sensorValue / 4095.00) * 3.3 ;
  float res = 10000 * voltage / (3.3-voltage);
  float temp = 1 / ((log(res / 10000) / 3980) + 1 / 298.15) - 273.15;

  return temp;
}

/*===========APP插座开关状态显示更新函数============*/
void button_update(BlinkerButton btn,int pin_num)
{
    // digitalWrite(pin_num, !digitalRead(pin_num));
    if(digitalRead(pin_num))
    {
      btn.color("#0000FF");   //通电时为蓝色

      btn.print();
    } else
    {
      btn.color("#FFFFFF");   //未通电时为白色

      btn.print();
    }
}

/*===========APP插座状态显示控制函数============*/
/*===========总开关============*/
void button_all_callback(const String & state)
{
  digitalWrite(key_all, !digitalRead(key_all));   //APP上按下开关时反转电平状态

  button_update(Button_total,key_all);    //更新APP显示状态
}

/*===========开关1============*/
void button_one_callback(const String & state)
{
  digitalWrite(key_1, !digitalRead(key_1));

  button_update(Button_first,key_1);
}

/*===========开关2============*/
void button_two_callback(const String & state)
{
  digitalWrite(key_2, !digitalRead(key_2));

  button_update(Button_second,key_2);
}

/*===========开关3============*/
void button_three_callback(const String & state)
{
  digitalWrite(key_3, !digitalRead(key_3));

  button_update(Button_third,key_3);
}

/*===========温度数据发送============*/
void temp_read(void)
{
  if (millis() - last_time >= interrupt_time) //判断触发时间
  {
    last_time = millis(); //更新触发时间

    Number_all.print(readtemp(temp_all)); //返回温度
  }
}

/*===========温度异常断电============*/
void temp_warn()
{
  if (readtemp(temp_all) >= high_temp)
  {
    if (digitalRead(key_all))
    {
      digitalWrite(key_all, !digitalRead(key_all));
    }
  }
}

void setup()
{
  strip.begin();
	strip.setBrightness(10);

/*===========引脚模式设置============*/
  pinMode(key_all, OUTPUT);
  pinMode(key_1, OUTPUT);
  pinMode(key_2, OUTPUT);
  pinMode(key_3, OUTPUT);

  pinMode(temp_all, INPUT);

/*===========接入点灯科技APP============*/
  Blinker.begin(auth, ssid, pswd); 

/*===========APP按键调用============*/
  Button_all.attach(button_all_callback);
  Button_one.attach(button_one_callback);
  Button_two.attach(button_two_callback);
  Button_three.attach(button_three_callback);
}

void loop()
{
  Blinker.run();

  temp_read();
  temp_warn();

/*===========板载RGB常量，确定开发板状态============*/
  for (int i = 0; i < LEDS_COUNT; i++)
	{
		strip.setLedColorData(i, m_color[0], m_color[1], m_color[2]);
		strip.show();
	}
}