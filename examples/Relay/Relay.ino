#include <AirNgin.h>
static const char serialId[]="TEST0000000000";
void handleMessage(const char *payload,size_t length){
 AirNginCommand command;
 if(!AirNgin_command(serialId,payload,length,&command)||strcmp(command.key,"ch1"))return;
 if(strcmp(command.value,"on")&&strcmp(command.value,"off"))return;
 digitalWrite(PB1,strcmp(command.value,"on")==0?HIGH:LOW);
 char report[80];
 if(AirNgin_report("ch1",digitalRead(PB1)?"on":"off",report,sizeof report))Serial.println(report);
}
void setup(){ Serial.begin(115200);pinMode(PB1,OUTPUT);digitalWrite(PB1,LOW); }
void loop(){ /* Supply authenticated messages to handleMessage. */ }
