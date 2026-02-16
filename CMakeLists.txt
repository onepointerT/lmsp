
cmake_minimum_required( VERSION 3.15 )

project( lmsp LANGUAGES CXX )

set( LIBLMSP_STABLE_VERSION 0 )
set( LIBLMSP_RELEASE 0 )
set( LIBLMSP_PATCH_VERSION 1 )
set( LIBLMSP_VERSION "${LIBLMSP_STABLE_VERSION}.${LIBLMSP_RELEASE}.${LIBLMSP_PATCH_VERSION}" )

set( LIBLMSP_SRC_DIR ${CMAKE_CURRENT_SOURCE_DIR}/src )
set ( PROJECT_NAME "${CMAKE_PROJECT_NAME}" )
set ( PROJECT_VERSION "${LIBLMSP_VERSION}" )
set ( PROJECT_DESCRIPTION "The Developer's choice for cross-language supporting libraries." )

set ( CMAKE_CXX_STANDARD 23 )


if( LMSP_DESTDIR )
else()
	set( LMSP_DESTDIR "${CMAKE_INSTALL_PREFIX}" )
endif()

add_subdirectory( ${CMAKE_CURRENT_SOURCE_DIR}/lib/ )

include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/src )
file ( GLOB LIBLMSP_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp )
add_library( lmsplib STATIC ${LIBLMSP_SOURCE} )
target_link_libraries( lmsplib dale logcpp )

include_directories( ${CMAKE_CURRENT_SOURCE_DIR}/src/bin )
file ( GLOB LMSPBIN_SOURCE ${CMAKE_CURRENT_SOURCE_DIR}/src/bin/*.cpp )
add_executable( lmsp ${LMSPBIN_SOURCE} )
target_link_libraries( lmsp lmsplib cmdlinecpp )

if( LMSP_HEADER_INSTALL_DIR )
else()
	set( LMSP_HEADER_INSTALL_DIR ${LMSP_DESTDIR}/include/LIBLMSP )
endif()

if ( LMSP_LIB_INSTALL_DIR )
else()
	set ( LMSP_LIB_INSTALL_DIR ${LMSP_DESTDIR}/lib )
endif()

if( LMSP_INSTALL_LIBS )
	install(TARGETS lmsplib DESTINATION ${LMSP_LIB_INSTALL_DIR} )
	install(FILES ${LIBLMSP_HEADERS} DESTINATION ${LMSP_HEADER_INSTALL_DIR} )
	install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/cmake/FindPrelude.cmake DESTINATION "${LMSP_LIB_INSTALL_DIR}/cmake/FindPrelude.cmake" )
	configure_file(${CMAKE_CURRENT_SOURCE_DIR}/cmake/lmsp.cmake.in ${CMAKE_CURRENT_BINARY_DIR}/cmake/lmsp.cmake @ONLY)
	install(FILES ${CMAKE_CURRENT_BINARY_DIR}/cmake/lmsp.cmake DESTINATION "${LMSP_LIB_INSTALL_DIR}/cmake" )
endif()


if( UNIX AND ENABLE_DOC_LMSP )
	find_package(Doxygen)
	if(DOXYGEN_FOUND)
		message("-- Enabled doc_LMSP target for make")
		configure_file(${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile @ONLY)
		add_custom_target(doc_LMSP ${DOXYGEN_EXECUTABLE} ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR} COMMENT "Generating documentation with Doxygen")
	endif()
endif()
