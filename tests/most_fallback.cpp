// SPDX-License-Identifier: MPL-2.0
#include "dme.hpp"
#include <assert.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace gauges;
int main() {
    alarm(6);
    int pair[2];
    assert(socketpair(AF_UNIX, SOCK_DGRAM, 0, pair) == 0);
    assert(dup2(pair[1], 10) == 10);
    setenv("NBT_DIAG_FD", "10", 1);
    Store store;
    Dme worker(&store);
    assert(worker.start(NULL, NULL, 0));
    uint8_t p[256];
    int fd = pair[0];
    assert(recv(fd,p,sizeof(p),0)==9 && p[1]==0x12 && p[6]==0x22 && p[7]==0xf1 && p[8]==0x50);
    p[0]=0x81; p[4]=1; p[5]=2;  // MOST timeout
    assert(send(fd,p,6,0)==6);
    assert(recv(fd,p,sizeof(p),0)==9 && p[1]==0x29 && p[6]==0x22 && p[7]==0xdb && p[8]==0xe4);
    const uint8_t reply[] = {0x62,0xdb,0xe4,0x03,0xe8,0x03,0xe8,0x03,0xe8,0x03,0xe8};
    p[0]=0x81; p[4]=0; p[5]=2;
    memcpy(p+6, reply, sizeof(reply));
    assert(send(fd,p,6+sizeof(reply),0)==6+sizeof(reply));
    for (int i=0; i<1000 && !store.get(kWheelRR).valid; ++i) usleep(1000);
    assert(store.get(kWheelRR).valid && store.get(kWheelFL).value==10);
    assert(!store.get(kBoost).valid);
    DmeStatus status;
    worker.status(&status);
    assert(status.state==DmeStatus::kWaiting && status.timeouts==1 && status.answers==1);
    assert(worker.stop(1000));
    close(fd);
    return 0;
}
