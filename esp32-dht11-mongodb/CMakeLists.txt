project('esp32-dht11-mongodb' C CXX)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 11)

include($ENV{IDF_PATH}/tools/cmake/project.cmake)

# Add the main application
idf_component_register(SRCS "dht11_mongodb.c"
                    INCLUDE_DIRS "."
                    REQUIRES dht)

# Add the DHT component
idf_component_register(SRCS "dht/dht.c"
                    INCLUDE_DIRS "dht"
                    REQUIRES)