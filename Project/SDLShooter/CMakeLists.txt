cmake_minimum_required(VERSION 3.10.0)
project(SDLShooter VERSION 0.1.0 LANGUAGES C CXX)

# 设置 C++ 标准
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED True)
# 设置 UTF-8 编码支持
if(MSVC)
    add_compile_options("$<$<C_COMPILER_ID:MSVC>:/utf-8>")
    add_compile_options("$<$<CXX_COMPILER_ID:MSVC>:/utf-8>")
endif()

# 设置编译选项
# if(MSVC)
#     add_compile_options(/W4)
# else()
#     add_compile_options(-Wall -Wextra -Wpedantic)
# endif()


# 设置编译输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/bin/debug)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}/bin/release)

set(TARGET ${PROJECT_NAME}-${CMAKE_SYSTEM_NAME})



# 查找 SDL2 及相关组件
find_package(SDL2 REQUIRED)
find_package(SDL2_image REQUIRED)
find_package(SDL2_ttf REQUIRED)
find_package(SDL2_mixer REQUIRED)

# 将所有cpp文件添加到源文件列表
set(SOURCES
    "src/main.cpp"
    "src/Game.cpp"
    "src/SceneMain.cpp"
    "src/SceneTitle.cpp"
    "src/Scene.cpp"
    "src/SceneEnd.cpp"
    "src/Object.cpp"
)

if (WIN32)
    list(APPEND SOURCES resources.rc)
endif()

# 添加可执行文件
add_executable(
    ${TARGET}
        ${SOURCES}
)


# 连接库
target_link_libraries(
    ${TARGET}
    PRIVATE
        ${SDL2_LIBRARIES}
        SDL2_image::SDL2_image
        SDL2_ttf::SDL2_ttf
        SDL2_mixer::SDL2_mixer
)
# 不要弹出控制台窗口
if (MSVC)
    target_link_options(${TARGET} PRIVATE "/SUBSYSTEM:WINDOWS")
endif()

# 定义所有需要复制的 DLL
if (MSVC)
    set(SDL_DLLS
        "E:/third_package/SDL2/lib/x64/SDL2.dll"
        "E:/third_package/SDL2_image/lib/x64/SDL2_image.dll"
        "E:/third_package/SDL2_mixer/lib/x64/SDL2_mixer.dll"
        "E:/third_package/SDL2_ttf/lib/x64/SDL2_ttf.dll"
    )

    # 批量复制 - 使用 TARGET 变量
    foreach(dll ${SDL_DLLS})
        add_custom_command(TARGET ${TARGET} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
            "${dll}"
            $<TARGET_FILE_DIR:${TARGET}>
        )
    endforeach()
endif()

# 在 DLL 复制命令后面添加
add_custom_command(TARGET ${TARGET} POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    "${CMAKE_SOURCE_DIR}/assets"
    "$<TARGET_FILE_DIR:${TARGET}>/assets"
)
