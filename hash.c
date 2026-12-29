#include "hash.h"
#include "device.h"
#include "error_handling.h"
#include <stdio.h>
#include <stdlib.h>

struct hash *hash_table[HASH_SIZE];

void hash_init(void)
{
	int i;
	for (i = 0; i < HASH_SIZE; ++i)
		hash_table[i] = 0x0;
}

unsigned int hash_function(unsigned id)
{
	return (id % (unsigned)HASH_SIZE);
}

void hash_add_device(struct device *dev)
{
	struct hash *new_hash;
	unsigned idx;

	new_hash = (struct hash *)malloc(sizeof(struct hash));
	if (!new_hash) {
		perror("");
		return;
	}

	idx = hash_function(dev->id);
	new_hash->id = dev->id;
	new_hash->hash_next = hash_table[idx];
	new_hash->dev_next = dev;
	hash_table[idx] = new_hash;

	printf("Successfully Added The Device...\n");
}

void hash_delete_device(struct device *dev)
{
	struct device *curr;
	struct device *temp;
	int i;
	(void)temp;

	for (i = 0; i < HASH_SIZE; ++i) {
		curr = hash_search(dev->id);
		if (!curr) {
			my_perror(IDNF);
			return;
		}
		if (curr->id == dev->id) {
			temp = curr;
			if (curr->next->next)
				curr = curr->next;
			else
				curr = 0x0;
			(void)curr;
			free(temp);
		}
	}
}

struct device *hash_search(unsigned id)
{
	const struct hash *n;
	for (n = hash_table[hash_function(id)]; n; n = n->hash_next)
		if (n->id == id)
			return n->dev_next;
	return NULL;
}

void hash_free(void)
{
	unsigned i;
	struct hash *n;
	struct hash *nx;

	for (i = 0; i < HASH_SIZE; ++i) {
		n = hash_table[i];
		while (n) {
			nx = n->hash_next;
			free(n);
			n = nx;
		}
		hash_table[i] = NULL;
	}
}

void hash_display_device(void)
{
	const struct hash *curr;
	int i;

	for (i = 0; i < HASH_SIZE; ++i) {
		if (!hash_table[i]) {
			printf("END\n\n");
			continue;
		}

		printf("\n===================\n");
		printf("     Hash Table %d\n", i);
		printf("===================\n");
		for (curr = hash_table[i]; curr; curr = curr->hash_next) {
			printf("Device Name:      %s\n",
			       curr->dev_next->device_name);
			printf("Device ID:        %u\n", curr->dev_next->id);
			if (curr->dev_next->parent_id >= 0)
				printf("Device Parent ID: %d\n\n",
				       curr->dev_next->parent_id);
			else
				printf("Device Parent ID: NOPARENT\n");
		}
	}
}
