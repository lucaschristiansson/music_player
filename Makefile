.PHONY: all clean new

# name of the app (= name of working directory) is defined in
# settings.json per default. below is just a fallback solution
# for when make is invoked without the APP_NAME definition
SPACE := $(null) $(null)
APP_NAME = $(notdir $(subst $(SPACE),-,$(CURDIR)))

# output files
TARGET_ELF = $(BUILD_DIR)/$(APP_NAME).elf
TARGET_S19 = $(BUILD_DIR)/$(APP_NAME).s19

# linker script
LINKER_SCRIPT = md407-ram.x

# directories containing source files and libraries
BUILD_DIR = build
OBJ_DIR = $(BUILD_DIR)/obj
SRC_DIRS = src lib/src lib/tinytimber/src lib/md407/src
INC_DIRS = $(SRC_DIRS:src=inc)
OBJ_DIRS = $(addprefix $(OBJ_DIR)/, $(SRC_DIRS))

SRCS := $(foreach d, $(SRC_DIRS), $(wildcard $(d)/*.c) $(wildcard $(d)/*.s))
OBJS := $(SRCS:%=$(OBJ_DIR)/%.o)
DEPS := $(OBJS:.o=.d)

# arm toolchain paths
CC = $(GCC_PATH)arm-none-eabi-gcc
OBJCOPY = $(GCC_PATH)arm-none-eabi-objcopy

# compiler, linker, and generator flags
CFLAGS += -O0 \
          -Wall \
          -MMD \
          -mcpu=cortex-m4 \
          -mfpu=fpv4-sp-d16 \
          -mthumb \
          -mfloat-abi=hard \
          -D STM32F40_41xxx \
          $(addprefix -I, $(INC_DIRS))
LDFLAGS += -nostartfiles \
           -specs=nano.specs \
           -mcpu=cortex-m4 \
           -mfpu=fpv4-sp-d16 \
           -mthumb \
           -mfloat-abi=hard \
           -T $(LINKER_SCRIPT)
OBJCOPY_FLAGS += -S -O srec

# compiler, standard, local, and math libraries
LDLIBS += -lgcc -lc_nano -lm

# check if os is windows, imitate mkdir UNIX behavior
ifeq ($(OS), Windows_NT)
    MKDIR = powershell mkdir -Force
else
    MKDIR = mkdir -p
endif

# main target
all: $(TARGET_S19)

# generate s-records
$(TARGET_S19): $(TARGET_ELF)
	$(OBJCOPY) $(OBJCOPY_FLAGS) $< $@

# link object files into executable
$(TARGET_ELF): $(OBJS)
	$(CC) $(LDFLAGS) $(LDLIBS) $^ -o $@

# ensure folders exist for object files
$(OBJS): | $(OBJ_DIRS)

$(OBJ_DIRS):
	$(MKDIR) $@

# compile .s and .c-files
$(OBJ_DIR)/%.o: %
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM) -r $(BUILD_DIR)

new: clean all

-include $(DEPS)
