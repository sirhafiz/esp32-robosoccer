#include <Robojax_L298N_DC_motor.h>
#include <BluetoothSerial.h>

//--------- Flag structure --------------------------------------
typedef struct _vFlag
{
  uint8_t BTFlag = 0;
  uint8_t DC_Flag = 0;
  uint8_t CANFlag = 0;
  uint8_t I2C_Flag = 0;
  uint8_t BMP180Flag = 0;
  uint8_t DS18B20Flag = 0;
  uint8_t JSONFlag = 0;
  uint8_t Radar_L_Flag = 0;
  uint8_t Radar_R_Flag = 0;
  uint8_t sensor_Flag = 0;
  uint8_t sensor1_Flag = 0;
  uint8_t initial_Flag = 0;
  uint8_t Tone_Flag = -1;
  uint8_t IR_RECV_Flag = 0;
  uint8_t IR_SEND_Flag = 0;
  uint8_t FunctionFlag = 3;
  uint8_t SendFlag = 0;
  uint8_t BMPCnt = 0;
} vFlag;
vFlag *flag_Ptr;
vFlag flag;

//----------uart--------------
#define LINE_BUFFER_LENGTH 64
//--------- uart structure --------------------------------------
typedef struct _vUart
{
  char c;
  int lineIndex = 0;
  int line1Index = 0;
  int BTlineIndex = 0;
  bool lineIsComment;
  bool lineSemiColon;
  char line[128];
  char BTline[20];
  String inputString;
  String BTinputString;
  String S1inputString;
  int V[16];
  char ctemp[30];
  char I2C_Data[80];
  int DC_Spped = 50;
  float Voltage[16];
  int Buffer[128];
  int StartCnt = 0;
  int ReadCnt = 0;
  int sensorValue = 0;
} vUart;
vUart *Uart_Ptr;
vUart Uart;

//---------BT--------------------
BluetoothSerial SerialBT;

//-------------L298 motor setup----------------------------------
// motor 1 settings
#define IN1 16
#define IN2 17
#define ENA 4

// motor 2 settings
#define IN3 18
#define IN4 19
#define ENB 5

const int CCW = 2;
const int CW = 1;

#define motor1 1
#define motor2 2

// ✅ Constructor dah betul, hanya 6 parameter
Robojax_L298N_DC_motor motors(IN1, IN2, ENA, IN3, IN4, ENB);

//------------- Motor Functions -------------------------------
void Forward()
{
  motors.brake(1);
  motors.brake(2);
  motors.rotate(motor1, 70, CCW);
  motors.rotate(motor2, 70, CCW);
}

void Reverse()
{
  motors.brake(1);
  motors.brake(2);
  motors.rotate(motor1, 70, CW);
  motors.rotate(motor2, 70, CW);
}

void Left()
{
  motors.brake(1);
  motors.brake(2);
  motors.rotate(motor1, 70, CW);
}

void Right()
{
  motors.brake(1);
  motors.brake(2);
  motors.rotate(motor2, 70, CW);
}

void Stop()
{
  motors.brake(1);
  motors.brake(2);
}

//-------------------------------------------------
void setup()
{
  Serial.begin(9600);
  Serial.println(F("init"));
  SerialBT.begin("BT_pali"); // nama Bluetooth

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
}
//-----------------------------------------
void loop()
{
  Serial.print(F("Main at core:"));
  Serial.println(xPortGetCoreID());
  while (1)
  {
    while (Serial.available() > 0)
    {
      Uart.c = Serial.read();

      if ((Uart.c == '\n') || (Uart.c == '\r'))
      {
        if (Uart.lineIndex > 0)
        {
          Uart.line[Uart.lineIndex] = '\0';
          processCommand(Uart.line);
          Uart.lineIndex = 0;
          Uart.inputString = "";
        }
        Uart.lineIsComment = false;
        Uart.lineSemiColon = false;
        Serial.println(F("ok>"));
      }
      else
      {
        if ((Uart.lineIsComment) || (Uart.lineSemiColon))
        {
          if (Uart.c == ')') Uart.lineIsComment = false;
        }
        else
        {
          if (Uart.c == '/')
          {
          }
          else if (Uart.c == '~')
          {
            Uart.lineIsComment = true;
          }
          else if (Uart.c == ';')
          {
            Uart.lineSemiColon = true;
          }
          else if (Uart.lineIndex >= LINE_BUFFER_LENGTH - 1)
          {
            Serial.println("ERROR - lineBuffer overflow");
            Uart.lineIsComment = false;
            Uart.lineSemiColon = false;
          }
          else if (Uart.c >= 'a' && Uart.c <= 'z')
          {
            Uart.line[Uart.lineIndex] = Uart.c - 'a' + 'A';
            Uart.lineIndex++;
            Uart.inputString += (char)(Uart.c - 'a' + 'A');
          }
          else
          {
            Uart.line[Uart.lineIndex] = Uart.c;
            Uart.lineIndex++;
            Uart.inputString += Uart.c;
          }
        }
      }
    }

    while (SerialBT.available())
    {
      String BTdata = SerialBT.readString();
      Serial.println(BTdata);
      BTprocessCommand(BTdata);
    }
  }
}

//------------------- Bluetooth Command Handler -----------------
void BTprocessCommand(String data)
{
  if (data == "F")
  {
    Serial.println(F("Forward"));
    Forward();
  }
  if (data == "L")
  {
    Serial.println(F("Left"));
    Left();
  }
  if (data == "R")
  {
    Serial.println(F("Right"));
    Right();
  }
  if (data == "B")
  {
    Serial.println(F("Reverse"));
    Reverse();
  }
  if (data == "S")
  {
    Serial.println(F("Stop"));
    Stop();
  }
}

//------------------- Serial Command Handler -----------------
void processCommand(char *data)
{
  int len = Uart.inputString.length();

  if (strstr(data, "VER") != NULL)
  {
    Serial.println(F("ESP32_20230710"));
  }
  if (strstr(data, "F") != NULL)
  {
    Serial.println(F("Forward"));
    Forward();
  }
  if (strstr(data, "L") != NULL)
  {
    Serial.println(F("Left"));
    Left();
  }
  if (strstr(data, "R") != NULL)
  {
    Serial.println(F("Right"));
    Right();
  }
  if (strstr(data, "B") != NULL)
  {
    Serial.println(F("Reverse"));
    Reverse();
  }
  if (strstr(data, "S") != NULL)
  {
    Serial.println(F("Stop"));
    Stop();
  }
}
