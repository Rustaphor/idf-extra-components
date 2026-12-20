idf_component_register(SRCS "test_main.c" "test_httpd.c"
                    PRIV_INCLUDE_DIRS "."
                    PRIV_REQUIRES unity
                    WHOLE_ARCHIVE)