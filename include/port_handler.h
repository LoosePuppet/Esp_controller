#ifndef __PORT_HANDLER__
#define __PORT_HANDLER__
#define VID 0x10c4
#define PID 0xea60
struct sp_port **get_esp_ports(int *size);
int turn_pin(char *port, int pin, char *mode);
int get_sensor(char *port, int pin, char *model, char *sensor, double *hum, double *temp);
#endif