LIB_NAME := ctestlib.a
OBJ_NAME := ctest.o
BIN_NAME_TEST := test

INCLUDE_DIR := include
INCLUDE_SUBMODULE_LOG_DIR := submodules/log.h/include
LIB_DIR := lib
SRC_DIR := src
TEST_DIR := test

LOG_INCLUDE_PATH := submodules/log.h/include/log.h


LIB := $(LIB_DIR)/$(LIB_NAME)
LOG_LIB := $(LIB_DIR)/loglib.a

C_MAIN := main.c

C_FILES := $(shell find $(SRC_DIR) -type f -name '*.c' ! -name '$(C_MAIN)')
C_LINK := -L$(LIB_DIR) -l:ctestlib.a
C_INCLUDE := -I$(INCLUDE_DIR) -I$(INCLUDE_SUBMODULE_LOG_DIR)
C_FLAGS := $(C_INCLUDE) -ggdb -Wall -Wextra

C_FILES_TEST := $(shell find $(TEST_DIR) -type f -name '*.c')
C_MAIN_TEST := $(TEST_DIR)/$(C_MAIN)
C_INCLUDE_TEST := -I.

BUILD_FOLDER := build
OBJECT_FOLDER := $(BUILD_FOLDER)/obj
OUTPUT_TEST := $(BUILD_FOLDER)/$(BIN_NAME_TEST)

test: $(C_FILES_TEST) $(LIB)
	gcc -o $(OUTPUT_TEST) $(C_MAIN_TEST) $(C_FLAGS) $(C_LINK) $(C_INCLUDE_TEST) # -l:loglib.a

test-run: test
	$(OUTPUT_TEST)

static: $(LIB)

$(LIB): $(OBJECT_FOLDER) $(C_FILES) $(INCLUDE_DIR) $(LIB_DIR)
	gcc -c $(C_FILES) $(C_FLAGS)
	mv *.o $(OBJECT_FOLDER)/
	ar rcs $(LIB) $(OBJECT_FOLDER)/*.o

$(OBJECT_FOLDER): $(BUILD_FOLDER)
	mkdir -p $(OBJECT_FOLDER)

$(BUILD_FOLDER):
	mkdir -p $(BUILD_FOLDER)

$(LIB_DIR):
	mkdir -p $(LIB_DIR)
