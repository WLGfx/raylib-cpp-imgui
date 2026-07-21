# Install script for directory: /home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include

# Set the install prefix
if(NOT DEFINED CMAKE_INSTALL_PREFIX)
  set(CMAKE_INSTALL_PREFIX "/usr/local")
endif()
string(REGEX REPLACE "/$" "" CMAKE_INSTALL_PREFIX "${CMAKE_INSTALL_PREFIX}")

# Set the install configuration name.
if(NOT DEFINED CMAKE_INSTALL_CONFIG_NAME)
  if(BUILD_TYPE)
    string(REGEX REPLACE "^[^A-Za-z0-9_]+" ""
           CMAKE_INSTALL_CONFIG_NAME "${BUILD_TYPE}")
  else()
    set(CMAKE_INSTALL_CONFIG_NAME "Debug")
  endif()
  message(STATUS "Install configuration: \"${CMAKE_INSTALL_CONFIG_NAME}\"")
endif()

# Set the component getting installed.
if(NOT CMAKE_INSTALL_COMPONENT)
  if(COMPONENT)
    message(STATUS "Install component: \"${COMPONENT}\"")
    set(CMAKE_INSTALL_COMPONENT "${COMPONENT}")
  else()
    set(CMAKE_INSTALL_COMPONENT)
  endif()
endif()

# Install shared libraries without execute permission?
if(NOT DEFINED CMAKE_INSTALL_SO_NO_EXE)
  set(CMAKE_INSTALL_SO_NO_EXE "0")
endif()

# Is this installation the result of a crosscompile?
if(NOT DEFINED CMAKE_CROSSCOMPILING)
  set(CMAKE_CROSSCOMPILING "FALSE")
endif()

# Set path to fallback-tool for dependency-resolution.
if(NOT DEFINED CMAKE_OBJDUMP)
  set(CMAKE_OBJDUMP "/usr/bin/llvm-objdump")
endif()

if(CMAKE_INSTALL_COMPONENT STREQUAL "Unspecified" OR NOT CMAKE_INSTALL_COMPONENT)
  file(INSTALL DESTINATION "${CMAKE_INSTALL_PREFIX}/include" TYPE FILE FILES
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/AudioDevice.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/AudioStream.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/AutomationEventList.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/BoundingBox.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Camera2D.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Camera3D.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Color.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/FileData.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/FileText.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Font.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Functions.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Gamepad.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Image.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Keyboard.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Material.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Matrix.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Mesh.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/MeshUnmanaged.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Model.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/ModelAnimation.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Mouse.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Music.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Quaternion.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Ray.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/RayCollision.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/RaylibException.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/raylib-cpp-utils.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/raylib-cpp.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/raylib.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/raymath.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Rectangle.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/RenderTexture.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/ShaderUnmanaged.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Shader.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Sound.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Text.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Texture.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/TextureUnmanaged.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Touch.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Vector2.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Vector3.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Vector4.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/VrStereoConfig.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Wave.hpp"
    "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/extra/raylib-cpp/include/Window.hpp"
    )
endif()

string(REPLACE ";" "\n" CMAKE_INSTALL_MANIFEST_CONTENT
       "${CMAKE_INSTALL_MANIFEST_FILES}")
if(CMAKE_INSTALL_LOCAL_ONLY)
  file(WRITE "/home/wlgfx/MEGA/WLGfx-2026/vs/raylib-cpp-imgui/build/extra/raylib-cpp/include/install_local_manifest.txt"
     "${CMAKE_INSTALL_MANIFEST_CONTENT}")
endif()
