cmake_minimum_required(VERSION 3.22.1)
project(faust_engine LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Oboe (Apache-2.0) vendored from the Faust 2.95.5 install
# (share/faust/android/app/oboe); license texts in oboe/LICENSE and oboe/NOTICE.
add_subdirectory(oboe)

add_library(faust_engine SHARED
    faust_engine.cpp
    voice_ble_bar.cpp
    voice_membrane.cpp
    voice_classic.cpp
    voice_wifi_additive.cpp
    voice_cell_pulsar.cpp
)

target_include_directories(faust_engine PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/oboe/include
)

target_compile_options(faust_engine PRIVATE -O2 -fno-rtti -Wall -Wextra)
target_link_libraries(faust_engine PRIVATE oboe android log)
