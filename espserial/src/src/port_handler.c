#include <libserialport.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include <cjson/cJSON.h>

#include "port_handler.h"

struct sp_port **get_esp_ports(int *size)
{
    struct sp_port **list;
    enum sp_return result = sp_list_ports(&list);
    struct sp_port **esp_ports = NULL;
    *size = 0;
    for(int i = 0; list[i] != NULL; i++){
        struct sp_port *port = list[i];
        enum sp_transport transport = sp_get_port_transport(port);
        if(transport != SP_TRANSPORT_USB){
            continue;
        }

        int vid, pid;
        sp_get_port_usb_vid_pid(port, &vid, &pid);
        if(pid != PID || vid != VID){
            continue;
        }

        *size += 1;
        if(esp_ports == NULL)
            esp_ports = (struct sp_port **)malloc(*size * sizeof(struct sp_port *));
        else
            esp_ports = (struct sp_port **)realloc(esp_ports, *size * sizeof(struct sp_port *));
        sp_copy_port(port, &esp_ports[*size-1]);
    }
    sp_free_port_list(list);
    return esp_ports;
}

enum sp_return send_data(struct sp_port *port, char msg[], char **buff, int timeout)
{
    sp_open(port, SP_MODE_READ_WRITE);
    sp_set_baudrate(port, 9600);
    sp_set_bits(port, 8);
    sp_set_parity(port, SP_PARITY_NONE);
    sp_set_stopbits(port, 1);
    sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE);
    int len = strlen(msg);
    sp_nonblocking_write(port, msg, len);
    enum sp_return result = sp_blocking_read(port, *buff, 256, timeout);
    sp_close(port);
    return result;
}

int check_port(struct sp_port *port)
{
    enum sp_transport transport = sp_get_port_transport(port);
    if(transport == SP_TRANSPORT_USB){
        int vid, pid;
        sp_get_port_usb_vid_pid(port, &vid, &pid);
        if(vid == VID && pid == PID){
            return 0;
        }
    }
    return 1;
}