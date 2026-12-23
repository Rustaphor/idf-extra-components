set(srcs "")

idf_component_register(SRCS "${srcs}"
                        INCLUDE_DIRS "include" "."
                        PRIV_REQUIRES esp_http_server nvs_flash)

set(WEB_SRC_DIR "${CMAKE_CURRENT_SOURCE_DIR}/frontend")
if(EXISTS ${WEB_SRC_DIR}/dist)
    # TODO: Добавить процедуру встраивания ресурсов в прошивку
    # littlefs_create_partition_image(www ${WEB_SRC_DIR}/dist FLASH_IN_PROJECT)
else()
    # message(FATAL_ERROR "Directory '${WEB_SRC_DIR}/dist' doesn't exist. Please run 'npm build' under '${WEB_SRC_DIR}'")
    message(WARNING "Web interface is not yet implemented! TODO: Your must implement frontend")
endif()
