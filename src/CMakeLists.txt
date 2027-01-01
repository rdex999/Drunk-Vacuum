add_executable(drunk_vacuum main.cpp
        gpio.hpp
        isr_manager.cpp
        isr_manager.hpp
        interface.cpp
        interface.hpp
        global_state.cpp
        global_state.hpp
        scanner.cpp
        scanner.hpp
        navigator.cpp
        navigator.hpp
        dimensions.hpp
        drive.cpp
        drive.hpp
        specifications.hpp
        vector.cpp
        vector.hpp
        math.cpp
        math.hpp
        angle.cpp
        angle.hpp
)
pico_add_extra_outputs(drunk_vacuum)
target_link_libraries(drunk_vacuum PRIVATE lib pico_stdlib)