#include <Arduino.h>
// #include "bl.h"
// #include "esp_ota_ops.h" 
#include <display.h>

void setup()
{
  // esp_ota_mark_app_valid_cancel_rollback();
  // bl_init();
  display_init();
  display_reset();
}

void loop()
{
  // bl_process();
}
