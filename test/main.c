#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define LOG_H_IMPLEMENTATION
#include "ctest.h"

#include "test/01_bin.c"
#include "test/02_time.c"
#include "test/03_custom.c"

int main(void)
{
	Log_Config cfg = {
		.files = {
			.capacity = 3,
			.size = 0,
			.items = NULL,
		},
	};
	cfg.files.items = malloc(sizeof(*cfg.files.items) * cfg.files.size);
	FILE *log_file = fopen("/tmp/log1.txt", "a");
	log_config_append(&cfg, stdout);
	log_config_append(&cfg, log_file);

	log_config_setup(cfg);

	const Test tests[] = {
		(Test){
			.description="should validate binary values",
			.function=(Function_Test)&bin_test,
		},
		(Test){
			.description="should run in least than 10 seconds",
			.function=(Function_Test)&time_test,
		},
		(Test){
			.description="should run custom asserts",
			.function=(Function_Test)&custom_test,
		}
	};
	const uint32_t tests_size = sizeof(tests)/sizeof(tests[0]);

	ctest_run_tests(tests, tests_size);

	fclose(log_file);

	return 0;
}
