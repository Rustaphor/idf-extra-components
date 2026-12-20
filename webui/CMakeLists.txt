# Зависимость от платформы
# idf_build_get_property(target IDF_TARGET)

# if(${target} STREQUAL "linux")
#     set(ldfragments)
# else()
#     set(ldfragments common.lf soc.lf)
# endif()

set(srcs "src/esp_err_to_name.c")

idf_component_register(SRCS "${srcs}"
                        INCLUDE_DIRS include
                        PRIV_REQUIRES "")