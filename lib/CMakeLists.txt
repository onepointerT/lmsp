
# Build cacao
include_directories( cacao/cpp )
add_subdirectory( cacao )

# Build cmdlinecpp
#include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/cmlinecpp/lib/libjsoncpp/include )
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/cmdlinecpp/include )
add_subdirectory( cmdlinecpp )

# Build dale
## Configure config file

set (Dale_VERSION_MAJOR 0)
set (Dale_VERSION_MINOR 3)
set (Dale_VERSION         "${Dale_VERSION_MAJOR}.${Dale_VERSION_MINOR}")
set (DALE_INCLUDE_PATH    "${CMAKE_INSTALL_PREFIX}/include/dale")
set (DALE_LIBRARY_PATH    "${CMAKE_INSTALL_PREFIX}/lib/dale")
set (DALE_MODULE_PATH     "${CMAKE_INSTALL_PREFIX}/lib/dale")
set (SYSTEM               "${CMAKE_SYSTEM}")
set (SYSTEM_NAME          "${CMAKE_SYSTEM_NAME}")
set (SYSTEM_PROCESSOR     "${CMAKE_SYSTEM_PROCESSOR}")
set (SIZEOF_DATA_PTR      "${CMAKE_CXX_SIZEOF_DATA_PTR}")
set (D_LLVM_VERSION       "${D_LLVM_VERSION}")
set (D_LLVM_VERSION_MAJOR "${D_LLVM_VERSION_MAJOR}")
set (D_LLVM_VERSION_MINOR "${D_LLVM_VERSION_MINOR}")
set (D_LLVM_VERSION_ORD   "${D_LLVM_VERSION_MAJOR}${D_LLVM_VERSION_MINOR}")
set (LLVM_BIN_DIR         "${LLVM_BIN_DIR}")

configure_file("dale/src/dale/Config.h.in"
               "dale/src/dale/Config.h")

## Include definitions
include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/dale/src
                        ${CMAKE_CURRENT_SOURCE_DIR}/dale/src/dale
                        ${CMAKE_CURRENT_SOURCE_DIR}/dale/src/ )
## Build project
file ( GLOB_RECURSE LIBDALE_SOURCES ${CMAKE_CURRENT_SOURCE_DIR}/dale/src/dale/*/ *.cpp )
add_library( dale ${LIBDALE_SOURCES} )

# Include logcpp
include_directories( cmdlinecpp/lib/liblogcpp/include )