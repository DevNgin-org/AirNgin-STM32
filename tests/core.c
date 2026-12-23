#include "relay.h"
#include "AirNgin.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
const char device_id[]="TEST0000000000";
int main(void){
 AirNginCommand cmd;
 char up[48],down[64],out[96];
 assert(AirNgin_topics("TEST000000000000",device_id,down,sizeof down,up,sizeof up));
 assert(!strcmp(down,"TEST000000000000/ServerToDevice/TEST0000000000"));
 assert(!strcmp(up,"TEST000000000000/DeviceToServer"));
 assert(!AirNgin_topics("TEST00000000000#",device_id,down,64,up,48));
 const char msg[]="{\"deviceSerial\":\"TEST0000000000\",\"data\":\"{\\\"key\\\":\\\"ch2\\\",\\\"value\\\":\\\"on\\\"}\"}";
 assert(AirNgin_command(device_id,msg,strlen(msg),&cmd));
 assert(!strcmp(cmd.key,"ch2")&&!strcmp(cmd.value,"on"));
 assert(!AirNgin_command("TEST0000000001",msg,strlen(msg),&cmd));
 for(size_t n=0;n<strlen(msg);n++)assert(!AirNgin_command(device_id,msg,n,&cmd));
 assert(AirNgin_report("ch2","on",out,96)&&!strcmp(out,"[{\"key\":\"ch2\",\"value\":\"on\"}]"));
 extern unsigned pins;
 char packet[180],expected[96];
 for(int i=1;i<=2;++i)for(int j=1;j>=0;--j){
  const char *state=j?"on":"off";
  int n=snprintf(packet,sizeof packet,"{\"deviceSerial\":\"TEST0000000000\",\"data\":\"{\\\"key\\\":\\\"ch%d\\\",\\\"value\\\":\\\"%s\\\"}\"}",i,state);
  assert(!relay_receive(device_id,packet,n,out,2)&&!pins == !!j);
  assert(relay_receive(device_id,packet,n,out,sizeof out));
  snprintf(expected,sizeof expected,"[{\"key\":\"ch%d\",\"value\":\"%s\"}]",i,state);
  assert(!strcmp(expected,out)&&pins==(j?(i==1?2:1024):0));
 }
 puts("PASS codec + Cube HAL GPIO mock");
}
unsigned pins;
