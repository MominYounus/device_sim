/* Device List
 * [1 controller] --- [2 hub] --- [3 sensor]

 * Graph ---> Bidirectional
 * [1 controller] <----> [2 hub]
 * [1 controller] <----> [3 sensor]

 * Every device will have a list of neighboring devices
   
 * =================
 * |   STRUCTURE   |
 * =================
 * [1 controller]
 *    |---------> [2 hub] -------> [3 sensor]

 * [2 hub]
 *    |--------------> [1 controller] -----> [3 sensor]

 * [3 sensor]
 *    |--------------> [1 controller] -----> [2 hub]
 */

#include <stdio.h>
#include <stdlib.h>
#include "device.h"
#include "hash.h"
#include "graph.h"

struct graph *new_commuincation(unsigned id)
{
	struct graph *new = (struct graph*)malloc(sizeof(struct graph));
	if (!new) {
		perror("graph_malloc");
		return MALLOC_ERROR;
	}

	new->id = id;
	new->neighbor = NULL;
	
	return new;
}

int build_dev_communication(unsigned id1, unsigned id2)
{
	struct graph *new;
	struct graph *curr_id1;
	struct graph *curr_id2;

	new = new_commuincation(id2);
	
	curr_id1 = hash_search(id1)->neighbor;

	if (id1 == id2) {
		free(new);
		return -SAME_ID;
	}

	/* inserting list from head */
	new->neighbor = curr_id1;
	curr_id1 = new;

	while (curr_id1->neighbor) {
		curr_id2 = hash_search(curr_id1->id)->neighbor;
		new = new_commuincation(id1);
		new->neighbor = curr_id2;
		curr_id2 = new;
		curr_id1 = curr_id2->neighbor;
	}
	
	return NO_ERROR_EXIT;
}

int destroy_dev_communication(unsigned id1, unsigned id2)
{
	struct graph *curr_id1;
	struct graph *curr_id2;
	struct graph *del_id;
	enum errors ret;
	
	curr_id1 = hash_search(id1)->neighbor;
	curr_id2 = hash_search(id2)->neighbor;
	ret = NO_ERROR_EXIT;

	if (id1 == id2) {
		printf("\nERROR: Both ID's are same\n");
		ret = -SAME_ID;
		goto ret_exit;
	}
	else if (!hash_search(id1)) {
		printf("\nERROR: id1 Not Found\n");
		ret = -ID_NOT_FOUND;
		goto ret_exit;
	}
	else if (!hash_search(id2)) {
		printf("\nERROR: id2 Not Found\n");
		ret = -ID_NOT_FOUND;
		goto ret_exit;
	}
	else if (!curr_id1->neighbor) {
		printf("\nERROR: No neighboring devices in id1\n");
		ret = -LIST_NOT_FOUND;
		goto ret_exit;
	}
	else if (!curr_id2->neighbor) {
		printf("\nERROR: No neighboring devices in id2\n");
		ret = -LIST_NOT_FOUND;
		goto ret_exit;
	}
	else{
		while (curr_id1) {
			curr_id2 = hash_search(curr_id1->id)->neighbor;
			if ((ret = remove_id_everywhere(curr_id2->id)) < 0)
				goto ret_exit;
			if ((ret = remove_id_everywhere(curr_id1->id)) < 0)
				goto ret_exit;
		}
	}

 ret_exit:
	return ret;
}

int remove_id_everywhere(unsigned id)
{
	struct graph *curr_id;
	struct graph *del_id;
	curr_id = hash_search(id)->neighbor;

	if (curr_id->id == id) {
		del_id = curr_id;
		if (curr_id->neighbor)
			curr_id = curr_id->neighbor;
		else
			curr_id = NULL;
		free(del_id);
		return FOUND_AT_HEAD;
	}
		
	while (curr_id->neighbor && curr_id->neighbor->id != id) 
		curr_id = curr_id->neighbor;

	if (curr_id->id == id) {
		del_id = curr_id;
		if (curr_id->neighbor->neighbor) {
			curr_id->neighbor = curr_id->neighbor->neighbor;
			free(del_id);
		}
		else {
			free(del_id);
			curr_id = NULL;
		}
	}
	else
		return -ID_NOT_FOUND;

	return NO_ERROR_EXIT;
}

