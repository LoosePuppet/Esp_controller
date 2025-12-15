#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <libserialport.h>
#include <libubus.h>

#include "port_handler.h"
#include "ubus_handler.h"

volatile sig_atomic_t run = 1;

void sig_handler(int signum)
{
    run = 0;
}

int main()
{
    /*signal(SIGINT, sig_handler);
    signal(SIGTERM, sig_handler);
    signal(SIGSTOP, sig_handler);*/

    struct ubus_context *ctx;
    uloop_init();
    ctx = ubus_connect(NULL);
    if(!ctx){
        fprintf(stderr, "Failed to connect to ubus\n");
        return -1;
    }
    ubus_add_uloop(ctx);
    add_ubus_object(ctx);
    uloop_run();
    ubus_free(ctx);
    uloop_done();
    return 0;
}