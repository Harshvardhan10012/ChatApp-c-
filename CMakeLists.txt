cmake_minimum_required(VERSION 3.15)
project(ChatApp)

set(CMAKE_CXX_STANDARD 17)

# Vcpkg integration
set(VCPKG_ROOT "C:/vcpkg")
set(CMAKE_TOOLCHAIN_FILE "${VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "Vcpkg toolchain file")

find_package(asio CONFIG REQUIRED)
find_package(Boost REQUIRED COMPONENTS random system thread)

include_directories(${Boost_INCLUDE_DIRS})
link_directories(${Boost_LIBRARY_DIRS})

add_executable(chat_server server.cpp)
target_link_libraries(chat_server PRIVATE asio::asio ${Boost_LIBRARIES})

add_executable(chat_client client.cpp)
target_link_libraries(chat_client PRIVATE asio::asio ${Boost_LIBRARIES})
