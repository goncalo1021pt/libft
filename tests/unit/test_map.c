#include "libft.h"
#include "test.h"
#include <string.h>

static int g_freed;

static void count_free(void *value) {
	g_freed++;
	free(value);
}

static void test_set_get_remove(void) {
	t_map m = ft_map_new(NULL);
	char a[] = "a", b[] = "b";
	char key[] = "key";

	CHECK(ft_map_get(&m, "key") == NULL);
	CHECK(!ft_map_has(&m, "key"));
	CHECK(!ft_map_remove(&m, "key"));
	CHECK(ft_map_set(&m, key, a));
	CHECK(ft_map_set(&m, "", b));
	/* the map has its own copy of the key */
	key[0] = 'x';
	CHECK(ft_map_get(&m, "key") == a);
	CHECK(ft_map_get(&m, "") == b);
	CHECK(ft_map_set(&m, "key", b));
	CHECK(ft_map_get(&m, "key") == b);
	CHECK_INT(m.len, 2);
	CHECK(ft_map_set(&m, "null", NULL));
	CHECK(ft_map_get(&m, "null") == NULL);
	CHECK(ft_map_has(&m, "null"));
	CHECK(ft_map_remove(&m, "key"));
	CHECK(!ft_map_has(&m, "key"));
	CHECK_INT(m.len, 2);
	ft_map_free(&m);
	CHECK_INT(m.len, 0);
	CHECK(!ft_map_has(&m, ""));
	CHECK(ft_map_set(&m, "again", a));
	ft_map_free(&m);
}

static void test_owned_values(void) {
	t_map m = ft_map_new(count_free);
	char *same;

	g_freed = 0;
	CHECK(ft_map_set(&m, "a", ft_strdup("1")));
	CHECK(ft_map_set(&m, "a", ft_strdup("2")));
	CHECK_INT(g_freed, 1);
	same = ft_map_get(&m, "a");
	CHECK(ft_map_set(&m, "a", same));
	CHECK_INT(g_freed, 1);
	CHECK_STR(ft_map_get(&m, "a"), "2");
	CHECK(ft_map_set(&m, "b", ft_strdup("3")));
	CHECK(ft_map_remove(&m, "a"));
	CHECK_INT(g_freed, 2);
	ft_map_free(&m);
	CHECK_INT(g_freed, 3);
}

#define KEYS 100

/* random sets and removals, checking every key after each one, while the map grows and empties */
static void test_random_operations(void) {
	t_map m = ft_map_new(NULL);
	char keys[KEYS][8];
	int values[KEYS];
	int *model[KEYS] = {0};
	size_t len = 0;

	srand(42);
	for (int i = 0; i < KEYS; i++)
		snprintf(keys[i], sizeof(keys[i]), "k%d", i);
	for (int i = 0; i < 4000; i++) {
		const int k = rand() % KEYS;
		const bool filling = i / 500 % 2 == 0;
		bool ok = true;

		if (rand() % 10 < (filling ? 7 : 3)) {
			len += model[k] == NULL;
			model[k] = &values[rand() % KEYS];
			ok = ft_map_set(&m, keys[k], model[k]);
		} else {
			ok = ft_map_remove(&m, keys[k]) == (model[k] != NULL);
			len -= model[k] != NULL;
			model[k] = NULL;
		}
		for (int j = 0; j < KEYS; j++)
			ok = ok && ft_map_get(&m, keys[j]) == model[j];
		if (!CHECK(ok && m.len == len))
			break;
	}
	ft_map_free(&m);
}

/* Removes the keys of a small table one by one, checking that the others can still be found.
 * Being as full as it gets, its runs of taken slots often continue from the last slot to the
 * first. 300 sets of keys give plenty of different layouts. */
static void test_remove_from_full_tables(void) {
	int value;

	for (int round = 0; round < 300; round++) {
		t_map m = ft_map_new(NULL);
		char keys[12][16];
		bool ok = true;

		for (int i = 0; i < 12; i++) {
			snprintf(keys[i], sizeof(keys[i]), "%d-%d", round, i);
			ok = ok && ft_map_set(&m, keys[i], &value);
		}
		for (int i = 0; i < 12; i++) {
			ok = ok && ft_map_remove(&m, keys[i]);
			for (int j = 0; j < 12; j++)
				ok = ok && ft_map_has(&m, keys[j]) == (j > i);
		}
		CHECK(ok && m.len == 0);
		ft_map_free(&m);
	}
}

static void test_next(void) {
	t_map m = ft_map_new(NULL);
	int values[50];
	bool seen[50] = {0};
	size_t position = 0;
	int count = 0;
	const char *key;
	void *value;

	CHECK(!ft_map_next(&m, &position, &key, &value));
	for (int i = 0; i < 50; i++) {
		char name[8];

		snprintf(name, sizeof(name), "%d", i);
		CHECK(ft_map_set(&m, name, &values[i]));
	}
	while (ft_map_next(&m, &position, &key, &value)) {
		CHECK(value == &values[atoi(key)]);
		CHECK(!seen[atoi(key)]);
		seen[atoi(key)] = true;
		count++;
	}
	CHECK_INT(count, 50);
	position = 0;
	CHECK(ft_map_next(&m, &position, NULL, NULL));
	ft_map_free(&m);
}

static void test_failures_change_nothing(void) {
	t_map m = ft_map_new(NULL);
	char value[] = "v";
	char name[2] = "a";

	malloc_fail_after(0);
	CHECK(!ft_map_set(&m, "a", value));
	malloc_fail_after(1);
	CHECK(!ft_map_set(&m, "a", value));
	malloc_fail_off();
	CHECK_INT(m.len, 0);
	CHECK(!ft_map_has(&m, "a"));
	/* 12 keys is as far as the first table goes */
	for (; name[0] < 'a' + 12; name[0]++)
		CHECK(ft_map_set(&m, name, value));
	malloc_fail_after(0);
	CHECK(!ft_map_set(&m, "new", value));
	/* replacing needs no memory */
	CHECK(ft_map_set(&m, "a", NULL));
	malloc_fail_off();
	CHECK_INT(m.len, 12);
	CHECK(!ft_map_has(&m, "new"));
	CHECK(ft_map_get(&m, "l") == value);
	ft_map_free(&m);
}

int main(void) {
	RUN(test_set_get_remove);
	RUN(test_owned_values);
	RUN(test_random_operations);
	RUN(test_remove_from_full_tables);
	RUN(test_next);
	RUN(test_failures_change_nothing);
	return test_report("map");
}
