#include <time.h>
#include <unistd.h>

#include "ctest.h"

#define SECONDS_TO_RUN 10

Error_Array time_test(void)
{
	Error_Array errors = ctest_error_array_create(1);

	clock_t start = clock();

	for (volatile uint16_t i = 0; i < 0xffff; i++) { }

	clock_t end = clock();

	double delta = (double)(end - start) / CLOCKS_PER_SEC;

	ctest_assert_less_equal(delta, (double)SECONDS_TO_RUN, "%lf");

	return errors;
}
