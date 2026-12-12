idf_component_register(SRCS "main.c"
                       INCLUDE_DIRS "."
                       REQUIRES board_mosaico
                       PRIV_REQUIRES spi_flash esp_psram s31_reset_fix)
