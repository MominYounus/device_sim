#include <stdio.h>
#include <stdlib.h>
#include "error_handling.h"

static const size_t err_num = sizeof errors / sizeof errors[0];

void my_perror(enum error_number error_num)
{
	size_t i;
	for (i = 0; i < err_num; ++i) {
		if (error_num == errors[i].code)
			printf("%s\n", errors[i].error_text);
	}
}
