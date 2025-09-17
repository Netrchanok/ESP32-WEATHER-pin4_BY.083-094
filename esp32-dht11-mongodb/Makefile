PROJECT_NAME := esp32-dht11-mongodb
PROJECT_VERSION := 1.0

# Include the ESP-IDF build system
include $(IDF_PATH)/make/project.mk

# Define the components and source files
COMPONENTS := main components/dht
SRC_FILES := $(wildcard main/*.c) $(wildcard components/dht/*.c)

# Define the target
TARGET := $(PROJECT_NAME)

# Build target
all: $(TARGET)

$(TARGET): $(SRC_FILES)
	@echo "Building $(TARGET)..."
	$(MAKE) -C $(IDF_PATH)/make/project.mk

clean:
	@echo "Cleaning project..."
	$(MAKE) -C $(IDF_PATH)/make/project.mk clean

.PHONY: all clean