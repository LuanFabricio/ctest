#include "ctest.h"

 Error_Array bin_test(void)
{
	Error_Array errors = ctest_error_array_create(1);

	const uint32_t bin1 = 0xff00ff00;
	const size_t bin1_size = sizeof(bin1);
	const uint8_t bin2[] = {0x00, 0xff, 0x00, 0xff};
	const size_t bin2_size = sizeof(bin2);

	ctest_assert(ctest_bin((uint8_t*)&bin1, bin1_size, bin2, bin2_size));

	return errors;
}
