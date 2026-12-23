#ifndef GRAPH_H
#define GRAPH_H
#define MALLOC_ERROR NULL

struct graph {
	unsigned id;
	struct graph *neighbor;
};

struct graph *new_commuincation(unsigned id);
void build_dev_communication(unsigned id1, unsigned id2);
void destroy_dev_communication(unsigned id1, unsigned id2);
int check_neighbor(unsigned id1, unsigned id2);
void remove_connection(unsigned id1, unsigned id2);
void graph_list(unsigned id);

#endif
