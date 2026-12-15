#include "libft.h"

/* Open addressing: a key lives in the slot its hash points to or, if that's taken, in the first
 * free one after it. The table is never full, so every search ends at a free slot.
 * `cap` is always a power of two, which makes `& (cap - 1)` the same as `% cap`. */

#define FIRST_CAP 16

/* FNV-1a */
static uint64_t hash_key(const char *key) {
	uint64_t hash = 0xcbf29ce484222325;

	for (; *key; key++)
		hash = (hash ^ (unsigned char)*key) * 0x100000001b3;
	return hash;
}

/* the slot that has the key, or the free one where it would go. The table can't be empty */
static size_t find_slot(const t_map *map, const char *key, uint64_t hash) {
	size_t slot = (size_t)hash & (map->cap - 1);

	while (map->entries[slot].key &&
	       (map->entries[slot].hash != hash || ft_strcmp(map->entries[slot].key, key) != 0))
		slot = (slot + 1) & (map->cap - 1);
	return slot;
}

static t_map_entry *find(const t_map *map, const char *key) {
	t_map_entry *entry;

	if (map->len == 0)
		return NULL;
	entry = &map->entries[find_slot(map, key, hash_key(key))];
	return entry->key ? entry : NULL;
}

static void release(const t_map *map, void *value) {
	if (map->free_value && value)
		map->free_value(value);
}

/* keeps at least a quarter of the slots free, so searches stay short */
static bool make_room(t_map *map) {
	t_map bigger = *map;

	if (map->len < map->cap / 4 * 3)
		return true;
	if (map->cap > SIZE_MAX / 2)
		return false;
	bigger.cap = map->cap > 0 ? map->cap * 2 : FIRST_CAP;
	bigger.entries = ft_calloc(bigger.cap, sizeof(*bigger.entries));
	if (!bigger.entries)
		return false;
	for (size_t i = 0; i < map->cap; i++) {
		const t_map_entry *entry = &map->entries[i];

		if (entry->key)
			bigger.entries[find_slot(&bigger, entry->key, entry->hash)] = *entry;
	}
	free(map->entries);
	*map = bigger;
	return true;
}

t_map ft_map_new(void (*free_value)(void *)) {
	return (t_map){.free_value = free_value};
}

bool ft_map_set(t_map *map, const char *key, void *value) {
	t_map_entry *entry = find(map, key);
	const uint64_t hash = hash_key(key);
	char *copy;

	if (entry) {
		if (entry->value != value)
			release(map, entry->value);
		entry->value = value;
		return true;
	}
	if (!make_room(map))
		return false;
	copy = ft_strdup(key);
	if (!copy)
		return false;
	map->entries[find_slot(map, key, hash)] = (t_map_entry){copy, value, hash};
	map->len++;
	return true;
}

void *ft_map_get(const t_map *map, const char *key) {
	const t_map_entry *entry = find(map, key);

	return entry ? entry->value : NULL;
}

bool ft_map_has(const t_map *map, const char *key) {
	return find(map, key) != NULL;
}

bool ft_map_remove(t_map *map, const char *key) {
	t_map_entry *entry = find(map, key);
	const size_t mask = map->cap - 1;
	size_t hole;

	if (!entry)
		return false;
	free(entry->key);
	release(map, entry->value);
	map->len--;
	/* a free slot would end the search for the keys after it, so move back the ones that can */
	hole = (size_t)(entry - map->entries);
	for (size_t i = (hole + 1) & mask; map->entries[i].key; i = (i + 1) & mask) {
		const size_t wanted = (size_t)map->entries[i].hash & mask;

		/* it can't go before the slot its hash points to */
		if (((i - wanted) & mask) < ((i - hole) & mask))
			continue;
		map->entries[hole] = map->entries[i];
		hole = i;
	}
	map->entries[hole] = (t_map_entry){0};
	return true;
}

bool ft_map_next(const t_map *map, size_t *position, const char **key, void **value) {
	while (*position < map->cap) {
		const t_map_entry *entry = &map->entries[(*position)++];

		if (!entry->key)
			continue;
		if (key)
			*key = entry->key;
		if (value)
			*value = entry->value;
		return true;
	}
	return false;
}

void ft_map_free(t_map *map) {
	for (size_t i = 0; i < map->cap; i++) {
		if (!map->entries[i].key)
			continue;
		free(map->entries[i].key);
		release(map, map->entries[i].value);
	}
	free(map->entries);
	*map = ft_map_new(map->free_value);
}
