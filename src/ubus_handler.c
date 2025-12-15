#include <libubox/blobmsg_json.h>
#include <libubus.h>
#include <libserialport.h>

#include "port_handler.h"

enum {
    SWITCH_PORT,
    SWITCH_PIN,
    _SWITCH_MAX
};

enum {
    GET_PORT,
    GET_PIN,
    GET_MODEL,
    GET_SENSOR,
    _GET_MAX
};

static const struct blobmsg_policy switch_policy[] = {
    [SWITCH_PORT] = { .name = "port", .type = BLOBMSG_TYPE_STRING},
    [SWITCH_PIN]  = { .name = "pin", .type = BLOBMSG_TYPE_INT32}
};

static const struct blobmsg_policy get_policy[] = {
    [GET_PORT] = { .name = "port", .type = BLOBMSG_TYPE_STRING},
    [GET_PIN]  = { .name = "pin", .type = BLOBMSG_TYPE_INT32},
    [GET_MODEL] = { .name = "model", .type = BLOBMSG_TYPE_STRING},
    [GET_SENSOR] = { .name = "sensor", .type = BLOBMSG_TYPE_STRING}
};

int get_devices(struct ubus_context *ctx, struct ubus_object *obj,
            struct ubus_request_data *req, const char *method,
            struct blob_attr *msg);
int switch_on(struct ubus_context *ctx, struct ubus_object *obj,
            struct ubus_request_data *req, const char *method,
            struct blob_attr *msg);
int switch_off(struct ubus_context *ctx, struct ubus_object *obj,
            struct ubus_request_data *req, const char *method,
            struct blob_attr *msg);
int get_data(struct ubus_context *ctx, struct ubus_object *obj,
            struct ubus_request_data *req, const char *method,
            struct blob_attr *msg);

static const struct ubus_method esp_methods[] = {
    UBUS_METHOD_NOARG("devices", get_devices),
    UBUS_METHOD("on", switch_on, switch_policy),
    UBUS_METHOD("off", switch_off, switch_policy),
    UBUS_METHOD("get", get_data, get_policy)
};

static struct ubus_object_type esp_object_type = UBUS_OBJECT_TYPE("esp", esp_methods);

static struct ubus_object esp_object = {
    .name = "esp",
    .type = &esp_object_type,
    .methods = esp_methods,
    .n_methods = ARRAY_SIZE(esp_methods)
};

int get_devices(struct ubus_context *ctx, struct ubus_object *obj,
            struct ubus_request_data *req, const char *method,
            struct blob_attr *msg)
{
    struct blob_buf b = {};

    blob_buf_init(&b, 0);
    int size = 0;
    struct sp_port **esp = get_esp_ports(&size);
    void *cookie = blobmsg_open_array(&b, NULL);
    for(int i = 0; i < size; i++){
        void *cook = blobmsg_open_table(&b, NULL);
        int vid, pid;
        sp_get_port_usb_vid_pid(esp[i], &vid, &pid);
        blobmsg_add_string(&b, "Port", sp_get_port_name(esp[i]));
        blobmsg_add_u32(&b, "VID", vid);
        blobmsg_add_u32(&b, "PID", pid);
        blobmsg_close_table(&b, cook);
        sp_free_port(esp[i]);
    }
    free(esp);
    blobmsg_close_array(&b, cookie);
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    return 0;
}

int switch_on(struct ubus_context *ctx, struct ubus_object *obj,
            struct ubus_request_data *req, const char *method,
            struct blob_attr *msg)
{
    struct blob_attr *tb[_SWITCH_MAX];
    struct blob_buf b = {};
    blob_buf_init(&b, 0);

    blobmsg_parse(switch_policy, _SWITCH_MAX, tb, blob_data(msg), blob_len(msg));

    if(tb[SWITCH_PIN] && tb[SWITCH_PORT]){
        int res = turn_pin(blobmsg_get_string(tb[SWITCH_PORT]), blobmsg_get_u32(tb[SWITCH_PIN]), "on");
        switch (res)
        {
        case 0:
            blobmsg_add_string(&b, "Response", "Pin was turned on");
            break;
        case 1:
            blobmsg_add_string(&b, "Response", "Port is unavailable");
            break;
        case 2:
            blobmsg_add_string(&b, "Response", "Action is not valid");
            break;
        case 3:
            blobmsg_add_string(&b, "Response", "Pin is not valid");
            break;
        default:
            blobmsg_add_string(&b, "Response", "Port did not respond");
            break;
        }
    } else {
        blobmsg_add_string(&b, "Response", "Failed to parse data");
    }
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    return 0;
}

int switch_off(struct ubus_context *ctx, struct ubus_object *obj,
            struct ubus_request_data *req, const char *method,
            struct blob_attr *msg)
{
    struct blob_attr *tb[_SWITCH_MAX];
    struct blob_buf b = {};
    blob_buf_init(&b, 0);

    blobmsg_parse(switch_policy, _SWITCH_MAX, tb, blob_data(msg), blob_len(msg));

    if(tb[SWITCH_PIN] && tb[SWITCH_PORT]){
        int res = turn_pin(blobmsg_get_string(tb[SWITCH_PORT]), blobmsg_get_u32(tb[SWITCH_PIN]), "off");
        switch (res)
        {
        case 0:
            blobmsg_add_string(&b, "Response", "Pin was turned off");
            break;
        case 1:
            blobmsg_add_string(&b, "Response", "Port is unavailable");
            break;
        case 2:
            blobmsg_add_string(&b, "Response", "Action is not valid");
            break;
        case 3:
            blobmsg_add_string(&b, "Response", "Pin is not valid");
            break;
        default:
            blobmsg_add_string(&b, "Response", "Port did not respond");
            break;
        }
    } else {
        blobmsg_add_string(&b, "Response", "Failed to parse data");
    }
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    return 0;
}

int get_data(struct ubus_context *ctx, struct ubus_object *obj,
            struct ubus_request_data *req, const char *method,
            struct blob_attr *msg)
{
    struct blob_attr *tb[_GET_MAX];
    struct blob_buf b = {};
    blob_buf_init(&b, 0);
    blob_buf_init(&b, 0);

    blobmsg_parse(get_policy, _GET_MAX, tb, blob_data(msg), blob_len(msg));

    if(tb[GET_MODEL] && tb[GET_PIN] && tb[GET_PORT] && tb[GET_SENSOR]){
        char *port = blobmsg_get_string(tb[GET_PORT]);
        char *model = blobmsg_get_string(tb[GET_MODEL]);
        char *sensor = blobmsg_get_string(tb[GET_SENSOR]);
        int pin = blobmsg_get_u32(tb[GET_PIN]);

        double hum = 0;
        double temp = 0;
        int res = get_sensor(port, pin, model, sensor, &hum, &temp);

        switch (res)
        {
        case 0:
            blobmsg_add_string(&b, "Response", "DHT data read");
            void *cookie = blobmsg_open_table(&b, "data");
            blobmsg_add_double(&b, "humidity", hum);
            blobmsg_add_double(&b, "temperature", temp);
            blobmsg_close_table(&b, cookie);
            break;
        case 1:
            blobmsg_add_string(&b, "Response", "Port is unavailable");
            break;
        case 2:
            blobmsg_add_string(&b, "Response", "Incorrect model, sensor or pin");
            break;
        default:
            blobmsg_add_string(&b, "Response", "Port did not respond");
            break;
        }
    } else{
        blobmsg_add_string(&b, "Response", "Failed to parse data");
    }
    ubus_send_reply(ctx, req, b.head);
    blob_buf_free(&b);
    return 0;
}

void add_ubus_object(struct ubus_context *ctx)
{
    ubus_add_object(ctx, &esp_object);
}