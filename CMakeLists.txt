cmake_minimum_required(VERSION 4.3)
project(BIngeTracker)

set(CMAKE_CXX_STANDARD 20)

# ---- зависимость nlohmann/json (скачивается при configure) ----
include(FetchContent)
FetchContent_Declare(
    nlohmann_json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.11.3
)
FetchContent_MakeAvailable(nlohmann_json)

add_executable(BIngeTracker main.cpp
        show.h
        tracker.h
        ui.h
        tracker.cpp
        storage.h
        storage.cpp)

target_link_libraries(BIngeTracker PRIVATE nlohmann_json::nlohmann_json)
