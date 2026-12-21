/*********************************************************************
PS2256 - PS/2 Keyboard to IBM 5556 Converter(5556 Keyboard Emulator)
Ver.:100B102
Work with PS2276 board for ESP32
351Workshop - 2026 
**********************************************************************/
#include <Arduino.h>

const int _55clk = 18;
const int _55data = 19;
const int _2clk = 22;
const int _2data = 23;

void gohi(int pin) {
  digitalWrite(pin, HIGH);
  pinMode(pin, INPUT);
}

void golo(int pin) {
  pinMode(pin, OUTPUT_OPEN_DRAIN);
  digitalWrite(pin, LOW);
}

void setup() {
  // put your setup code here, to run once:
  gohi(_55data);
  gohi(_55clk);
  gohi(_2data);
  gohi(_2clk);
  Serial.begin(115200);
}


/*XT Keyboard Section*/
const int xtClkSpd = 100;
void _XTsendData(unsigned char data)
{
  gohi(_55data);
  gohi(_55clk);

  golo(_55data);
  golo(_55clk);
  delayMicroseconds(10);
  gohi(_55data);
  delayMicroseconds(xtClkSpd/2);
  gohi(_55clk);
  delayMicroseconds(xtClkSpd/2);
  golo(_55clk);

  for(int i=0;i<8;i++)
  {
    delayMicroseconds(xtClkSpd/4);
    if(data & 0x01)
    {
      gohi(_55data);
    }
    else
    {
      golo(_55data);
    }
    delayMicroseconds(xtClkSpd/4);
    gohi(_55clk);
    delayMicroseconds(xtClkSpd/2);
    golo(_55clk);

    data = data >> 1;
  }

  delayMicroseconds(10);
  golo(_55data);

  delayMicroseconds(xtClkSpd/2);
  gohi(_55clk);
}

void XTsendDataStr(unsigned char *str, int l)
{
  for(int i = 0; i < l - 1; i++)
  {
    _XTsendData(str[i]);
    delayMicroseconds(xtClkSpd/4);
    gohi(_55data);
  }
  _XTsendData(str[l - 1]);
  delayMicroseconds(xtClkSpd);
  gohi(_55data);
}

void XTsendData(char d)
{
  _XTsendData(d);
  delayMicroseconds(xtClkSpd);
  gohi(_55data);
}

void XTsendKbdID()
{
  unsigned char kbdID[4] = {0xB1, 0x35, 0x10};
  XTsendDataStr(kbdID, 3);
}
/*******************************/

/*Data translation section*/
const char scanMapper56_nml[255] = {
//0     1     2     3     4     5     6     7     8     9     A     B     C     D     E     F
0xff, 0x70, 0xff, 0x6c, 0x6a, 0x68, 0x69, 0x73, 0x74, 0x71, 0x6f, 0x6d, 0x6b, 0x3c, 0x3d, 0xff,//0
0x75, 0xf2, 0x38, 0x35, 0x31, 0x18, 0x24, 0xff, 0x76, 0xff, 0x01, 0x0d, 0x0c, 0x19, 0x25, 0xff,//1
0x77, 0x03, 0x02, 0x0e, 0x1a, 0x27, 0x26, 0xff, 0x78, 0x34, 0x04, 0x0f, 0x1c, 0x1b, 0x28, 0xff,//2
0x79, 0x06, 0x05, 0x11, 0x10, 0x1d, 0x29, 0xff, 0x7a, 0xff, 0x07, 0x12, 0x1e, 0x2a, 0x2b, 0xff,//3
0x7b, 0x08, 0x13, 0x1f, 0x20, 0x2d, 0x2c, 0x7c, 0x7c, 0x09, 0x0a, 0x14, 0x15, 0x21, 0x2e, 0xff,//4
0x7d, 0x0b, 0x16, 0xff, 0x22, 0x2f, 0xff, 0x7e, 0x3a, 0x39, 0x3b, 0x23, 0xff, 0x17, 0xff, 0x7f,//5
0xff, 0xff, 0xff, 0xff, 0x35, 0xff, 0x3e, 0x33, 0xff, 0x57, 0x30, 0x5a, 0x5d, 0xff, 0xff, 0xff,//6
0x55, 0x56, 0x58, 0x5b, 0x5c, 0x5e, 0x4c, 0x64, 0x72, 0x63, 0x59, 0x67, 0x66, 0x5f, 0xf0, 0xff,//7
0xff, 0xff, 0xff, 0x6e, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff //8
};
const char scanMapper56_e0p[255] = {
//0     1     2     3     4     5     6     7     8     9     A     B     C     D     E     F
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,//0
0xff, 0xf3, 0xff, 0xff, 0x37, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x32,//1
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x36, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xf1,//2
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff,//3
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x65, 0xff, 0xff, 0xff, 0xff, 0xff,//4
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x60, 0xff, 0xff, 0xff, 0xff, 0xff,//5
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0x50, 0xff, 0x4b, 0x53, 0xff, 0xff, 0xff,//6
0x52, 0x4f, 0x4a, 0xff, 0x4d, 0x4e, 0xff, 0xff, 0xff, 0xff, 0x51, 0xff, 0xff, 0x54, 0xff, 0xff,//7
0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 0xff //8
};

bool isMapShift = 0;
bool isJISkbd = 0;
unsigned char scanStdTo56(unsigned char *in, int l)
{
  unsigned char buffer = 0;
  if(l == 1)//Nml make
    buffer = scanMapper56_nml[in[0]];
  else if(l == 2 && in[0] == 0xe0)//e0 make
    buffer = scanMapper56_e0p[in[1]];
  else if(l == 2 && in[0] != 0xe0)//Nml break
  {
    buffer = scanMapper56_nml[in[1]];
    if( buffer == 0x38 || buffer == 0x31 || buffer == 0x3a 
      || buffer == 0x39 || buffer == 0x32 || buffer == 0x36 || buffer == 0x41)
      return buffer + 0x80;
    else
      return 0xff;
  }
  else if(l == 3)//0e break
  {
    buffer = scanMapper56_e0p[in[2]];
    if( buffer == 0x38 || buffer == 0x31 || buffer == 0x3a 
      || buffer == 0x39 || buffer == 0x32 || buffer == 0x36 || buffer == 0x41)
      return buffer + 0x80;
    else
      return 0xff;
  }
  else//PrtScr PasBrk
    return 0xff;
  
  if(buffer == 0xf0)//fn
  {
    //printf("[scanStdTo56]FN Key pressed\n");
    isMapShift = !isMapShift;
    return 0xff;
  }
  else if(buffer == 0xf1)//jis sw
  {
    //printf("[scanStdTo56]JIS SW Key pressed\n");
    isJISkbd = !isJISkbd;
    return 0xff;
  }
  else if(buffer >= 0x68 && buffer <= 0x73 && isMapShift == 1)//f1 - f12
    return buffer + 0x0c;
  else if(buffer >= 0x24 && buffer <= 0x2e && isMapShift == 1)//1, 2 - 0
    return buffer + 0x1c;
  else if(buffer == 0x0a && isMapShift == 1)//1, 2 - 0
    return 0x0b;
  else if(buffer == 0xf2)
  {
    if(isJISkbd == 1)
    {
      return 0x32;
    }
    else
    {
      return 0x33;
    }
  }
  else if(buffer == 0xf3)
  {
    if(isJISkbd == 1)
    {
      return 0x36;
    }
    else
    {
      return 0x35;
    }
  }
  else
    return buffer;

  return 0xff;
}

/*******************************/

/*PS2 Keyboard Section*/
void ps2SendData(unsigned char data)
{

}

int waitWithTimeout(int pin, bool v, long long int time)
{
  long long int i = 0;
  for(i = 0; i < time; i++)
  {
    if(digitalRead(pin) != v)
      break;
  }
  return i;
}
const long long int readTimeout = 1000 * 1000;
unsigned char ps2ReadData()
{
  if(waitWithTimeout(_2clk, HIGH, readTimeout) == readTimeout)
    return 0;
  if(digitalRead(_2data) == HIGH)
    return 0;
  if(waitWithTimeout(_2clk, LOW, readTimeout) == readTimeout)
    return 0;

  unsigned char buffer = 0;
  for(int i = 0;i < 8;i++)
  {
    if(waitWithTimeout(_2clk, HIGH, readTimeout) == readTimeout)
      return 0;
    buffer = buffer >> 1;
    buffer += (digitalRead(_2data)) * 0x80;
    if(waitWithTimeout(_2clk, LOW, readTimeout) == readTimeout)
      return 0;
  }

  if(waitWithTimeout(_2clk, HIGH, readTimeout) == readTimeout)
    return 0;
  if(waitWithTimeout(_2clk, LOW, readTimeout) == readTimeout)
    return 0;

  if(waitWithTimeout(_2clk, HIGH, readTimeout) == readTimeout)
    return 0;
  if(digitalRead(_2data) == LOW)
    return 0;
  if(waitWithTimeout(_2clk, LOW, readTimeout) == readTimeout)
    return 0;
  
  return buffer;
}

bool ps2ReadDataStr(unsigned char *out)
{
  for(int i = 0; ;i++)
  {
    out[i] = ps2ReadData();
    if(out[i] == 0)
       return 0;
    if(out[i] != 0xe0 && out[i] != 0xf0)
    {
      out[i+1] = 0;
      break;
    }
    while(digitalRead(_2clk) == HIGH);
  }
  delay(10);
  return 1;
}
/*******************************/

void loop() {
  unsigned char buffer[10] = { 0 };
  while(1)
  {
    if(digitalRead(_55clk) == LOW)
    {
      while(digitalRead(_55clk) == LOW);
      delay(30);
      XTsendKbdID();
      delay(10);
    }
    if(digitalRead(_2clk) == LOW)
    {
      ps2ReadDataStr(buffer);
      //printf("[loop()]: 0x%x 0x%x 0x%x in STD scancode pressed\n", buffer[0], buffer[1], buffer[2]);
      buffer[0] = scanStdTo56(buffer, strlen((char *)buffer));
      if(buffer[0] == 0xff)
        continue;
      printf("[loop()]: 0x%x in 5556 scancode pressed\n", buffer[0]);
      XTsendData(buffer[0]);
    }
  }
}
