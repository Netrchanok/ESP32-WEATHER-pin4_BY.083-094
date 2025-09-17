idf_component_register(SRCS "dht.c"
                    INCLUDE_DIRS "."
                    PRIV_INCLUDE_DIRS "."
                    REQUIRES driver 
                    PRIV_REQUIRES esp_timer)