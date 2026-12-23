#include <AirNgin.h>
void setup(){analogReadResolution(10);Serial.begin(115200);}
void loop(){
 char payload[96],reading[12];
 const int millivolts=analogRead(PA1)*3300/1023; // LM35, 10-bit ADC and 3.3V reference
 snprintf(reading,sizeof reading,"%d.%d",millivolts/10,millivolts%10);
 if(AirNgin_report("temperature",reading,payload,sizeof payload))Serial.println(payload);
 delay(5000);
}
