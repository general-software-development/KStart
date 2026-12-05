execute_process(
    COMMAND uname -r
    OUTPUT_VARIABLE KERNEL_VERSION
    OUTPUT_STRIP_TRAILING_WHITESPACE
)

set(KERNEL_DIR "/lib/modules/${KERNEL_VERSION}/build"
    CACHE PATH "Linux kernel build directory"
)

find_program(KERNEL_MAKE make REQUIRED)

add_custom_target(kstart-driver ALL
    COMMAND ${KERNEL_MAKE}
        -C "${KERNEL_DIR}"
        M=${CMAKE_CURRENT_SOURCE_DIR}
        modules
    VERBATIM
)

add_custom_target(clean-driver
    COMMAND ${KERNEL_MAKE}
        -C "${KERNEL_DIR}"
        M=${CMAKE_CURRENT_SOURCE_DIR}
        clean
    VERBATIM
)