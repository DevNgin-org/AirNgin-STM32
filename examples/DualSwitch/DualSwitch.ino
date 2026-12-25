// Register ch1 and ch2 with on/off values. Turn both on, then turn ch1 off. ch2 stays on. State lives in RAM and resets on reboot. Use unloaded PB1 and PB10. This codec example needs your authenticated transport to call handleMessage.
#include <AirNgin.h>
static const char serialId[]="TEST0000000000";
void handleMessage(const char *payload,size_t length){
 AirNginCommand command;
 if(!AirNgin_command(serialId,payload,length,&command)||(strcmp(command.key,"ch1") && strcmp(command.key,"ch2")))return;
 if(strcmp(command.value,"on")&&strcmp(command.value,"off"))return;
 const auto pin = !strcmp(command.key,"ch1") ? PB1 : PB10;
 digitalWrite(pin,strcmp(command.value,"on")==0?HIGH:LOW);
 char report[80];
 if(AirNgin_report(command.key,digitalRead(pin)?"on":"off",report,sizeof report))Serial.println(report);
}
void setup(){ Serial.begin(115200);pinMode(PB10,OUTPUT);digitalWrite(PB10,LOW);pinMode(PB1,OUTPUT);digitalWrite(PB1,LOW); }
void loop(){ /* Supply authenticated messages to handleMessage. */ }
