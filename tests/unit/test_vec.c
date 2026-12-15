#include "libft.h"
#include "test.h"
#include <string.h>

static void check_ints(const t_vec *v, const int *expected, size_t len) {
	if (CHECK_INT(v->len, len))
		for (size_t i = 0; i < len; i++)
			CHECK_INT(*(int *)ft_vec_get(v, i), expected[i]);
}

#define CHECK_INTS(vec, ...)                                                                       \
	check_ints((vec), (const int[]){__VA_ARGS__}, sizeof((const int[]){__VA_ARGS__}) / sizeof(int))

/* 0, 1, 2, ... */
static t_vec make_ints(int count) {
	t_vec v = ft_vec_new(sizeof(int));

	for (int i = 0; i < count; i++)
		CHECK(ft_vec_push(&v, &i));
	return v;
}

static void test_push_pop(void) {
	t_vec v = make_ints(100);
	int n = -1;

	CHECK_INT(v.len, 100);
	for (int i = 99; i >= 0; i--) {
		CHECK(ft_vec_pop(&v, &n));
		CHECK_INT(n, i);
	}
	CHECK(!ft_vec_pop(&v, &n));
	CHECK_INT(n, 0);
	ft_vec_free(&v);
	CHECK(ft_vec_push(&v, &n));
	ft_vec_free(&v);
}

static void test_insert_remove(void) {
	t_vec v = make_ints(3);
	int n = 9;

	CHECK(ft_vec_insert(&v, 0, &n));
	CHECK(ft_vec_insert(&v, 2, &n));
	CHECK(ft_vec_insert(&v, 5, &n));
	CHECK_INTS(&v, 9, 0, 9, 1, 2, 9);
	CHECK(!ft_vec_insert(&v, 7, &n));
	CHECK(ft_vec_remove(&v, 3, &n));
	CHECK_INT(n, 1);
	CHECK(ft_vec_remove(&v, 0, NULL));
	CHECK(ft_vec_remove(&v, 3, NULL));
	CHECK(!ft_vec_remove(&v, 3, NULL));
	CHECK_INTS(&v, 0, 9, 2);
	CHECK(ft_vec_get(&v, 3) == NULL);
	ft_vec_clear(&v);
	CHECK(ft_vec_get(&v, 0) == NULL);
	ft_vec_free(&v);
}

/* every position inserted at every position, when there's room and when it has to grow */
static void test_insert_own_item(void) {
	for (int count = 15; count <= 16; count++) {
		for (int from = 0; from < count; from++) {
			for (int to = 0; to <= count; to++) {
				t_vec v = make_ints(count);

				CHECK(ft_vec_insert(&v, (size_t)to, ft_vec_get(&v, (size_t)from)));
				CHECK_INT(*(int *)ft_vec_get(&v, (size_t)to), from);
				CHECK_INT(v.len, count + 1);
				ft_vec_free(&v);
			}
		}
	}
}

static void test_failures_change_nothing(void) {
	t_vec v = make_ints(16);
	t_vec huge = ft_vec_new(SIZE_MAX / 2);
	int n = 1;

	malloc_fail_after(0);
	CHECK(!ft_vec_push(&v, &n));
	CHECK(!ft_vec_insert(&v, 0, ft_vec_get(&v, 3)));
	malloc_fail_off();
	CHECK_INTS(&v, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15);
	CHECK(!ft_vec_reserve(&v, SIZE_MAX));
	CHECK(!ft_vec_reserve(&huge, 3));
	CHECK(huge.data == NULL && huge.cap == 0);
	CHECK(ft_vec_reserve(&v, 1000));
	malloc_fail_after(0);
	for (int i = 16; i < 1000; i++)
		CHECK(ft_vec_push(&v, &i));
	ft_vec_free(&v);
}

static int compare_ints(const void *a, const void *b) {
	const int x = *(const int *)a;
	const int y = *(const int *)b;

	return (x > y) - (x < y);
}

/* many sizes, with few different values so that there are repeats */
static void test_sort_matches_qsort(void) {
	srand(42);
	for (size_t len = 0; len < 70; len++) {
		t_vec v = ft_vec_new(sizeof(int));
		int expected[70];

		for (size_t i = 0; i < len; i++) {
			expected[i] = rand() % 40 - 20;
			CHECK(ft_vec_push(&v, &expected[i]));
		}
		qsort(expected, len, sizeof(int), compare_ints);
		ft_vec_sort(&v, compare_ints);
		check_ints(&v, expected, len);
		ft_vec_sort(&v, compare_ints);
		check_ints(&v, expected, len);
		ft_vec_free(&v);
	}
}

typedef struct s_person {
	char name[13];
	int age;
} t_person;

static int compare_people(const void *a, const void *b) {
	return strcmp(((const t_person *)a)->name, ((const t_person *)b)->name);
}

static void test_structs(void) {
	const t_person people[] = {{"Rui", 30}, {"Ana", 25}, {"Eva", 41}};
	t_vec v = ft_vec_new(sizeof(t_person));

	for (size_t i = 0; i < 3; i++)
		CHECK(ft_vec_push(&v, &people[i]));
	ft_vec_sort(&v, compare_people);
	CHECK_STR(((t_person *)ft_vec_get(&v, 0))->name, "Ana");
	CHECK_INT(((t_person *)ft_vec_get(&v, 1))->age, 41);
	CHECK_STR(((t_person *)ft_vec_get(&v, 2))->name, "Rui");
	ft_vec_free(&v);
}

int main(void) {
	RUN(test_push_pop);
	RUN(test_insert_remove);
	RUN(test_insert_own_item);
	RUN(test_failures_change_nothing);
	RUN(test_sort_matches_qsort);
	RUN(test_structs);
	return test_report("vec");
}
