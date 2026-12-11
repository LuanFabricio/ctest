#include "ctest.h"
#include <stdbool.h>

typedef struct {
	float left,  top;
	float right, bottom;
} Hitbox;

float hitbox_width(const Hitbox hb)
{
	return hb.right - hb.left;
}

Error_Array custom_test(void)
{
	Error_Array errors = ctest_error_array_create(1);

	Hitbox hb = { 0 };
	hb.right += 32;
	hb.bottom += 32;

	ctest_assert_less_equal(hitbox_width(hb), 32.f, "%f");

	return errors;
}
