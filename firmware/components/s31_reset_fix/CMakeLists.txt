idf_component_register(SRCS "s31_reset_fix.c"
                       PRIV_REQUIRES esp_system soc esp_hw_support
                       WHOLE_ARCHIVE)

# Reset the peripherals right before each CPU core is reset.
target_link_options(${COMPONENT_LIB} INTERFACE "-Wl,--wrap=esp_cpu_reset")
