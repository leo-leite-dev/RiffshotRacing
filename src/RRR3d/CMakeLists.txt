project(RRR3d)

add_definitions(-DNOMINMAX) # Use std::max()/std::min()

# One shell per platform, and they are alternatives rather than layers: the
# SDL3 one does not translate events into MSG structs, because MainWndProc only
# ever existed to undo Win32 delivering input as messages.
if (MSVC)
    set(SRC_FILES
        "RRR3d.cpp"
        "stdafx.cpp"
        "stdafx.h"
    )
else()
    set(SRC_FILES
        "sdl_shell.cpp"
        "stdafx.cpp"
        "stdafx.h"
    )
endif()

add_executable(${PROJECT_NAME} WIN32 ${SRC_FILES})

set(VEHICLE_SHOP_UI_ASSET_DIR "${CMAKE_SOURCE_DIR}/assets/ui/vehicle-shop")
set(VEHICLE_SHOP_UI_RUNTIME_DIR "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Data/GUI/RiffshotShop")
set(VEHICLE_PERFORMANCE_UI_ASSET_DIR "${VEHICLE_SHOP_UI_ASSET_DIR}/performance")
set(VEHICLE_PERFORMANCE_UI_RUNTIME_DIR "${VEHICLE_SHOP_UI_RUNTIME_DIR}/Performance")
set(VEHICLE_SHOP_TOP_ASSET_DIR "${VEHICLE_SHOP_UI_ASSET_DIR}/top")
set(VEHICLE_SHOP_TOP_RUNTIME_DIR "${VEHICLE_SHOP_UI_RUNTIME_DIR}/Top")
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory "${VEHICLE_SHOP_UI_RUNTIME_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${VEHICLE_SHOP_UI_ASSET_DIR}/vehicle_shop_bottom_card.png"
        "${VEHICLE_SHOP_UI_ASSET_DIR}/vehicle_shop_bordeaux_final_top_hud.png"
        "${VEHICLE_SHOP_UI_ASSET_DIR}/vehicle_shop_buy_overlay.png"
        "${VEHICLE_SHOP_UI_RUNTIME_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${VEHICLE_PERFORMANCE_UI_ASSET_DIR}"
        "${VEHICLE_PERFORMANCE_UI_RUNTIME_DIR}"
    COMMAND ${CMAKE_COMMAND} -E make_directory "${VEHICLE_SHOP_TOP_RUNTIME_DIR}"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${VEHICLE_SHOP_TOP_ASSET_DIR}"
        "${VEHICLE_SHOP_TOP_RUNTIME_DIR}"
    VERBATIM
)

# Riffshot vehicle runtime assets
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${VEHICLE_SHOP_UI_ASSET_DIR}/color-selector"
        "${VEHICLE_SHOP_UI_RUNTIME_DIR}/ColorSelector"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets/runtime/axel/Data"
        "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Data"
    VERBATIM
)

target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_SOURCE_DIR}/src/LexStd/header
    ${CMAKE_SOURCE_DIR}/src/MathLib/header
    ${CMAKE_SOURCE_DIR}/src/Rock3dGame/include
)

target_link_libraries(${PROJECT_NAME} PRIVATE
    LexStd
    MathLib
    Rock3dGame
)

if (MSVC)
    # Riffshot vehicle runtime assets
add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${VEHICLE_SHOP_UI_ASSET_DIR}/color-selector"
        "${VEHICLE_SHOP_UI_RUNTIME_DIR}/ColorSelector"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_SOURCE_DIR}/assets/runtime/axel/Data"
        "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}/Data"
    VERBATIM
)

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/extern/directx/include
    )
    target_link_libraries(${PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/extern/directx/lib${LIBSUFFIX}/d3dx9.lib
    )
else()
    find_package(PkgConfig REQUIRED)
    pkg_check_modules(SDL3 REQUIRED IMPORTED_TARGET sdl3)

    target_link_libraries(${PROJECT_NAME} PRIVATE PkgConfig::SDL3)
    if (LINUX)
        add_dependencies(${PROJECT_NAME} dxvk)
        target_link_libraries(${PROJECT_NAME} PRIVATE ${DIRECTX_LIBS})
    endif()
endif()

# Retina drawables need NSHighResolutionCapable; see cmake/utils.cmake.
# Guarded because this target does not exist when its dependencies are absent.
if (TARGET ${PROJECT_NAME})
    rrr3d_high_dpi(${PROJECT_NAME})
endif()
