include("${CMAKE_CURRENT_LIST_DIR}/rule.cmake")
include("${CMAKE_CURRENT_LIST_DIR}/file.cmake")

set(lab5_pt2_default_library_list )

set(OUTPUT_SUFFIX elf)
# Handle files with suffix (s|as|asm|AS|ASM|As|aS|Asm), for group default-XC8
if(lab5_pt2_default_default_XC8_FILE_TYPE_assemble)
add_library(lab5_pt2_default_default_XC8_assemble OBJECT ${lab5_pt2_default_default_XC8_FILE_TYPE_assemble})
    lab5_pt2_default_default_XC8_assemble_rule(lab5_pt2_default_default_XC8_assemble)
    list(APPEND lab5_pt2_default_library_list "$<TARGET_OBJECTS:lab5_pt2_default_default_XC8_assemble>")

endif()

# Handle files with suffix S, for group default-XC8
if(lab5_pt2_default_default_XC8_FILE_TYPE_assemblePreprocess)
add_library(lab5_pt2_default_default_XC8_assemblePreprocess OBJECT ${lab5_pt2_default_default_XC8_FILE_TYPE_assemblePreprocess})
    lab5_pt2_default_default_XC8_assemblePreprocess_rule(lab5_pt2_default_default_XC8_assemblePreprocess)
    list(APPEND lab5_pt2_default_library_list "$<TARGET_OBJECTS:lab5_pt2_default_default_XC8_assemblePreprocess>")

endif()

# Handle files with suffix [cC], for group default-XC8
if(lab5_pt2_default_default_XC8_FILE_TYPE_compile)
add_library(lab5_pt2_default_default_XC8_compile OBJECT ${lab5_pt2_default_default_XC8_FILE_TYPE_compile})
    lab5_pt2_default_default_XC8_compile_rule(lab5_pt2_default_default_XC8_compile)
    list(APPEND lab5_pt2_default_library_list "$<TARGET_OBJECTS:lab5_pt2_default_default_XC8_compile>")

endif()

# Handle files with suffix elf, for group default-XC8
if(lab5_pt2_default_default_XC8_FILE_TYPE_objcopy_avr)
add_library(lab5_pt2_default_default_XC8_objcopy_avr OBJECT ${lab5_pt2_default_default_XC8_FILE_TYPE_objcopy_avr})
    lab5_pt2_default_default_XC8_objcopy_avr_rule(lab5_pt2_default_default_XC8_objcopy_avr)
    list(APPEND lab5_pt2_default_library_list "$<TARGET_OBJECTS:lab5_pt2_default_default_XC8_objcopy_avr>")

endif()

# Handle files with suffix elf, for group default-XC8
if(lab5_pt2_default_default_XC8_FILE_TYPE_objcopy_lss)
add_library(lab5_pt2_default_default_XC8_objcopy_lss OBJECT ${lab5_pt2_default_default_XC8_FILE_TYPE_objcopy_lss})
    lab5_pt2_default_default_XC8_objcopy_lss_rule(lab5_pt2_default_default_XC8_objcopy_lss)
    list(APPEND lab5_pt2_default_library_list "$<TARGET_OBJECTS:lab5_pt2_default_default_XC8_objcopy_lss>")

endif()


# Main target for this project
add_executable(lab5_pt2_default_image_0n3JIaw_ ${lab5_pt2_default_library_list})

set_target_properties(lab5_pt2_default_image_0n3JIaw_ PROPERTIES
    OUTPUT_NAME "default"
    SUFFIX ".elf"
    ADDITIONAL_CLEAN_FILES "${output_extensions}"
    RUNTIME_OUTPUT_DIRECTORY "${lab5_pt2_default_output_dir}")
target_link_libraries(lab5_pt2_default_image_0n3JIaw_ PRIVATE ${lab5_pt2_default_default_XC8_FILE_TYPE_link})
# Add the link options from the rule file.
lab5_pt2_default_link_rule( lab5_pt2_default_image_0n3JIaw_)


#Add objcopy steps
lab5_pt2_default_objcopy_avr_rule(lab5_pt2_default_image_0n3JIaw_)
lab5_pt2_default_objcopy_lss_rule(lab5_pt2_default_image_0n3JIaw_)

