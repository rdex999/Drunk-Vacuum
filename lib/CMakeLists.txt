add_library(lib STATIC
    pwm_manager.cpp
    include/pwm/pwm_manager.hpp
    pwm.cpp
    include/pwm/pwm.hpp
    servo.cpp
    include/servo/servo.hpp
)
target_include_directories(lib PUBLIC include)
target_link_libraries(lib PUBLIC pico_stdlib hardware_pwm hardware_clocks)
