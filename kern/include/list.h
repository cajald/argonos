/*
 * list.h -- linked list implementation
 */

#ifndef LIST_H
#define LIST_H

#include <stddef.h> /* for offsetof */

typedef struct list List;

struct list
{
        List* next;
        List* prev;
};

#define container_of(ptr, type, member) \
	((type*)((char*)(ptr) - offsetof(type, member)))
#define list_entry(ptr, type, member) \
	container_of(ptr, type, member)

#define list_init(list) do { \
	(list)->next = (list); \
	(list)->prev = (list); \
} while (0)

#define list_empty(head) ((head)->next == (head))

static inline void
list_insert(List* prev, List* next, List* node)
{
        node->next = next;
        node->prev = prev;
        prev->next = node;
        next->prev = node;
}

static inline void
list_push_front(List* head, List* node)
{
        list_insert(head, head->next, node);
}

static inline void
list_push_back(List* head, List* node)
{
        list_insert(head->prev, head, node);
}

static inline void
list_remove(List* node)
{
        node->prev->next = node->next;
        node->next->prev = node->prev;
        list_init(node);
}

#define list_first_entry(head, type, member) \
	list_entry((head)->next, type, member)

#define list_last_entry(head, type, member) \
	list_entry((head)->prev, type, member)

#define list_foreach(pos, head) \
	for (pos = (head)->next; pos != (head); pos = pos->next)

/* like list_foreach but for containing structures */
#define list_for_each_entry(pos, head, member, type) \
        for (List *_node = (head)->next; \
             _node != (head) && \
             (pos = list_entry(_node, type, member), 1); \
             _node = _node->next)

#endif /* LIST_H */

