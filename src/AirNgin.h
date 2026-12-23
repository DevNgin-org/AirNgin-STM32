#ifndef AIRNGIN_H
#define AIRNGIN_H
#include <stddef.h>
#include <stdbool.h>
#ifdef __cplusplus
extern "C" {
#endif
/* All buffers belong to the caller. Supply authenticated MQTT messages only. */
typedef struct { char key[65], value[129]; } AirNginCommand;
bool AirNgin_command(const char *serial,const void *payload,size_t length,AirNginCommand *out);
size_t AirNgin_report(const char *key,const char *value,char *out,size_t capacity);
bool AirNgin_topics(const char *project,const char *serial,char *down,size_t n,char *up,size_t m);
#ifdef __cplusplus
}
#endif
#endif
