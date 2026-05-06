file(GLOB_RECURSE srcs "main.c" "nimBLE/nimBLE.c" "nimBLE/src/*.c")

idf_component_register(SRCS "${srcs}"
                       REQUIRES bt car_lib driver nvs_flash esp_driver_gpio
                       INCLUDE_DIRS "./nimBLE/include" "./nimBLE")