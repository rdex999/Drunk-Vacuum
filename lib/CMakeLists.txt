add_library(lib STATIC
    pwm_manager.cpp
    include/pwm/pwm_manager.hpp
    pwm.cpp
    include/pwm/pwm.hpp
)
target_include_directories(lib PUBLIC include)
target_link_libraries(lib PUBLIC hardware_pwm hardware_clocks)
