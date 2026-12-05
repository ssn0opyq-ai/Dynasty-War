cmake_minimum_required(VERSION 3.20)

project(SFMLTest)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

# =========================
# SFML 2.6.2
# =========================

FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.2
)

FetchContent_MakeAvailable(SFML)

set(SFML_DIR
    "${CMAKE_BINARY_DIR}/_deps/sfml-build"
    CACHE PATH "" FORCE
)

# =========================
# JSON
# =========================

FetchContent_Declare(
    json
    GIT_REPOSITORY https://github.com/nlohmann/json.git
    GIT_TAG v3.12.0
)

FetchContent_MakeAvailable(json)

# =========================
# ImGui
# =========================

FetchContent_Declare(
    imgui
    GIT_REPOSITORY https://github.com/ocornut/imgui.git
    GIT_TAG v1.90.9
)

FetchContent_MakeAvailable(imgui)

set(IMGUI_DIR
    "${imgui_SOURCE_DIR}"
    CACHE PATH "" FORCE
)

set(IMGUI_SFML_FIND_SFML OFF CACHE BOOL "" FORCE)

# =========================
# ImGui-SFML
# =========================

FetchContent_Declare(
    imgui_sfml
    GIT_REPOSITORY https://github.com/SFML/imgui-sfml.git
    GIT_TAG v2.6
)

FetchContent_MakeAvailable(imgui_sfml)

# =========================
# Native File Dialog Extended
# =========================

FetchContent_Declare(
    nativefiledialog_extended
    GIT_REPOSITORY https://github.com/btzy/nativefiledialog-extended.git
    GIT_TAG master
)

FetchContent_MakeAvailable(nativefiledialog_extended)

# =========================
# SPDLOG
# =========================

FetchContent_Declare(
    spdlog
    GIT_REPOSITORY https://github.com/gabime/spdlog.git
    GIT_TAG v1.15.3
)

FetchContent_MakeAvailable(spdlog)

# =========================
# Executable
# =========================

add_executable(SFMLTest
    src/main.cpp
 
 "src/ConfigLoader.h"
 "src/ConfigLoader.cpp"
 "src/ui/UI.h" "src/ui/UI.cpp"
 "src/ui/UIRenderer.h"
 "src/ui/UIRenderer.cpp"
 "src/parsers/ImGuiFlagParser.cpp"
 "src/ui/UILayoutManager.h"
 "src/ui/UILayoutManager.cpp"
 "src/core/DataManager.h"
 "src/core/DataManager.cpp"
 "src/ui/UIElement.h" 
 "src/ui/UIElement.cpp" 
 "src/ui/elements/UIWindow.h" 
 "src/ui/elements/UIWindow.cpp"
 "src/ui/elements/UIButton.h"
 "src/ui/elements/UIButton.cpp" 
 "src/ui/elements/UIPopUp.h" 
 "src/ui/elements/UIPopUp.cpp" 
 "src/core/IDManager.h"
 "src/core/IDManager.cpp"
 "src/core/ConfigManager.h"
 "src/core/ConfigManager.cpp"
 "src/core/StateManager.h"
 "src/core/StateManager.cpp"
 "src/ui/UIDataManager.h"
 "src/ui/UIDataManager.cpp" 
 "src/ui/UIElementParser.h" 
 "src/ui/UIElementParser.cpp" 
 "src/ui/UIElementFactory.h"
 "src/ui/UIElementFactory.cpp"
 "src/core/ConfigNavigator.h"
 "src/core/ConfigNavigator.cpp"
 "src/ui/UILogic.h" 
 "src/ui/UILogic.cpp" 
 "src/core/input/BindManager.h"
 "src/core/input/BindManager.cpp"
  "src/core/input/InputManager.h" 
  "src/core/input/InputManager.cpp" 
  "src/core/input/BindEvaluator.h"
  "src/core/input/BindEvaluator.cpp" 
  "src/command system/CommandRegistry.cpp"
  "src/command system/CommandRegistry.h"
 "src/command system/CommandExecutor.h" 
 "src/command system/CommandExecutor.cpp"
 "src/command system/api/APIWrapper.h"
 "src/command system/api/APIWrapper.cpp"
 "src/command system/api/CoreAPI.h"
 "src/command system/api/CoreAPI.cpp"
 "src/command system/api/API.h"
 "src/application/ApplicationContext.h"
 "src/command system/CommandQueue.h"
 "src/command system/CommandQueue.cpp"
"src/command system/api/DataAPI.h"
"src/command system/api/DataAPI.cpp"
"src/command system/api/UIAPI.h"
"src/command system/api/UIAPI.cpp"
 "src/application/Application.h"
 "src/application/Application.cpp"
 "src/ui/elements/UIInput.h"
 "src/ui/elements/UIInput.cpp"
 "src/ui/elements/UIText.h"
 "src/ui/elements/UIText.cpp"
"src/core/ConsoleSink.h"
"src/core/ConsoleBuffer.h"
"src/core/ConsoleBuffer.cpp"
"src/core/input/InputManager.h"
"src/core/input/InputManager.cpp"
"src/core/input/InputManager.cpp"
"src/ui/UIElementIndex.h"
"src/ui/UIElementIndex.cpp"
)

target_include_directories(SFMLTest PRIVATE
    ${imgui_SOURCE_DIR}
)

# =========================
# Libraries
# =========================

target_link_libraries(SFMLTest PRIVATE
    sfml-graphics
    sfml-window
    sfml-system
    nlohmann_json::nlohmann_json
    ImGui-SFML::ImGui-SFML
    spdlog::spdlog
    nfd
)

# =========================
# DLL copy (Windows)
# =========================

if(WIN32)
    add_custom_command(TARGET SFMLTest POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            $<TARGET_FILE:sfml-graphics>
            $<TARGET_FILE:sfml-window>
            $<TARGET_FILE:sfml-system>
            $<TARGET_FILE:ImGui-SFML>
            $<TARGET_FILE:spdlog>
            $<TARGET_FILE:nfd>
            $<TARGET_FILE_DIR:SFMLTest>
    )
endif()
