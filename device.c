#include "device.h"
#include "graph.h"
#include "hash.h"
#include "tree.h"
#include "error_handling.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static const command_t commands[] = {
	{"help", cmd_help, "help"},
	{"add_device", cmd_add_device, "add_device <id> <name>"},
	{"list_device", cmd_list_device, "list_device"},
	{"find_device", cmd_find_device, "find_device <id>"},
	{"set_parent", cmd_set_parent, "set_parent <child_id> <parent_id>"},
	{"connect", cmd_connect, "connect <id1> <id2>"},
	{"disconnect", cmd_disconnect, "disconnect <id1> <id2>"},
	{"show_device", cmd_show_device, "show_device <id>"},
	{"show_tree", cmd_show_tree, "show_tree"},
	{"bfs", cmd_bfs, "bfs <start_id> <destination_id>"},
	{"dfs", cmd_dfs, "dfs <start_id>"},
	{"quit", cmd_quit, "quit"}};

static const size_t n_commands = sizeof commands / sizeof commands[0];

int find_duplicate(const struct device *dev, unsigned id)
{
	const struct device *curr;
	curr = dev;

	while (curr) {
		if (curr->id == id)
			return 1;
		curr = curr->next;
	}
	return 0;
}

char *dup_str(const char *s)
{
	size_t n = strlen(s) + 1;
	char *p = malloc(n);
	if (p)
		memcpy(p, s, n);
	return p;
}

void fflush_scanf(void)
{
	int c;
	while ((c = getchar()) != '\n' && c != EOF)
		;
}

void run_command(struct device **dev, const char *line)
{
	char *argv[MAX_ARG];
	char name[MAX_CHAR];
	int argc = 0;
	char *tok;
	size_t i;

	strcpy(name, line);

	for (tok = strtok(name, " \t\n"); tok && argc < MAX_ARG;
					  tok = strtok(NULL, " \t\n"))
		argv[argc++] = tok;

	if (argc == 0)
		return;

	for (i = 0; i < n_commands; ++i)
		if (strcmp(argv[0], commands[i].name) == 0) {
			commands[i].handler(dev, argc, argv);
			return;
		}
	printf("\nunkown command: %s\n", argv[0]);
}

void cmd_help(struct device **dev, int argc, char **argv)
{
	size_t i;
	(void)*dev;
	(void)argc;
	(void)argv;

	printf("\ncommands: <useage>\n");
	for (i = 0; i < n_commands; ++i)
		printf("%s: %s\n", commands[i].name, commands[i].usage);
}

void cmd_add_device(struct device **dev, int argc, char **argv)
{
	/*
	  argv[0] = Command Name
	  argv[1] = Device ID
	  argv[2] = Device Name
	 */

	struct device *new_dev;
	long id;

	if (argc < 3) {
		printf("\nUsage: add_device <id> <name>\n");
		return;
	}

	if ((id = strtol(argv[1], NULL, 10)) == 10) {
		printf("\nERROR: 0 is Reversed For root\n");
		return;
	}

	if (find_duplicate(*dev, (unsigned)id)) {
		printf("\nERROR: Found Duplicate ID\n");
		printf("WARNING: Duplicate ID's Are Not Allowed\n");
		return;
	}

	new_dev = (struct device *)malloc(sizeof(struct device));
	if (!new_dev) {
		perror("");
		return;
	}

	new_dev->device_name = dup_str(argv[2]);
	if (!new_dev->device_name) {
		perror("");
		free(new_dev);
		return;
	}

	new_dev->id = (unsigned)id;
	strcpy(new_dev->device_name, argv[2]);
	new_dev->parent_id = NOPARENT;
	new_dev->next = *dev;
	new_dev->neighbor = NULL;
	*dev = new_dev;

	hash_add_device(new_dev);
}

void cmd_list_device(struct device **dev, int argc, char **argv)
{
	const struct device *curr = *dev;

	(void)argc;
	(void)argv;

	if (!(*dev)) {
		printf("EMPTY\n");
		return;
	}

	printf("\nDEVICE NAME \t\t DEVICE ID \t DEVICE PARENT ID\n");
	while (curr) {
		printf("%-25s %-20u ", curr->device_name, curr->id);
		if (curr->parent_id >= 0)
			printf("%-20d\n", curr->parent_id);
		else
			printf("%-20s\n", "NOPARENT");
		curr = curr->next;
	}
	printf("\n");

	/* printf("===HASHMAP LIST===\n"); */
	/* hash_display_device(); */
	/* printf("==================\n"); */
	/* printf("==================\n"); */
}

void cmd_find_device(struct device **dev, int argc, char **argv)
{
	const struct device *device_hash;
	unsigned id;
	device_hash = 0x0;
	id = (unsigned)atoi(argv[1]);
	(void)*dev;
	(void)argc;

	if (atoi(argv[1]) < 0) {
		printf("\nERROR: Inavlid ID\n");
		return;
	} else if (!argv[1]) {
		printf("\nUsage: find_device <id>\n");
		return;
	} else if (!(device_hash = hash_search(id))) {
		printf("\nWARNING: %u No Such Device\n", id);
		return;
	}

	printf("Found Device\n");
	printf("Device Name:      %s\n", device_hash->device_name);
	printf("Device ID:        %u\n", device_hash->id);
	printf("Device Parent ID: %u\n\n", device_hash->parent_id);
}

void cmd_set_parent(struct device **dev, int argc, char **argv)
{
	struct device *parent;
	struct device *child;
	unsigned child_id;
	int parent_id;

	(void)*dev;
	(void)argc;

	/* argv[1] = child id
	   argv[2] = parent id */

	child_id = (unsigned)atoi(argv[1]);
	parent_id = atoi(argv[2]);

	if (!hash_search(child_id)) {
		printf("\nERROR: No such child ID\n");
		return;
	} else if (!argv[1]) {
		printf("\nUsage: set_parent <id1> <id2>\n");
		return;
	} else if (parent_id < 0 ||
		 !(parent = hash_search((unsigned)parent_id))) {
		printf("\nERROR: No such parent ID\n");
		return;
	} else if ((unsigned)parent_id == child_id) {
		printf("\nERROR: Both parent ID and child ID are same\n");
		return;
	} else if (parent_id == (child = hash_search(child_id))->parent_id) {
		printf("\nERROR: Parent is already set\n");
		return;
	} else if (detect_cycle(parent_id, child_id)) {
		printf("\nERROR: Hierarchy Cycle Detected\n");
		printf("parent can't become a child of it's"
			"own descendent\n");
		return;
	} else
		child->parent_id = (int)parent->id;
}

void cmd_connect(struct device **dev, int argc, char **argv)
{
	/* argv[0] ----> connect */
	/* argv[1] ----> id1 */
	/* argv[2] ----> id2 */

	unsigned id1;
	unsigned id2;
	enum error_number ret;
	(void)*dev;
	(void)argc;

	id1 = (unsigned)atoi(argv[1]);
	id2 = (unsigned)atoi(argv[2]);

	if (argc < 3) {
		printf("\nusage: set_parent <id1> <id2>\n");
		return;
	} else if (!argv[1]) {
		printf("\nUsage: connect <id1> <id2>\n");
		return;
	} else if (atoi(argv[1]) < 0 || atoi(argv[2]) < 0) {
		my_perror(NID);
		return;
	} else if (id1 == id2) {
		my_perror(SID);
		return;
	} else if (!hash_search(id1)) {
		my_perror(IDNF);
		return;
	} else if (!hash_search(id2)) {
		my_perror(IDNF);
		return;
	} else if ((ret = check_neighbor(id1, id2)) == IDEXISTS) { /* since connections are bidirectional need to check only for one */
		my_perror(ret);
		return;
	} else {	
		printf("Connecting %u and %u\n", id1, id2);
		sleep(1);
		build_dev_communication(id1, id2);
		printf("Connection Successful\n");
	}
}

void cmd_disconnect(struct device **dev, int argc, char **argv)
{
	unsigned id1;
	unsigned id2;
	(void)*dev;
		
	id1 = (unsigned)atoi(argv[1]);
	id2 = (unsigned)atoi(argv[2]);		

	if (argc < 3) {
		printf("\nUsage: disconnect <id1> <id2>\n");
		return;
	} else if (!argv[1]) {
		printf("\nUsage: disconnect <id1> <id2>\n");
		return;
	} else if (atoi(argv[1]) < 0 || atoi(argv[2]) < 0) {
		my_perror(NID);
		return;
	}else if (id1 == id2) {
		my_perror(SID);
		return;
	} else if (!hash_search(id1)) {
		my_perror(IDNF);
		return;
	} else if (!hash_search(id2)) {
		my_perror(IDNF);
		return;
	} else if (!hash_search(id1)->neighbor) {
		my_perror(NEIGHNF);
		return;
	} else if (!hash_search(id2)->neighbor) {
		my_perror(NEIGHNF);
		return;
	} else {
		printf("Disconnecting %u %u\n", id1, id2);
		sleep(1);
		destroy_dev_communication(id1, id2);
		printf("Disconnected Successfully\n");
	}
}

void cmd_show_device(struct device **dev, int argc, char **argv)
{
	/* argv[0] --> show_device(command) */
	/* argv[1] --> id */
	unsigned id;
	(void)*dev;

	id = (unsigned)atoi(argv[1]);
	
	if (argc < 2) {
		printf("\nUsage: show_device <id>\n");
		return;
	} else if (!argv[1]) {
		printf("\nUsage: show_device <id>\n");
		return;
	} else if (atoi(argv[1]) < 0) {
		my_perror(NID);
		return;
	} else if (!hash_search(id)) {
		my_perror(IDNF);
		return;
	} else if (!hash_search(id)->neighbor) {
		my_perror(NEIGHNF);
		return;
	} else {
		printf("GRAPH LIST\n");
		graph_list(id);
		printf("\n");
	}
}

void cmd_show_tree(struct device **dev, int argc, char **argv)
{
	(void)*dev;
	(void)argc;
	(void)argv;
	print_tree(*dev, NOPARENT, 0);
}

void cmd_bfs(struct device **dev, int argc, char **argv)
{
	(void)*dev;
	(void)argc;
	(void)argv;
}

void cmd_dfs(struct device **dev, int argc, char **argv)
{
	(void)*dev;
	(void)argc;
	(void)argv;
}

void cmd_quit(struct device **dev, int argc, char **argv)
{
	struct device *curr;
	struct device *next;
	(void)argc;
	(void)argv;
	(void)next;

	/* first need to free the graph, the neighboring
	   list each device has. */
	free_graph(dev);

	curr = *dev;
	while (curr) {
		next = curr;
		curr = curr->next;
		free(next->device_name);
		free(next);
	}

	hash_free();
	*dev = 0x0;
	
	printf("Exiting...\n");
	exit(EXIT_SUCCESS);
}
