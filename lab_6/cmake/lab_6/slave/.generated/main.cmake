include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(lab_6_slave_library_list )

set(OUTPUT_SUFFIX elf)
# Handle files with suffix (s|as|asm|AS|ASM|As|aS|Asm), for group default-XC8
if(lab_6_slave_default_XC8_FILE_TYPE_assemble)
add_library(lab_6_slave_default_XC8_assemble OBJECT ${lab_6_slave_default_XC8_FILE_TYPE_assemble})
    lab_6_slave_default_XC8_assemble_rule(lab_6_slave_default_XC8_assemble)
    list(APPEND lab_6_slave_library_list "$<TARGET_OBJECTS:lab_6_slave_default_XC8_assemble>")

endif()

# Handle files with suffix S, for group default-XC8
if(lab_6_slave_default_XC8_FILE_TYPE_assemblePreprocess)
add_library(lab_6_slave_default_XC8_assemblePreprocess OBJECT ${lab_6_slave_default_XC8_FILE_TYPE_assemblePreprocess})
    lab_6_slave_default_XC8_assemblePreprocess_rule(lab_6_slave_default_XC8_assemblePreprocess)
    list(APPEND lab_6_slave_library_list "$<TARGET_OBJECTS:lab_6_slave_default_XC8_assemblePreprocess>")

endif()

# Handle files with suffix [cC], for group default-XC8
if(lab_6_slave_default_XC8_FILE_TYPE_compile)
add_library(lab_6_slave_default_XC8_compile OBJECT ${lab_6_slave_default_XC8_FILE_TYPE_compile})
    lab_6_slave_default_XC8_compile_rule(lab_6_slave_default_XC8_compile)
    list(APPEND lab_6_slave_library_list "$<TARGET_OBJECTS:lab_6_slave_default_XC8_compile>")

endif()

# Handle files with suffix elf, for group default-XC8
if(lab_6_slave_default_XC8_FILE_TYPE_objcopy_avr)
add_library(lab_6_slave_default_XC8_objcopy_avr OBJECT ${lab_6_slave_default_XC8_FILE_TYPE_objcopy_avr})
    lab_6_slave_default_XC8_objcopy_avr_rule(lab_6_slave_default_XC8_objcopy_avr)
    list(APPEND lab_6_slave_library_list "$<TARGET_OBJECTS:lab_6_slave_default_XC8_objcopy_avr>")

endif()

# Handle files with suffix elf, for group default-XC8
if(lab_6_slave_default_XC8_FILE_TYPE_objcopy_lss)
add_library(lab_6_slave_default_XC8_objcopy_lss OBJECT ${lab_6_slave_default_XC8_FILE_TYPE_objcopy_lss})
    lab_6_slave_default_XC8_objcopy_lss_rule(lab_6_slave_default_XC8_objcopy_lss)
    list(APPEND lab_6_slave_library_list "$<TARGET_OBJECTS:lab_6_slave_default_XC8_objcopy_lss>")

endif()


# Main target for this project
add_executable(lab_6_slave_image_RX7etLAt ${lab_6_slave_library_list})

set_target_properties(lab_6_slave_image_RX7etLAt PROPERTIES
    OUTPUT_NAME "slave"
    SUFFIX ".elf"
    ADDITIONAL_CLEAN_FILES "${output_extensions}"
    RUNTIME_OUTPUT_DIRECTORY "${lab_6_slave_output_dir}")
target_link_libraries(lab_6_slave_image_RX7etLAt PRIVATE ${lab_6_slave_default_XC8_FILE_TYPE_link})
# Add the link options from the rule file.
lab_6_slave_link_rule( lab_6_slave_image_RX7etLAt)


#Add objcopy steps
lab_6_slave_objcopy_avr_rule(lab_6_slave_image_RX7etLAt)
lab_6_slave_objcopy_lss_rule(lab_6_slave_image_RX7etLAt)

