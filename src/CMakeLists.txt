add_executable(drunk_vacuum main.cpp
        gpio.hpp
        isr_manager.cpp
        isr_manager.hpp
)
pico_add_extra_outputs(drunk_vacuum)
target_link_libraries(drunk_vacuum PRIVATE lib pico_stdlib pico_cyw43_arch_none)