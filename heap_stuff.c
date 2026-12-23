#include "philo.h"

static void	ft_heap_swap(t_heap_node *a, t_heap_node *b)
{
	t_heap_node	tmp;

	tmp = *a;
	*a = *b;
	*b = tmp;
}

/* Returns > 0 if `a` has lower priority than `b` (so `b` should rise). */
static int	ft_heap_compare(t_min_heap *heap, t_heap_node *a, t_heap_node *b)
{
	if (heap->scheduler == SCHED_MODE_EDF)
	{
		if (a->deadline != b->deadline)
			return ((a->deadline > b->deadline) ? 1 : -1);
	}
	if (a->request_seq != b->request_seq)
		return ((a->request_seq > b->request_seq) ? 1 : -1);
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
		if (ft_heap_compare(heap, &heap->nodes[parent],
				&heap->nodes[idx]) <= 0)
			break ;
		ft_heap_swap(&heap->nodes[parent], &heap->nodes[idx]);
		idx = parent;
	}
}

void	ft_heapify(t_min_heap *heap, int idx)
{
	int	left;
	int	right;
	int	smallest;

	while (1)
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

t_heap_node	ft_heap_pop(t_min_heap *heap)
{
	t_heap_node	root;

	if (heap == NULL || heap->size <= 0)
		return ((t_heap_node){-1, 0, 0});
	root = heap->nodes[0];
	heap->size -= 1;
	if (heap->size > 0)
	{
		heap->nodes[0] = heap->nodes[heap->size];
		ft_heapify(heap, 0);
	}
	return (root);
}

t_heap_node	ft_heap_peek(t_min_heap *heap)
{
	if (heap == NULL || heap->size == 0)
		return ((t_heap_node){-1, 0, 0});
	return (heap->nodes[0]);
}

int	ft_heap_contains(t_min_heap *heap, int coder_id)
{
	int	i;

	if (heap == NULL)
		return (0);
	i = 0;
	while (i < heap->size)
	{
		if (heap->nodes[i].coder_id == coder_id)
			return (1);
		i += 1;
	}
	return (0);
}

void	ft_heap_remove(t_min_heap *heap, int coder_id)
{
	int	i;
	int	idx;

	if (heap == NULL)
		return ;
	idx = -1;
	i = 0;
	while (i < heap->size)
	{
		if (heap->nodes[i].coder_id == coder_id)
		{
			idx = i;
			break ;
		}
		i += 1;
	}
	if (idx == -1)
		return ;
	heap->size -= 1;
	if (idx < heap->size)
	{
		heap->nodes[idx] = heap->nodes[heap->size];
		while (idx > 0 && ft_heap_compare(heap,
				&heap->nodes[(idx - 1) / 2], &heap->nodes[idx]) > 0)
		{
			ft_heap_swap(&heap->nodes[(idx - 1) / 2], &heap->nodes[idx]);
			idx = (idx - 1) / 2;
		}
		ft_heapify(heap, idx);
	}
}

void	ft_heap_destroy(t_min_heap *heap)
{
	if (heap == NULL)
		return ;
	free(heap->nodes);
	free(heap);
}
