#ifndef APP_HTTPD_H
#define APP_HTTPD_H

#include "Arduino.h"
#include "esp_http_server.h"
extern httpd_handle_t stream_httpd;

// Function declarations
void startCameraServer();
void robot_setup();
void robot_stop();
void robot_fwd();
void robot_back();
void robot_left();
void robot_right();
esp_err_t toggle_handler(httpd_req_t *req);

#endif
