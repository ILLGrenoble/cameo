cmake_minimum_required(VERSION 3.20.0)

project(cameo-api-cpp
  VERSION 4.0.0
  LANGUAGES CXX
  HOMEPAGE_URL "https://code.ill.fr/cameo/cameo"
  )

include(GNUInstallDirs)
include(CMakePackageConfigHelpers)
include(FetchContent)

# Name of the target library
set(LIBNAME ${PROJECT_NAME})
set(NAMESPACE Cameo)
set(INSTALL_INCLUDEDIR ${CMAKE_INSTALL_INCLUDEDIR}/cameo/api)
set(ConfigPackageLocation ${CMAKE_INSTALL_DATADIR}/cmake/${PROJECT_NAME})
set(component_runtime CAMEO_API_CPP_RUNTIME)
set(component_development CAMEO_API_CPP_DEVELOPMENT)

# Options
option(CAMEO_API_CPP_TESTS "Compiling the unit test programs" OFF)
option(BUILD_SHARED_LIBS "Compiling shared or static library version of the api" ON)

if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE "Release") # set Release by default
endif()
message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")

# Fix the RPATH for the linker
if(NOT APPLE)
  set(CMAKE_INSTALL_RPATH $ORIGIN)
endif()

# Export all the symbols on windows
#set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)

#------------------------------------------------------------
# Dependencies
#------------------------------------------------------------

list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR}/../cmake)
include(AddZeroMQLibrary)
add_zeromq_library()

find_package(Threads REQUIRED)
find_package(RapidJSON 1.1.0 QUIET)
if(NOT RapidJSON_FOUND)
  message(STATUS "Using Rapidjson from GIT repository")
  list(APPEND CMAKE_MODULE_PATH ${CMAKE_CURRENT_SOURCE_DIR})
  FetchContent_Declare(RapidJSON
	GIT_REPOSITORY https://github.com/Tencent/rapidjson.git
	GIT_TAG v1.1.0
	GIT_SHALLOW True
	)
  FetchContent_GetProperties(RapidJSON)
  FetchContent_Populate(RapidJSON)

  set(RapidJSON_ROOT ${rapidjson_SOURCE_DIR})
  find_package(RapidJSON REQUIRED)
endif()


#------------------------------------------------------------
# Library
#------------------------------------------------------------

file(GLOB_RECURSE CAMEO_SOURCE_FILES "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")
configure_file(include/cameo.h.in ${INSTALL_INCLUDEDIR}/cameo.h )




#add_library(${LIBNAME}-obj OBJECT ${CAMEO_SOURCE_FILES})
#target_link_libraries(${LIBNAME}-obj PUBLIC Threads::Threads) # for some reason this is not propagated to ${LIBNAME}
#target_link_libraries(${LIBNAME}-obj PRIVATE libzmq) # libzmq-static is not a portable interface (not well defined)
#
#target_include_directories(${LIBNAME}-obj
#  PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src/ # all the private headers
#  PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
#  PUBLIC $<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>  # here's the version
#  PUBLIC $<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>
#  )
#target_include_directories(${LIBNAME}-obj
#  SYSTEM PRIVATE ${cppzmq_INCLUDE_DIR}
#  SYSTEM PRIVATE ${RapidJSON_INCLUDE_DIRS}/
#)
#target_compile_features(${LIBNAME}-obj PUBLIC cxx_std_17)
#
#set_target_properties(${LIBNAME}-obj PROPERTIES
#  COMPILE_DEFINITIONS "DLL_EXPORT"
#  SOVERSION ${PROJECT_VERSION_MAJOR}
#  VERSION ${PROJECT_VERSION}
#  POSITION_INDEPENDENT_CODE 1 # this is needed for static compilation for cameo-api-python
#  )
#
#add_library(${LIBNAME} $<TARGET_OBJECTS:${LIBNAME}-obj>)
#
#add_library(${NAMESPACE}::${LIBNAME} ALIAS ${LIBNAME})
#add_library(${NAMESPACE}::${LIBNAME}-obj ALIAS ${LIBNAME}-obj)
#
#target_include_directories(${LIBNAME}
#  SYSTEM PRIVATE ${RapidJSON_INCLUDE_DIRS}/
#  )
#
#get_target_property(obj_INTERFACE_LINK_LIBRARIES ${LIBNAME}-obj INTERFACE_LINK_LIBRARIES)
#get_target_property(obj_INTERFACE_COMPILE_FEATURES ${LIBNAME}-obj INTERFACE_COMPILE_FEATURES)
#get_target_property(obj_INTERFACE_INCLUDE_DIRECTORIES ${LIBNAME}-obj INTERFACE_INCLUDE_DIRECTORIES)
#
## Inherit link libraries from obj
#target_link_libraries(${LIBNAME} PUBLIC "${obj_INTERFACE_LINK_LIBRARIES}")
#
#set_target_properties(${LIBNAME} PROPERTIES
#  COMPILE_DEFINITIONS "DLL_EXPORT"
#  SOVERSION ${PROJECT_VERSION_MAJOR}
#  VERSION ${PROJECT_VERSION}
#  POSITION_INDEPENDENT_CODE 1 # this is needed for static compilation for cameo-api-python
#  INTERFACE_COMPILE_FEATURES ${obj_INTERFACE_COMPILE_FEATURES}
#  INTERFACE_INCLUDE_DIRECTORIES "${obj_INTERFACE_INCLUDE_DIRECTORIES}"
#  )



#configure_file(
#  "${CMAKE_CURRENT_SOURCE_DIR}/include/cameo.h.in"
#  "${CMAKE_CURRENT_BINARY_DIR}/include/cameo.h"
#  @ONLY
#)

add_library(${LIBNAME}
  # list .cpp files explicitly here
  ${CAMEO_SOURCE_FILES}
)
add_library(${NAMESPACE}::${LIBNAME} ALIAS ${LIBNAME})

target_link_libraries(${LIBNAME}
  PUBLIC Threads::Threads
  PRIVATE libzmq
)

target_include_directories(${LIBNAME}
  PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/src"
  PUBLIC
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>"
    "$<BUILD_INTERFACE:${CMAKE_CURRENT_BINARY_DIR}/include>"
    "$<INSTALL_INTERFACE:${CMAKE_INSTALL_INCLUDEDIR}>"
)
target_include_directories(${LIBNAME} SYSTEM PRIVATE
  "${cppzmq_INCLUDE_DIR}"
  "${RapidJSON_INCLUDE_DIRS}"
)

target_compile_features(${LIBNAME} PUBLIC cxx_std_17)

# Define DLL_EXPORT only when building a shared library on Windows
target_compile_definitions(${LIBNAME}
  PRIVATE $<$<AND:$<BOOL:${WIN32}>,$<STREQUAL:$<TARGET_PROPERTY:${LIBNAME},TYPE>,SHARED_LIBRARY>>:DLL_EXPORT>
)

if(NOT BUILD_SHARED_LIBS)
  target_compile_definitions(${LIBNAME} PRIVATE CAMEO_STATIC)
endif()

set_target_properties(${LIBNAME} PROPERTIES
  SOVERSION "${PROJECT_VERSION_MAJOR}"
  VERSION "${PROJECT_VERSION}"
  POSITION_INDEPENDENT_CODE ON
)


#------------------------------------------------------------

include(GenerateExportHeader)
generate_export_header(${LIBNAME}
    EXPORT_MACRO_NAME ${LIBNAME}_EXPORT
    EXPORT_FILE_NAME ${CMAKE_CURRENT_BINARY_DIR}/${INSTALL_INCLUDEDIR}/export.h
)

#------------------------------------------------------------
# Install
#------------------------------------------------------------

install(FILES ${CMAKE_CURRENT_SOURCE_DIR}/copyright
  DESTINATION ${CMAKE_INSTALL_DOCDIR}/
  COMPONENT ${component_runtime}
  )


#------------------------------------------------------------
# Library version
#------------------------------------------------------------

write_basic_package_version_file(${PROJECT_NAME}-config-version.cmake
  COMPATIBILITY SameMajorVersion
  VERSION ${PROJECT_VERSION}
  )
write_basic_package_version_file(${PROJECT_NAME}-static-config-version.cmake
  COMPATIBILITY SameMajorVersion
  VERSION ${PROJECT_VERSION}
  )

install(TARGETS ${LIBNAME} 
  EXPORT cameoTargets
  RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR} # windows
    COMPONENT ${component_runtime}
  LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}/ # dynamic
    COMPONENT ${component_runtime}
    NAMELINK_COMPONENT ${component_development} #from CMake 3.12
  ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}/ # static
    COMPONENT ${component_development}
  PUBLIC_HEADER  DESTINATION ${INSTALL_INCLUDEDIR}
    COMPONENT ${component_development}
#  INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  )

# this is to install the headers
install(DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/include/ # don't forget the trailing /
  DESTINATION ${INSTALL_INCLUDEDIR}
  COMPONENT ${component_development}
  FILES_MATCHING  PATTERN *.h
  )
# this is to install the version header that is generated by cmake
install(DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/include/ # don't forget the trailing /
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
  COMPONENT ${component_development}
  FILES_MATCHING  PATTERN *.h
  )

export(EXPORT cameoTargets
  #   FILE ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-${type}-targets.cmake
  FILE ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-targets.cmake
  NAMESPACE ${NAMESPACE}::
  )
configure_package_config_file(cmake/${PROJECT_NAME}-config.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-config.cmake
  INSTALL_DESTINATION  ${ConfigPackageLocation}
  )
configure_file(cmake/${PROJECT_NAME}-static-config.cmake.in
  ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-static-config.cmake
  COPYONLY
  )


install(EXPORT cameoTargets
  FILE ${PROJECT_NAME}-targets.cmake
#  FILE ${PROJECT_NAME}Config.cmake #${PROJECT_NAME}Targets.cmake
  NAMESPACE ${NAMESPACE}::
  DESTINATION ${ConfigPackageLocation}
  COMPONENT ${component_development}
  )
install(
  FILES
  ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-config.cmake
  ${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}-config-version.cmake
  ${CMAKE_CURRENT_SOURCE_DIR}/libzmq-pkg-config/FindZeroMQ.cmake
  ${CMAKE_CURRENT_SOURCE_DIR}/../cmake/AddZeroMQLibrary.cmake
  DESTINATION ${ConfigPackageLocation}
  COMPONENT ${component_development}
  )
# This makes the project importable from the install directory
# Put config file in per-project dir (name MUST match), can also
# just go into 'cmake'.


if(UNIX)
  add_custom_command(
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/changelog.gz
    COMMAND gzip -cn9 ${CMAKE_CURRENT_SOURCE_DIR}/ChangeLog ${CMAKE_CURRENT_BINARY_DIR}/changelog.gz
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
    DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/CHANGELOG.md"
    COMMENT "Compressing changelog"
	)
  
  add_custom_target(changelog
	ALL
	#	DEPENDS ${CMAKE_CURRENT_BINARY_DIR}/changelog.gz
	COMMAND gzip -cn9 ${CMAKE_CURRENT_SOURCE_DIR}/CHANGELOG.md > ${CMAKE_CURRENT_BINARY_DIR}/changelog.gz
	)
  
  install(FILES "${CMAKE_CURRENT_BINARY_DIR}/changelog.gz"
	DESTINATION "${CMAKE_INSTALL_DOCDIR}"
	COMPONENT ${component_runtime}
	)
endif(UNIX)


#------------------------------------------------------------
# Doc
#------------------------------------------------------------

if(${CAMEO_DOC})
  find_package(Doxygen)
  if (DOXYGEN_FOUND)
    # set input and output files
    set(DOXYGEN_IN ${CMAKE_CURRENT_SOURCE_DIR}/Doxyfile.in)
    set(DOXYGEN_OUT ${CMAKE_CURRENT_BINARY_DIR}/Doxyfile)
  
    # request to configure the file
    configure_file(${DOXYGEN_IN} ${DOXYGEN_OUT} @ONLY)
    message(STATUS "Doxygen ready to generate the C++ documentation")
  
    # note the option ALL which allows to build the docs together with the application
    add_custom_target(doc 
      ALL
      COMMAND ${DOXYGEN_EXECUTABLE} ${DOXYGEN_OUT}
      WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}
      COMMENT "Generating API documentation with Doxygen"
    )
  else (DOXYGEN_FOUND)
    message(STATUS "Doxygen needs to be installed to generate the C++ documentation")
  endif (DOXYGEN_FOUND)
endif()

#------------------------------------------------------------
# CPack
#------------------------------------------------------------

include(${CMAKE_CURRENT_SOURCE_DIR}/packaging/CPackConfig.cmake)
include(CPack)


#------------------------------------------------------------
# Tests
#------------------------------------------------------------
if(CAMEO_ALL)
  # Note: execute ctest --verbose to have more details 
  enable_testing()
  add_subdirectory(tests)
endif()
