#include "log.h"
#define LOG_H_IMPLEMENTATION
#include "ctest.h"

// TODO: Arrumar stdout ou fazer função de setup
static FILE* g_log_config_files[] = { stdout };
static Log_Config g_log_config = {
	.files = {
		.capacity = sizeof(g_log_config_files) / sizeof(g_log_config_files[0]),
		.size = sizeof(g_log_config_files) / sizeof(g_log_config_files[0]),
		.items = (FILE**)&g_log_config,
	},
};

bool ctest_bin(const uint8_t* bin1, const size_t bin1_size, const uint8_t* bin2, const size_t bin2_size)
{
	if (bin1_size != bin2_size) {
		return true;
	}

	for (size_t i = 0; i < bin1_size; i++) {
		if (bin1[i] != bin2[i]) {
			return false;
		}
	}

	return true;
}

Error_Array ctest_error_array_create(const uint32_t capacity)
{
	Error_Array error = {
		0,
		.capacity = capacity,
	};
	error.items = malloc(sizeof(*error.items) * error.capacity);

	return error;
}

void ctest_run_tests(const Test* tests, uint32_t tests_size)
{
	uint32_t fails = 0;
	for (uint32_t i = 0; i < tests_size; i++) {
		Error_Array errors = tests[i].function();
		if (errors.size > 0) {
			fails++;
			log_format(
				LOG_LABEL_WARNING,
				"\n"
				"%s: %02u errors"
				"\n",
				tests[i].description,
				errors.size);
			for (uint32_t j = 0; j < errors.size; j++) {
				const Error error = errors.items[j];
				log_format(
					LOG_LABEL_NONE,
					"\t%02u: %s:%02u\n",
					j+1, error.function, error.row);
			}
		}
	}

	log_format(
		LOG_LABEL_INFO,
		"\n"
		"Success: %02u\n"
		"Fail:    %02u\n"
		"Total:   %02u\n",
		tests_size - fails,
		fails,
		tests_size);
}

void ctest_error_add(Error_Array* errors, const uint32_t row, const char* function)
{
	const uint32_t function_len = strlen(function);
	const uint32_t idx = errors->size++;
	assert(idx < errors->capacity);
	Error error = {
		.row = row,
		.function = malloc(function_len)
	};

	strncpy(error.function, function, function_len);
	errors->items[idx] = error;
}
