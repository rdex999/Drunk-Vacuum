add_library(lib STATIC
    pwm_manager.cpp
    include/dv_lib/pwm_manager.hpp
    pwm.cpp
    include/dv_lib/pwm.hpp
    servo.cpp
    include/dv_lib/servo.hpp
    l29b.cpp
    include/dv_lib/l29b.hpp
    encoded_motor.cpp
    include/dv_lib/encoded_motor.hpp
    hc_sr04.cpp
    include/dv_lib/hc_sr04.hpp
    include/dv_lib/types.hpp
    cinderson_vacuum.cpp
    include/dv_lib/cinderson_vacuum.hpp
    button.cpp
    include/dv_lib/button.hpp
    include/dv_lib/error.hpp
    error.cpp
)
target_include_directories(lib PUBLIC include)
target_link_libraries(lib PUBLIC pico_stdlib pico_cyw43_arch_none hardware_pwm hardware_clocks hardware_pio hardware_timer)
pico_generate_pio_header(lib ${CMAKE_CURRENT_LIST_DIR}/quadrature_encoder.pio)