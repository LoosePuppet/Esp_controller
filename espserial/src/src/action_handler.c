#include <libserialport.h>
#include <cjson/cJSON.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "port_handler.h"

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
    char *res = (char *)malloc(256 * sizeof(char));
    result = send_data(esp, send, &res, 1100);
    int response = -1;
    if(result > 0){
        cJSON *data = cJSON_Parse(res);
        cJSON *rc = NULL;
        rc = cJSON_GetObjectItem(data, "rc");
        response = rc->valueint;
        cJSON_Delete(data);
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

    char *res = (char *)calloc(256, sizeof(char));
    result = send_data(esp, send, &res, 2000);
    int response = -1;
    if(result > 0){
        cJSON *data = cJSON_Parse(res);
        cJSON *msg = NULL;
        cJSON *rc = NULL;
        msg = cJSON_GetObjectItem(data, "msg");
        rc = cJSON_GetObjectItem(data, "rc");
        response = rc->valueint;
        switch (rc->valueint) {
        case 0:
            if(strstr(msg->valuestring, "successfully read") == NULL) {
                response = 100;
                break;
            }
            
            response = rc->valueint;
            cJSON *info = NULL;
            info = cJSON_GetObjectItem(data, "data");
            cJSON *humidity = NULL;
            cJSON *temperature = NULL;
            humidity = cJSON_GetObjectItem(info, "humidity");
            temperature = cJSON_GetObjectItem(info, "temperature");
            *hum = humidity->valuedouble;
            *temp = temperature->valuedouble;
            break;
        
        default:
            break;
        }
        cJSON_Delete(data);
    }
clean:
    sp_free_port(esp);
    free(res);
    return response;
}