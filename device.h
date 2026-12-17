#include "graph.h"
#include <stdbool.h>

#ifndef DEVICE_H
#define DEVICE_H
#define NOPARENT -1
#define MAX_ARG 10
#define MAX_CHAR 100

struct device {
	unsigned id;
	char *device_name;
	int parent_id;
	struct device *next;
	struct graph *neighbor;
};

typedef void (*cmd_fn)(struct device **dev, int argc, char **argv);

typedef struct cmd {
	const char *name;
	cmd_fn handler;
	const char *usage;
} command_t;

int find_duplicate(const struct device *dev, unsigned id);
void fflush_scanf(void);
char *dup_str(const char *s);

void run_command(struct device **dev, const char *line);
void cmd_help(struct device **dev, int argc, char **argv);
void cmd_quit(struct device **dev, int argc, char **argv);
void cmd_add_device(struct device **dev, int argc, char **argv);
void cmd_list_device(struct device **dev, int argc, char **argv);
void cmd_find_device(struct device **dev, int argc, char **argv);
void cmd_set_parent(struct device **dev, int argc, char **argv);
void cmd_connect(struct device **dev, int argc, char **argv);
void cmd_disconnect(struct device **dev, int argc, char **argv);
void cmd_show_device(struct device **dev, int argc, char **argv);
void cmd_show_tree(struct device **dev, int argc, char **argv);
void cmd_bfs(struct device **dev, int argc, char **argv);
void cmd_dfs(struct device **dev, int argc, char **argv);

#endif
