cmake_minimum_required(VERSION 3.14)
project(SkillSphere VERSION 1.0.0 LANGUAGES CXX C)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Enable multi-processor compilation on MSVC and standard warning flags
if(MSVC)
    add_compile_options(/MP /W3 /D_CRT_SECURE_NO_WARNINGS /D_WIN32_WINNT=0x0601)
else()
    add_compile_options(-Wall -Wextra -pedantic -Wno-unused-parameter)
endif()

include(FetchContent)

# 1. Fetch Standalone ASIO (required by Crow v1.2+)
message(STATUS "Fetching standalone ASIO via FetchContent...")
FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG        asio-1-30-2
)
FetchContent_GetProperties(asio)
if(NOT asio_POPULATED)
    FetchContent_Populate(asio)
endif()
set(ASIO_INCLUDE_DIR "${asio_SOURCE_DIR}/asio/include" CACHE PATH "ASIO include dir" FORCE)

# 2. Fetch Crow micro web framework (header-only C++ HTTP server)
message(STATUS "Fetching Crow web framework via FetchContent...")
set(CROW_BUILD_EXAMPLES OFF CACHE BOOL "Build Crow examples" FORCE)
set(CROW_BUILD_TESTS OFF CACHE BOOL "Build Crow tests" FORCE)
FetchContent_Declare(
    Crow
    GIT_REPOSITORY https://github.com/CrowCpp/Crow.git
    GIT_TAG        v1.2.0
)
FetchContent_MakeAvailable(Crow)

# 2. Setup SQLite Amalgamation (check local vendor path first, fallback to FetchContent)
if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/vendor/sqlite/sqlite3.c")
    message(STATUS "Using bundled SQLite amalgamation from vendor/sqlite...")
    add_library(sqlite3 STATIC vendor/sqlite/sqlite3.c)
    target_include_directories(sqlite3 PUBLIC vendor/sqlite)
else()
    message(STATUS "Fetching SQLite amalgamation via FetchContent...")
    FetchContent_Declare(
        sqlite_amalgamation
        GIT_REPOSITORY https://github.com/azadkuh/sqlite-amalgamation.git
        GIT_TAG        master
    )
    FetchContent_GetProperties(sqlite_amalgamation)
    if(NOT sqlite_amalgamation_POPULATED)
        FetchContent_Populate(sqlite_amalgamation)
    endif()
    add_library(sqlite3 STATIC "${sqlite_amalgamation_SOURCE_DIR}/sqlite3.c")
    target_include_directories(sqlite3 PUBLIC "${sqlite_amalgamation_SOURCE_DIR}")
endif()

if(CMAKE_DL_LIBS)
    target_link_libraries(sqlite3 PRIVATE ${CMAKE_DL_LIBS})
endif()
if(UNIX AND NOT APPLE)
    target_link_libraries(sqlite3 PRIVATE pthread)
endif()

# 3. Include Directories
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# 4. Define Server Executable Sources
file(GLOB_RECURSE SOURCES "src/*.cpp")
add_executable(skillsphere_server ${SOURCES})

# 5. Link Dependencies
target_link_libraries(skillsphere_server PRIVATE sqlite3 Crow::Crow)

if(WIN32)
    target_link_libraries(skillsphere_server PRIVATE ws2_32 wsock32)
elseif(UNIX AND NOT APPLE)
    target_link_libraries(skillsphere_server PRIVATE pthread)
endif()

# 6. Post-build asset copying and signing
add_custom_command(TARGET skillsphere_server POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/../frontend"
        "$<TARGET_FILE_DIR:skillsphere_server>/frontend"
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        "${CMAKE_CURRENT_SOURCE_DIR}/../db"
        "$<TARGET_FILE_DIR:skillsphere_server>/db"
    COMMAND powershell.exe -NoProfile -ExecutionPolicy Bypass -Command "$$c = Get-ChildItem -Path Cert:\\CurrentUser\\My | Where-Object { $$_.Thumbprint -eq 'D02018FE8FD0108015BC3108A6416AA62E367934' }; if ($$c) { Set-AuthenticodeSignature -FilePath '$<TARGET_FILE:skillsphere_server>' -Certificate $$c }"
    COMMENT "Copying assets and signing binary with verified certificate..."
)
