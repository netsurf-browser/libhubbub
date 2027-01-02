/*
 * Check that every type in the element_type enum has an entry in the gperf
 * table in src/treebuilder/element-type.gperf.
 */

#include <stdio.h>
#include <string.h>

#include <hubbub/hubbub.h>

#include "treebuilder/element-type.h"

#include "testutils.h"

int main(int argc, char **argv)
{
	int i;

	UNUSED(argc);
	UNUSED(argv);

	for (i = UNINITIALIZED + 1; i < UNKNOWN; i++) {
		/* Deliberately not in the gperf table:
		 *
		 * RP and RT start tags are a \todo in "in body", which would
		 * drop them.  As unknown elements they get inserted. */
		if (i == RP || i == RT)
			continue;

		printf("element_type %d\n", i);
		assert(strcmp(element_type_to_name(i), "UNKNOWN") != 0);
	}

	printf("PASS\n");

	return 0;
}
