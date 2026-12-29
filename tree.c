/* **************************************************************
 * NOTE:
 * I just need to walk through each device
   and print it in a hierarchal manner
   just like pstree
 * Hashmap already holds the IDs


 * =============
 * | STRUCTURE |
 * =============
 * parent/child 0,1,.... are just for reference
 * [root]
 *   |---> [parent 0]
 *   |        |------> [child 0]
 *   |        |------> [child 1]
 *   |
 *   |--->[parent 1] -> Not now !.
 *   |        |------>[child 0]
 *   |        |------>[child 1 & parent 0] => a child which is also a parent for
 *   |		      other childern (child 0 & 1)
 *   |                         |------------->[child 0]
 *   |                         |------------->[child 1]

 * ================
 *  THING TO AVOID
 * ================
 * [4]
 *  |
 * [0]
 *  |----->[1]---->[2]---->[3]
 *  |                       |----->[4] => this is what I need to avoid.

 **************************************************************/
#include "tree.h"
#include "device.h"
#include "hash.h"
#include <stdio.h>

int detect_cycle(int parent_id, unsigned child_id)
{
	const struct device *curr;
	curr = hash_search((unsigned)parent_id);

	if ((unsigned)parent_id == child_id)
		return 1;
	if (curr->parent_id == NOPARENT)
		return 0;

	return detect_cycle(curr->parent_id, child_id);
}

void print_tree(struct device *dev, int parent_id, int indent)
{
	const struct device *curr;
	int i;
	curr = dev;

	while (curr) {
		if (curr->parent_id == parent_id) {

			for (i = 0; i < indent; ++i)
				printf(" ");

			if (curr->parent_id == NOPARENT)
				printf("[%s]------>NOPARENT\n",
				       curr->device_name);
			else
				printf("[%s]\n", curr->device_name);

			for (i = 0; i < indent; ++i)
				printf(" ");
			printf("    |\n");

			print_tree(dev, (int)curr->id, indent + 4);
		}
		curr = curr->next;
	}
}
