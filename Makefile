# ========================
# Compiler tools
# ========================
CC = gcc
AR = ar

# ========================
# Flags
# ========================
CFLAGS = -Wall -Iinclude -Iinclude/sensor -Iinclude/sysinfo
ARFLAGS = rcs

# ========================
# Directories
# ========================
SRC_DIR = src
BUILD_DIR = build
LIB_DIR = lib
BIN_DIR = bin 
BIN = bin/gateway

# ========================
# SENSOR module
# ========================
SENSOR_SRC = $(SRC_DIR)/sensor/humidity.c \
             $(SRC_DIR)/sensor/pressure.c \
             $(SRC_DIR)/sensor/temperature.c \
             $(SRC_DIR)/sensor/thread.c

SENSOR_OBJ = $(SENSOR_SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
SENSOR_LIB = $(LIB_DIR)/libsensor.a

# ========================
# SYSINFO module
# ========================
SYSINFO_SRC = $(SRC_DIR)/sysinfo/cpu.c \
              $(SRC_DIR)/sysinfo/memory.c \
              $(SRC_DIR)/sysinfo/uptime.c \
              $(SRC_DIR)/sysinfo/network.c \
              $(SRC_DIR)/sysinfo/kernel.c

SYSINFO_OBJ = $(SYSINFO_SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
SYSINFO_LIB = $(LIB_DIR)/libsysinfo.a

# ========================
# LOGGER module
# ========================
LOGGER_SRC = $(SRC_DIR)/logger.c
LOGGER_OBJ = $(LOGGER_SRC:$(SRC_DIR)/%.c=$(BUILD_DIR)/%.o)
LOGGER_LIB = $(LIB_DIR)/liblogger.a
#-------------------------
# MAIN
MAIN_SRC = $(SRC_DIR)/sensor_main.c
MAIN_OBJ = $(BUILD_DIR)/sensor_main.o
# ========================
# Default target
# ========================
#all: $(SENSOR_LIB) $(SYSINFO_LIB) $(LOGGER_LIB)
all: $(BIN)

# ========================
# Create directories
# ========================
$(BUILD_DIR):
	mkdir -p $(BUILD_DIR)/sensor $(BUILD_DIR)/sysinfo

$(LIB_DIR):
	mkdir -p $(LIB_DIR)

# ========================
# Compile .c -> .o
# ========================
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(MAIN_OBJ): $(MAIN_SRC) | $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@


# ========================
# Static libraries
# ========================
$(SENSOR_LIB): $(SENSOR_OBJ) | $(LIB_DIR)
	$(AR) $(ARFLAGS) $@ $^

$(SYSINFO_LIB): $(SYSINFO_OBJ) | $(LIB_DIR)
	$(AR) $(ARFLAGS) $@ $^

$(LOGGER_LIB): $(LOGGER_OBJ) | $(LIB_DIR)
	$(AR) $(ARFLAGS) $@ $^
#-------------------------
#link binair
$(BIN): $(MAIN_OBJ) $(SENSOR_LIB) $(SYSINFO_LIB) $(LOGGER_LIB)
	$(CC) $^ -L$(LIB_DIR) -lsensor -lsysinfo -llogger -lpthread -o $@

# ========================
# Clean
# ========================
clean:
	rm -rf $(BUILD_DIR) $(LIB_DIR)

