zephyr_library()
zephyr_library_sources_ifdef(CONFIG_BLINK_LED custom_blink_led.c)

zephyr_include_directories(
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)