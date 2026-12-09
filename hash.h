#ifndef HASH_H
#define HASH_H
#include "device.h"
#define HASH_SIZE 10

struct hash {
	unsigned id;
	struct hash *hash_next;
	struct device *dev_next;
};

struct device *hash_search(unsigned id);
unsigned int hash_function(unsigned id);
void hash_init(void);
void hash_add_device(struct device *dev);
void hash_delete_device(struct device *dev);
void hash_display_device(void);
void hash_free(void);

#endif
