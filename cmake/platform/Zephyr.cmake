####
# Zephyr.cmake:
#
# Zephyr platform file for standard Zephyr targets.
####
link_libraries(zephyr_interface)

# Force-include the HASH_DIGEST_LENGTH guard ahead of every C++ translation unit declared from
# here on (F Prime, libraries and the project; same reach as link_libraries above). C sources
# and Zephyr's own targets are untouched. See the header for the reason.
set(FPRIME_ZEPHYR_CXX_PRELUDE "${CMAKE_CURRENT_LIST_DIR}/../../fprime-zephyr/Os/HashDigestLengthGuard.hpp")
get_filename_component(FPRIME_ZEPHYR_CXX_PRELUDE "${FPRIME_ZEPHYR_CXX_PRELUDE}" ABSOLUTE)
add_compile_options("$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include ${FPRIME_ZEPHYR_CXX_PRELUDE}>")
# Zephyr created `app` before this file was loaded, so directory options do not reach it.
if (TARGET app)
    target_compile_options(app PRIVATE "$<$<COMPILE_LANGUAGE:CXX>:SHELL:-include ${FPRIME_ZEPHYR_CXX_PRELUDE}>")
endif()

# Use common linux setup
set(FPRIME_HAS_SOCKETS OFF)

# Add unix specific configuration into the system
add_fprime_subdirectory("${CMAKE_CURRENT_LIST_DIR}/zephyr/Platform/")
