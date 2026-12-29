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
 *    |--------------> [1 controller]

 * [3 sensor]
 *    |--------------> [1 controller]
 */

#include "graph.h"
#include "device.h"
#include "error_handling.h"
#include "hash.h"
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
	struct graph **curr_id1;
	struct graph **curr_id2;

	curr_id1 = &hash_search(id1)->neighbor;
	curr_id2 = &hash_search(id2)->neighbor;

	/* inserting list from head */
	new = new_commuincation(id2);
	new->neighbor = *curr_id1;
	*curr_id1 = new;

	new = new_commuincation(id1);
	new->neighbor = *curr_id2;
	*curr_id2 = new;
}

void destroy_dev_communication(unsigned id1, unsigned id2)
{
	remove_connection(id1, id2);
	remove_connection(id2, id1);
}

void remove_connection(unsigned id1, unsigned id2)
{
	struct graph **curr_id;
	struct graph *free_id;

	curr_id = &hash_search(id1)->neighbor;

	if (!*curr_id) {
		my_perror(IDNF);
		return;
	}

	if ((*curr_id)->id == id2) {
		free_id = *curr_id;
		if ((*curr_id)->neighbor)
			*curr_id = (*curr_id)->neighbor;
		else
			*curr_id = NULL;
		free(free_id);
	} else {
		while ((*curr_id)->neighbor && (*curr_id)->neighbor->id != id2)
			curr_id = &(*curr_id)->neighbor;

		if ((*curr_id)->neighbor && (*curr_id)->neighbor->id == id2) {
			free_id = (*curr_id)->neighbor;
			if ((*curr_id)->neighbor->neighbor)
				(*curr_id)->neighbor =
				    (*curr_id)->neighbor->neighbor;
			else
				(*curr_id)->neighbor = NULL;
			free(free_id);
			(void)*curr_id; /* just avoiding noise from flycheck */
		}
	}
}

int check_neighbor(unsigned id1, unsigned id2)
{
	const struct graph *curr;

	curr = hash_search(id1)->neighbor;
	while (curr) {
		if (curr->id == id2)
			return IDEXISTS;
		curr = curr->neighbor;
	}
	return NOERR;
}

void graph_list(unsigned id)
{
	struct graph *curr;
	const char *dev_name;

	curr = hash_search(id)->neighbor;
	dev_name = hash_search(id)->device_name;

	printf("[%s]", dev_name);
	while (curr) {
		printf(" ----> %s ", hash_search(curr->id)->device_name);
		curr = curr->neighbor;
	}
}

void free_graph(struct device **dev)
{
	struct device *curr_dev;
	struct graph *curr_grh;
	struct graph *free_grh;

	curr_dev = *dev;
	while (curr_dev) {
		curr_grh = curr_dev->neighbor;
		while (curr_grh) {
			free_grh = curr_grh;
			curr_grh = curr_grh->neighbor;
			free(free_grh);
		}
		curr_dev = curr_dev->next;
	}
}
