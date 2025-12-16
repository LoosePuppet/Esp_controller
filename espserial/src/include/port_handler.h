#ifndef __PORT_HANDLER__
#define __PORT_HANDLER__
#define VID 0x10c4
#define PID 0xea60
struct sp_port **get_esp_ports(int *size);
enum sp_return send_data(struct sp_port *port, char msg[], char **buff, int timeout);
int check_port(struct sp_port *port);
#endif