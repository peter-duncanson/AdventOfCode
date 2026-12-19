#ifndef __HASH_MAP_H
#define __HASH_MAP_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define NUM_BUCKET 8

typedef struct hash_map_entry {
    char *key;
    ssize_t value;
    struct hash_map_entry *__prev;
    struct hash_map_entry *__next;
} HashMapEntry;

typedef struct hash_map {
    ssize_t __buckets;
    ssize_t __count;
    struct hash_map_entry *__heads[NUM_BUCKET];
    struct hash_map_entry *__tails[NUM_BUCKET];

    // bool (*get)(struct hash_map *restrict self,
    //             const char *restrict key, 
    //             ssize_t *restrict retr_val);
    // bool (*add)(struct hash_map *restrict self,
    //             const char *restrict key,
    //             ssize_t value);
    // void (*print)(struct hash_map *self);
    // void (*free)(struct hash_map *self);
} HashMap;

static ssize_t get_bucket(const char *str, ssize_t buckets)
{
    size_t hash = 123456;
    // printf("\nHashing %s\n", str);

    if (str == NULL) {
        return 0;
    }

    for ( ; *str; str++) {
        hash = (hash << 3) ^ *str;
        // printf("%c 0x%08lx %zu\n", *str, hash, hash % buckets);
    }

    return hash % buckets;
}

// Searches the Hash Map for a value based on a key. 
static struct hash_map_entry *hash_map_find(
        const struct hash_map *restrict self, 
        const char *restrict key, 
        ssize_t bucket)
{
    if (self == NULL || key == NULL) {
        return NULL;
    }

    struct hash_map_entry *curr;
    for (curr = self->__heads[bucket]; curr != NULL; curr = curr->__next) {
        if (strcmp(key, curr->key) == 0) {
            return curr;
        }
    }
    return NULL;
}

/*
Retrieves the value associated with a certain key and assigns the parameter 
`retr_val` to this value. Returns `false` if the key is not found. If the
key is found and the `retr_val` parameter is modified, returns true.
*/
static bool hash_map_get(
        struct hash_map *restrict self, 
        const char *restrict key, 
        ssize_t *restrict retr_val)
{
    ssize_t bucket = get_bucket(key, self->__buckets);
    struct hash_map_entry *retr = hash_map_find(self, key, bucket);
    if (retr == NULL) {
        return false;
    }
    *retr_val = retr->value;
    return true;
}

/*
Inserts a new key value pair into the `HashMap`. If the key already exists,
the value will be modified. Returns false if an error occurs when attempting
to allocate memory for the new entry.
*/
static bool hash_map_add(
        struct hash_map *restrict self,
        const char *restrict key,
        ssize_t value)
{
    if (self == NULL || key == NULL) {
        return NULL;
    }
    ssize_t bucket;
    struct hash_map_entry *old;
    struct hash_map_entry *new;
    char *new_key;

    bucket = get_bucket(key, self->__buckets);
    old = hash_map_find(self, key, bucket);
    if (old != NULL) {
        old->value = value;
        return true;
    }

    // not found, time to insert
    new = malloc(sizeof(*new));
    if (new == NULL) {
        perror("Failed to allocate memory in __hash_map_put");
        return false;
    }
    new_key = strdup(key);
    if (new_key == NULL) {
        perror("Failed to duplicate key in __hash_map_put");
        free(new);
        return false;
    }

    new->__next = NULL;
    new->key = new_key;
    new->value = value;

    if (self->__heads[bucket] == NULL) {
        self->__heads[bucket] = new;
    }
    if (self->__tails[bucket] != NULL) {
        self->__tails[bucket]->__next = new;
    }
    new->__prev = self->__tails[bucket];
    self->__tails[bucket] = new;

    self->__count += 1;
    return true;
}

static void hash_map_print(struct hash_map *self)
{
    struct hash_map_entry *curr;

    printf("Object HashMap @ %p count = %ld buckets = %ld\n",
            self, self->__count, self->__buckets);
    for (ssize_t i = 0; i < self->__buckets; i++) {
        for (curr = self->__heads[i]; curr != NULL; curr = curr->__next) {
            printf(" %s=%ld [%ld]\n", curr->key, curr->value, i);
        }
    }
}

static void hash_map_free(struct hash_map *self)
{
    if (self == NULL) {
        return;
    }
    
    for (ssize_t i = 0; i < self->__buckets; i++) {
        struct hash_map_entry *temp = self->__heads[i];
        while (temp != NULL) {
            struct hash_map_entry *to_free = temp;
            temp = to_free->__next;
            free(to_free->key);
            free(to_free);
        }
    }
    free(self);
}

static struct hash_map *hash_map_new(void)
{
    struct hash_map *p = malloc(sizeof(*p));
    if (p == NULL) {
        perror("Failed to create new hash map.");
        return NULL;
    }

    p->__buckets = NUM_BUCKET;
    for (ssize_t i = 0; i < p->__buckets; i++) {
        p->__heads[i] = NULL;
        p->__tails[i] = NULL;
    }

    p->__count = 0;

    // p->get = __hash_map_get;
    // p->add = __hash_map_put;
    // p->print = __hash_map_print;
    // p->free = __hash_map_free;
    
    return p;
}

#endif  /* __HASH_MAP_H */
