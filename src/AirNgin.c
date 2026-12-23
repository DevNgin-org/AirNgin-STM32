#include "AirNgin.h"
#include <stdio.h>
#include <string.h>
/* Strict two-string objects. Decode the platform's quoted inner JSON once. */
static void ag_space(const char **p){while(**p && strchr(" \t\r\n",**p)) ++*p;}
static bool ag_char(const char **p,char c){ag_space(p); if(**p!=c)return false; ++*p;return true;}
static bool ag_string(const char **p,char *out,size_t cap){
    if(!ag_char(p,'"')) return false;
    while(**p && **p!='"'){
        unsigned char c=(unsigned char)*(*p)++;
        if(c=='\\'){
            c=(unsigned char)**p;
            if(c=='u' && !strncmp(*p,"u0022",5)){ c='"'; *p+=5; }
            else if(c=='"' || c=='\\' || c=='/') ++*p;
            else return false;
        }
        if(c<32 || c>126 || cap<=1)return false;
        *out++=(char)c;cap--;
    }
    *out=0;return ag_char(p,'"');
}
static bool ag_object(const char *p,const char *a,char *x,size_t nx,const char *b,char *y,size_t ny){
    char k[20];bool ax=false,by=false;
    if(!ag_char(&p,'{'))return false;
    for(int i=0;i<2;i++){
        if((i&&!ag_char(&p,','))||!ag_string(&p,k,sizeof k)||!ag_char(&p,':'))return false;
        if(!strcmp(k,a)&&!ax) ax=ag_string(&p,x,nx);
        else if(!strcmp(k,b)&&!by) by=ag_string(&p,y,ny);
        else return false;
    }
    if(!ag_char(&p,'}'))return false;
    ag_space(&p);return ax&&by&&!*p;
}
static bool valid(const char *v,size_t limit,bool key){
 if(!v||!*v)return false;
 for(size_t i=0;v[i];i++){
  char c=v[i];
  if(i>=limit||!((c>='a'&&c<='z')||(c>='A'&&c<='Z')||(c>='0'&&c<='9')||(key&&(c=='_'||c=='-'||c=='.'))))return false;
 }
 return true;
}
bool AirNgin_command(const char *serial,const void *payload,size_t length,AirNginCommand *out){
 char msg[640],id[15],data[256];
 if(!out||!payload||!valid(serial,14,false)||strlen(serial)!=14||length>=sizeof msg||memchr(payload,0,length))return false;
 memcpy(msg,payload,length);msg[length]=0;
 AirNginCommand result={{0},{0}};
 if(!ag_object(msg,"deviceSerial",id,sizeof id,"data",data,sizeof data)||strcmp(id,serial)||
    !ag_object(data,"key",result.key,sizeof result.key,"value",result.value,sizeof result.value)||
    !valid(result.key,64,true))return false;
 *out=result;return true;
}
size_t AirNgin_report(const char *key,const char *value,char *out,size_t capacity){
 if(!out||!capacity)return 0;
 out[0]=0;
 if(!valid(key,64,true)||!value||strlen(value)>128)return 0;
 for(const unsigned char *p=(const unsigned char*)value;*p;p++)if(*p<32||*p>126||*p=='"'||*p=='\\')return 0;
 int n=snprintf(out,capacity,"[{\"key\":\"%s\",\"value\":\"%s\"}]",key,value);
 if(n<0||(size_t)n>=capacity){out[0]=0;return 0;}
 return n;
}
bool AirNgin_topics(const char *project,const char *serial,char *down,size_t n,char *up,size_t m){
 if(!down||!up||!valid(project,16,false)||strlen(project)!=16||!valid(serial,14,false)||strlen(serial)!=14||n<47||m<32)return false;
 int a=snprintf(down,n,"%s/ServerToDevice/%s",project,serial);
 int b=snprintf(up,m,"%s/DeviceToServer",project);
 return a>0&&b>0&&(size_t)a<n&&(size_t)b<m;
}
