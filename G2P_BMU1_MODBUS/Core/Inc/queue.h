/*
 * queue.h
 *
 *  Created on: Dec 24, 2023
 *      Author: User
 */

#ifndef INC_QUEUE_H_
#define INC_QUEUE_H_

#include "stdint.h"
#include "stdio.h"
#include "Task.h"


#define QUEUE_MAX_SIZE 0xff

typedef struct queue{
	uint8_t head;
	uint8_t tail;
	uint8_t ar[QUEUE_MAX_SIZE];
}QUEUE;

extern QUEUE Q;

void queue_clear(void);
uint8_t queue_empty(QUEUE q);
void enqueue(QUEUE *q, Main_status status);
Main_status dequeue(QUEUE *q);
#endif /* INC_QUEUE_H_ */
