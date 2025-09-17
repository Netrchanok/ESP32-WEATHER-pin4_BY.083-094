# The following five lines of boilerplate have been fetched from
# https://github.com/espressif/esp-idf-template/blob/master/CMakeLists.txt

cmake_minimum_required(VERSION 3.16)
set(EXTRA_COMPONENT_DIRS esp32-dht11-mongodb/components)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
project(esp32_weather)