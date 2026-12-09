#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ed_net_sim.h"

#define MAX_ARG 16
#define MAX_LINE 100

struct Node {
	unsigned id;
	char *name;
	unsigned parent_id;
	struct Node *next;
	struct Node *child;
};

typedef void (*cmd_fn)(int argc, char **argv);
typedef void (*cmd_fn_struct)(struct Node *start, int argc, char **argv);

typedef struct cmd {
	const char *name;
	cmd_fn handler;
	cmd_fn_struct st_handler;
	const char *usage;
} command_t;

static void cmd_help(int argc, char **argv);
static void cmd_quit(int argc, char **argv);
static void cmd_add_device(struct Node *start, int argc, char **argv);
static void cmd_list_device(struct Node *start, int argc, char **argv);
static void cmd_find_device(int argc, char **argv);
static void cmd_set_parent(int argc, char **argv);
static void cmd_connect(int argc, char **argv);
static void cmd_disconnect(int argc, char **argv);
static void cmd_show_device(int argc, char **argv);
static void cmd_show_tree(int argc, char **argv);
static void cmd_bfs(int argc, char **argv);
static void cmd_dfs(int argc, char **argv);

static const command_t commands[] = {
	{"help",        cmd_help,        NULL,            "help"},
	{"add_device",  NULL,            cmd_add_device,  "add_device <id> <name>"},
	{"list_device", NULL,            cmd_list_device, "list_device"},
	{"find_device", cmd_find_device, NULL,            "find_device <id>"},
	{"set_parent",  cmd_set_parent,  NULL,            "set_parent <child_id> <parent_id>"},     
	{"connect",     cmd_connect,     NULL ,           "connect <id1> <id2>"},
	{"disconnect",  cmd_disconnect,  NULL,            "disconnect <id1> <id2>"},
	{"show_device", cmd_show_device, NULL,            "show_device <id>"},
	{"show_tree",   cmd_show_tree,   NULL,            "show_tree"},
	{"bfs",         cmd_bfs,         NULL,            "bfs <start_id> <destination_id>"},
	{"dfs",         cmd_dfs,         NULL,            "dfs <start_id>"},
	{"quit",        cmd_quit,        NULL,            "quit"}
};

static const size_t n_commands = sizeof commands / sizeof commands[0];

static void run_command(struct Node *start, char *line)
{
	char *argv[MAX_ARG];
	int argc = 0;
	char *tok;
	size_t i;

	for (tok = strtok(line, " \t\n"); tok && argc < MAX_ARG;
	     tok = strtok(NULL, " \t\n"))
		argv[argc++] = tok;

	if (argc == 0)
		return;

	for (i = 0; i < n_commands; ++i)
		if (strcmp(argv[0], commands[i].name) == 0) {
			commands[i].handler(argc, argv);
			return;
		}
		else if (strcmp(argv[0], commands[i].name) == 0) {
			commands[i].st_handler(start, argc, argv);
		}
	printf("unkown command: %s\n", argv[0]);
}

static void cmd_help(int argc, char **argv)
{
	size_t i;
	(void)argc;
	(void)argv;    

	for (i = 0; i < n_commands; ++i)
		printf("%s: %s\n", commands[i].name, commands[i].usage);
}

static void cmd_add_device(struct Node *start, int argc, char **argv)
{
	struct Node *new;
	struct Node *curr;
	int parent_id;
	
	(void)argc;
	(void)argv;

	new = (struct Node*)malloc(sizeof(struct Node));
	if (!new) {
		perror("");
		return;
	}

 DEVICE_NAME:
	printf("Enter the Device Name: ");
	if (!fgets(new->name, MAX_LINE, stdin)) {
		printf("Device Name Left Empty\n");
		goto DEVICE_NAME;
	}

 DEVICE_ID:
	printf("Enter the Parent ID: ");
	if (scanf("%d", &new->parent_id) != 1) {
		printf("Device ID Left Empty\n");
		goto DEVICE_ID;
	}

	if (new->parent_id < 0 || new->parent_id > unique_id) {
		printf("Device Not Found\n");
		goto DEVICE_ID;
	}

	new->id = unique_id++;
	new->next = 0x0;
	new->child = 0x0;

	if (!start)
		start = new;
	else {
		curr = start;

		if (!parent_id) {
			while (curr && curr->id != atoi(argv[1]))
				curr = curr->next;

			curr = curr->child;
			while (curr->next)
				curr = curr->next;

			curr->next = new;
		}
		else {
			while (curr->next)
				curr = curr->next;
			curr->next = new;
		}
	}
}

static void cmd_list_device(struct Node *start, int argc, char **argv)
{
	struct Node *curr_start;
	struct Node *curr_child;

	(void)argc;
	(void)argv;

	curr_start = start;

	while (curr_start) {
		printf("Name: %s\n", curr_start->name);
		printf("ID:   %u\n", curr_start->id);
		printf("Independent Device\n");
		if (!(curr_child = curr_start->child)) {
			printf("Child Devices\n");
			while (curr_child) {
				printf("Name:      %s\n", curr_child->name);
				printf("ID:        %u\n", curr_child->id);
				printf("Parent ID: %u\n", curr_child->parent_id);
				curr_child = curr_child->next;
			}
		}
		curr_start = curr_start->next;
	}
}

static void cmd_find_device(int argc, char **argv)
{
	(void)argc;
	(void)argv;	
}

static void cmd_set_parent(int argc, char **argv)
{
	(void)argc;
	(void)argv;	
}

static void cmd_connect(int argc, char **argv)
{
	(void)argc;
	(void)argv;
}

static void cmd_disconnect(int argc, char **argv)
{
	(void)argc;
	(void)argv;
}

static void cmd_show_device(int argc, char **argv)
{
	(void)argc;
	(void)argv;
}

static void cmd_show_tree(int argc, char **argv)
{
	(void)argc;
	(void)argv;
}

static void cmd_bfs(int argc, char **argv)
{
	(void)argc;
	(void)argv;
}

static void cmd_dfs(int argc, char **argv)
{
	(void)argc;
	(void)argv;
}

static void cmd_quit(int argc, char **argv)
{
	(void)argc;
	(void)argv;
	exit(EXIT_SUCCESS);
}

int main()
{
	char line[MAX_LINE] = " ";
	struct Node *start = NULL;

	while (strcmp(line, "quit") != 0) {
		printf("$: ");
		if (!fgets(line, MAX_LINE, stdin)) {
			printf("line left empty\n");
			continue;
		}

		run_command(start, line);
	}

	return 0;
}
