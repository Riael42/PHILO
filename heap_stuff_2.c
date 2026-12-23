#include "philo.h"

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
		while (idx > 0 && ft_heap_cmp(heap,
				&heap->nodes[(idx - 1) / 2], &heap->nodes[idx]) > 0)
		{
			ft_heap_swap(&heap->nodes[(idx - 1) / 2], &heap->nodes[idx]);
			idx = (idx - 1) / 2;
		}
		ft_heap_sift(heap, idx);
	}
}

void	ft_heap_destroy(t_min_heap *heap)
{
	if (heap == NULL)
		return ;
	free(heap->nodes);
	free(heap);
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
		ft_heap_sift(heap, 0);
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
                   
