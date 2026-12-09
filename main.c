#include "device.h"
#include "hash.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define MAX_LINE 100
#define MAX_ARGV 2

int main(void)
{
	struct device *dev = 0x0;
	char line[MAX_LINE];

	hash_init();

	while (true) {
		printf("$: ");
		if (!fgets(line, MAX_LINE, stdin))
			break;
		run_command(&dev, line);
	}

	return 0;
}
