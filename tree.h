#ifndef TREE_H
#define TREE_H
#include "device.h"
#include "hash.h"

int detect_cycle(int parent_id, unsigned child_id);
void print_tree(struct device *dev, int parent_id, int indent);

#endif
