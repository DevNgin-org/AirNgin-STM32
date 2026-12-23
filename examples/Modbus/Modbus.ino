#include <AirNgin.h>
Uart rtu(PA10,PA9); // USART1 RX, TX. Use a 3.3 V RS-485 transceiver with automatic direction.
// Function 03 response, two registers: signed tenths Celsius and unsigned tenths RH.
bool decode(const uint8_t *b,size_t len){
 if(len!=9||b[0]!=1||b[1]!=3||b[2]!=4)return false;
 uint16_t crc=65535;
 for(int i=0;i<7;i++){crc^=b[i];for(int j=0;j<8;j++)crc=(crc&1)?(crc>>1)^0xa001:crc>>1;}
 if(crc!=(b[7]|(b[8]<<8)))return false;
 int t=int16_t((b[3]<<8)|b[4]),h=(b[5]<<8)|b[6];
 if(h>1000)return false;
 char v[16],p[96];
 snprintf(v,sizeof v,"%s%d.%d",t<0?"-":"",abs(t)/10,abs(t)%10);
 if(AirNgin_report("temperature",v,p,sizeof p))Serial.println(p);
 snprintf(v,sizeof v,"%d.%d",h/10,h%10);
 if(AirNgin_report("humidity",v,p,sizeof p))Serial.println(p);
 return true;
}
void setup(){Serial.begin(115200);rtu.begin(9600);rtu.setTimeout(50);}
void loop(){uint8_t b[9];if(rtu.available())decode(b,rtu.readBytes(b,9));}
