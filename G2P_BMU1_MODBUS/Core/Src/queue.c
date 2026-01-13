/*
 * queue.c
 *
 *  Created on: Dec 24, 2023
 *      Author: User
 */

#include "stdint.h"
#include "stdio.h"
#include "queue.h"

QUEUE Q;

void queue_clear(void)
{
	Q.head = 0;
	Q.tail = 0;
	for(uint16_t i = 0; i<QUEUE_MAX_SIZE; i++)
	{
		Q.ar[i] = 0;
	}
}

uint8_t queue_empty(QUEUE q)
{
	if(q.head == q.tail)
		return 1;
	return 0;
}


void enqueue(QUEUE *q, Main_status status)
{
	q->ar[q->head++] = status;
	q->head = q->head % QUEUE_MAX_SIZE;
}

Main_status dequeue(QUEUE *q)
{
	Main_status data_q;
	if(queue_empty(*q))
	{
		return IDEL_STATE;
	}

	data_q = q->ar[q->tail++];
	q->tail = q->tail % QUEUE_MAX_SIZE;
	return data_q;
}
