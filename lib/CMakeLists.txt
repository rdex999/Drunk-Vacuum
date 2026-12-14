add_library(lib STATIC
    pwm_manager.cpp
    include/dv_lib/pwm_manager.hpp
    pwm.cpp
    include/dv_lib/pwm.hpp
    servo.cpp
    include/dv_lib/servo.hpp
    l298n.cpp
    include/dv_lib/l298n.hpp
)
target_include_directories(lib PUBLIC include)
target_link_libraries(lib PUBLIC pico_stdlib hardware_pwm hardware_clocks)
