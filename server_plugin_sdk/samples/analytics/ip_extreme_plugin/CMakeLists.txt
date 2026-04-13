## IP Extreme Analytics Plugin

set(src_dir ${CMAKE_CURRENT_LIST_DIR}/src)
file(GLOB_RECURSE src_files CONFIGURE_DEPENDS ${src_dir}/*)

add_library(ip_extreme_plugin_integration STATIC ${src_files})
target_include_directories(ip_extreme_plugin_integration PUBLIC ${src_dir})
target_link_libraries(ip_extreme_plugin_integration PUBLIC nx_sdk)

if(WIN32)
    target_link_libraries(ip_extreme_plugin_integration PUBLIC ws2_32)
endif()

add_library(ip_extreme_plugin SHARED "plugin/plugin.cpp")
target_link_libraries(ip_extreme_plugin PRIVATE ip_extreme_plugin_integration)
