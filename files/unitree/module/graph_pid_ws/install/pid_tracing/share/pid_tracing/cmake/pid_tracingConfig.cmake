# generated from ament/cmake/core/templates/nameConfig.cmake.in

# prevent multiple inclusion
if(_pid_tracing_CONFIG_INCLUDED)
  # ensure to keep the found flag the same
  if(NOT DEFINED pid_tracing_FOUND)
    # explicitly set it to FALSE, otherwise CMake will set it to TRUE
    set(pid_tracing_FOUND FALSE)
  elseif(NOT pid_tracing_FOUND)
    # use separate condition to avoid uninitialized variable warning
    set(pid_tracing_FOUND FALSE)
  endif()
  return()
endif()
set(_pid_tracing_CONFIG_INCLUDED TRUE)

# output package information
if(NOT pid_tracing_FIND_QUIETLY)
  message(STATUS "Found pid_tracing: 0.0.0 (${pid_tracing_DIR})")
endif()

# warn when using a deprecated package
if(NOT "" STREQUAL "")
  set(_msg "Package 'pid_tracing' is deprecated")
  # append custom deprecation text if available
  if(NOT "" STREQUAL "TRUE")
    set(_msg "${_msg} ()")
  endif()
  # optionally quiet the deprecation message
  if(NOT ${pid_tracing_DEPRECATED_QUIET})
    message(DEPRECATION "${_msg}")
  endif()
endif()

# flag package as ament-based to distinguish it after being find_package()-ed
set(pid_tracing_FOUND_AMENT_PACKAGE TRUE)

# include all config extra files
set(_extras "")
foreach(_extra ${_extras})
  include("${pid_tracing_DIR}/${_extra}")
endforeach()
