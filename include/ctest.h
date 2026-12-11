#pragma once

#include <assert.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#include "log.h"

#define CTEST_ERROR_MESSAGE_LEN 1024

#define ctest_assert(exp)					\
	do{							\
		if (!(exp)) {					\
			log_format(				\
				LOG_LABEL_ERROR,		\
				" invalid \"" #exp "\" == %b\n",\
				exp); 				\
			ctest_error_add(&errors, __LINE__, __FUNCTION__);	\
		}						\
	} while(0)

#define ctest_assert_less_equal(x, y, format)\
	do{\
		ctest_assert(x <= y); \
		log_format(\
				LOG_LABEL_WARNING,\
				format" <= "format\
				"\n",\
				x, y\
			  );\
	} while(0)

#define ctest_assert_equal(x, y, format)\
	do{\
		ctest_assert(x == y); \
		log_format(\
				LOG_LABEL_WARNING,\
				format" == "format\
				"\n",\
				x, y\
			  );\
	} while(0)

typedef struct {
	char* function;
	uint32_t row;
} Error;
typedef struct {
	Error* items;
	uint32_t size, capacity;
} Error_Array;
typedef Error_Array (*Function_Test)(void);
typedef struct {
	char* description;
	Function_Test function;
} Test;

bool ctest_bin(const uint8_t* bin1, const size_t bin1_size, const uint8_t* bin2, const size_t bin2_size);
Error_Array ctest_error_array_create(const uint32_t capacity);
void ctest_error_add(Error_Array* errors, const uint32_t row, const char* function);
void ctest_run_tests(const Test* tests, uint32_t tests_size);
