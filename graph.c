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

#include "graph.h"
#include "device.h"
#include "hash.h"
#include "error_handling.h"
#include <stdio.h>
#include <stdlib.h>

struct graph *new_commuincation(unsigned id)
{
	struct graph *new = (struct graph *)malloc(sizeof(struct graph));
	if (!new) {
		perror("graph_malloc");
		return MALLOC_ERROR;
	}

	new->id = id;
	new->neighbor = NULL;

	return new;
}

void build_dev_communication(unsigned id1, unsigned id2)
{
	struct graph *new;
	struct graph *curr_id1;
	struct graph *curr_id2;

	new = new_commuincation(id2);

	curr_id1 = hash_search(id1)->neighbor;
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
}

int destroy_dev_communication(unsigned id1, unsigned id2)
{
	struct graph *curr_id1;
	struct graph *curr_id2;
	enum error_number ret;
	ret = NOERR;

	curr_id1 = hash_search(id1)->neighbor;
	curr_id2 = hash_search(id2)->neighbor;
	
	while (curr_id1) {
		curr_id2 = hash_search(curr_id1->id)->neighbor;
		if ((ret = remove_id_everywhere(curr_id2->id)) < 0) {
			goto ret_exit;
		}
		if ((ret = remove_id_everywhere(curr_id1->id)) < 0) {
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
		return NOERR;
	}

	while (curr_id->neighbor && curr_id->neighbor->id != id)
		curr_id = curr_id->neighbor;

	if (curr_id->id == id) {
		del_id = curr_id;
		if (curr_id->neighbor->neighbor)
			curr_id->neighbor = curr_id->neighbor->neighbor;
		else
			curr_id = NULL;
		free(del_id);
	} else
		return -IDNF;
	
	return NOERR;
}

int check_neighbor(unsigned id1, unsigned id2)
{
	const struct graph *curr;
	
	curr = hash_search(id1)->neighbor;
	while (curr) {
		if (curr->id == id2) {
			my_perror(IDEXISTS);
			return IDEXISTS;
		}
		curr = curr->neighbor;
	}
	return NOERR;
}

void graph_list(unsigned id)
{
	struct graph *curr;
	char *dev_name;

	curr = hash_search(id)->neighbor;
	dev_name = hash_search(id)->device_name;

	while (curr) {
		printf("%s ----> %s\n", dev_name, hash_search(curr->id)->device_name);
		curr = curr->neighbor;
	}
}
