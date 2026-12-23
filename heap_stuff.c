#include "philo.h"

static void	ft_heap_swap(t_heap_node *a, t_heap_node *b)
{
	t_heap_node	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

static int	ft_heap_cmp(t_min_heap *heap, t_heap_node *a, t_heap_node *b)
{
	if (heap->scheduler == SCHED_MODE_EDF && a->deadline != b->deadline)
		return ((a->dealine > b->deadline) * 1 + \
			(b->deadline > a->deadline) * -1);
	if (a->request_seq != b->request_seq)
		return ((a->request_seq > b->request_sec) * 1 + \
				(b->request_seq > a->request_sec) * -1);
	return (0);
}

t_min_heap	*ft_heap_create(int capacity, int scheduler)
{
	t_min_heap	*heap;

	if (capacity <= 0)
		return (NULL);
	heap = malloc(sizeof(t_min_heap));
	if (heap == NULL)
		return (NULL);
	heap->nodes = malloc(sizeof(t_heap_node) * (size_t)capacity);
	if (heap->nodes == NULL)
	{
		free(heap);
		return (NULL);
	}
	heap->size = 0;
	heap->capacity = capacity;
	heap->scheduler = scheduler;
	return (heap);
}

void	ft_heap_push(t_min_heap *heap, int coder_id, size_t deadline,
			size_t request_seq)
{
	int	idx;
	int	parent;

	if (heap == NULL || heap->size >= heap->capacity)
		return ;
	idx = heap->size;
	heap->nodes[idx].coder_id = coder_id;
	heap->nodes[idx].deadline = deadline;
	heap->nodes[idx].request_seq = request_seq;
	heap->size += 1;
	while (idx > 0)
	{
		parent = (idx - 1) / 2;
		if (ft_heap_cmp(heap, &heap->nodes[parent],
				&heap->nodes[idx]) <= 0)
			break ;
		ft_heap_swap(&heap->nodes[parent], &heap->nodes[idx]);
		idx = parent;
	}
}

void	ft_heap_sift(t_min_heap *heap, int idx)
{
	int	left;
	int	right;
	int	smallest;

	while (42)
	{
		left = 2 * idx + 1;
		right = 2 * idx + 2;
		smallest = idx;
		if (left < heap->size && ft_heap_compare(heap,
				&heap->nodes[smallest], &heap->nodes[left]) > 0)
			smallest = left;
		if (right < heap->size && ft_heap_compare(heap,
				&heap->nodes[smallest], &heap->nodes[right]) > 0)
			smallest = right;
		if (smallest == idx)
			break ;
		ft_heap_swap(&heap->nodes[idx], &heap->nodes[smallest]);
		idx = smallest;
	}
}
