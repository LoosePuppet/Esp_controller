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
        if(transport == SP_TRANSPORT_USB){
            int vid, pid;
            sp_get_port_usb_vid_pid(port, &vid, &pid);
            if(pid == PID && vid == VID){
                *size += 1;
                if(esp_ports == NULL)
                    esp_ports = (struct sp_port **)malloc(*size * sizeof(struct sp_port *));
                else
                    esp_ports = (struct sp_port **)realloc(esp_ports, *size * sizeof(struct sp_port *));
                sp_copy_port(port, &esp_ports[*size-1]);
            }
        }
    }
    sp_free_port_list(list);
    return esp_ports;
}

char *esp_send(struct sp_port *port, char msg[], enum sp_return *result, int timeout)
{
    sp_open(port, SP_MODE_READ_WRITE);
    sp_set_baudrate(port, 9600);
    sp_set_bits(port, 8);
    sp_set_parity(port, SP_PARITY_NONE);
    sp_set_stopbits(port, 1);
    sp_set_flowcontrol(port, SP_FLOWCONTROL_NONE);
    int len = strlen(msg);
    sp_nonblocking_write(port, msg, len);
    char *buff = (char *)malloc(256 * sizeof(char));
    *result = sp_blocking_read(port, buff, 256, timeout);
    sp_close(port);
    return buff;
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

int turn_pin(char *port, int pin, char *mode)
{
    struct sp_port *esp = NULL;
    enum sp_return result = sp_get_port_by_name(port, &esp);
    if(result != SP_OK){
        if(esp != NULL)
            sp_free_port(esp);
        return 1;
    }
    result = check_port(esp);
    if(result != SP_OK){
        sp_free_port(esp);
        return 1;
    }
    char send[50];
    sprintf(send, "{\"action\":\"%s\", \"pin\":%d}", mode, pin);
    char *res = esp_send(esp, send, &result, 1100);
    int response = -1;
    if(result > 0){
        cJSON *data = cJSON_Parse(res);
        cJSON *msg = NULL;
        msg = cJSON_GetObjectItem(data, "msg");
        if(strcmp("Action is not valid", msg->valuestring) == 0){
            cJSON_Delete(data);
            response = 2;
            goto clean;
        }
        else if(strcmp("Pin is not valid", msg->valuestring) == 0){
            cJSON_Delete(data);
            response = 3;
            goto clean;
        }
        cJSON_Delete(data);
        response = 0;
    }
clean:
    sp_free_port(esp);
    free(res);
    return response;
}

int get_sensor(char *port, int pin, char *model, char *sensor, double *hum, double *temp)
{
    struct sp_port *esp = NULL;
    enum sp_return result = sp_get_port_by_name(port, &esp);
    if(result != SP_OK){
        if(esp != NULL)
            sp_free_port(esp);
        return 1;
    }
    result = check_port(esp);
    if(result != SP_OK){
        sp_free_port(esp);
        return 1;
    }
    char send[128];
    sprintf(send, "{\"action\": \"get\", \"sensor\": \"%s\", \"pin\": %d, \"model\": \"%s\"}", sensor, pin, model);
    char *res = esp_send(esp, send, &result, 2000);
    int response = -1;
    if(result > 0){
        cJSON *data = cJSON_Parse(res);
        cJSON *msg = NULL;
        msg = cJSON_GetObjectItem(data, "msg");
        if(strcmp(msg->valuestring, "DHT data successfully read") == 0){
            cJSON *info = NULL;
            info = cJSON_GetObjectItem(data, "data");
            cJSON *humidity = NULL;
            cJSON *temperature = NULL;
            humidity = cJSON_GetObjectItem(info, "humidity");
            temperature = cJSON_GetObjectItem(info, "temperature");
            *hum = humidity->valuedouble;
            *temp = temperature->valuedouble;
            cJSON_Delete(data);
            response = 0;
        } else {
            cJSON_Delete(data);
            response = 2;
        }
    }
clean:
    sp_free_port(esp);
    free(res);
    return response;
}