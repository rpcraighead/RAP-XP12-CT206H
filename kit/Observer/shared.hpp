#pragma once
#include <cstdio>
#include <ctime>
#include <cstring>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <fcntl.h>
#include <cstdint>
constexpr int W=600,H=720;
struct Frame { uint64_t tick; unsigned char pixels[800][720][4]; uint64_t end; };
struct Click {int x,y,action;};
inline uint64_t nowms(){timespec t{};clock_gettime(CLOCK_MONOTONIC,&t);return uint64_t(t.tv_sec)*1000+t.tv_nsec/1000000;}
inline sockaddr_un endpoint(const char* suffix){
 sockaddr_un a{};a.sun_family=AF_UNIX;
 snprintf(a.sun_path,sizeof a.sun_path,"/run/user/%u/rap-observer.%s",getuid(),suffix);return a;
}
