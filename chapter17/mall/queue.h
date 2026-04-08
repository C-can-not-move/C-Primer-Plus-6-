/* queue.h -- Queue的接口 */
#ifndef _QUEUE_H_
#define _QUEUE_H_
#include <stdbool.h>
#define MAXQUEUE 10
// 在这里插入Item类型的定义，例如
typedef struct item
{
	long arrive;/* 一位顾客加入队列的时间 */
	int processtime; /* 该顾客咨询时花费的时间 */
} Item;
typedef struct node
{
	Item item;
	struct node* next;
} Node;

typedef struct queue
{
	Node* front; /* 指向队列首项的指针  */
	Node* rear; /* 指向队列尾项的指针  */
	int items;
} Queue;

// 初始化队列
void InitializeQueue(Queue* pq);
// 判断队列是否已满
bool QueueIsFull(const Queue* pq);
// 判断队列是否为空
bool QueueIsEmpty(const Queue* pq);
// 返回队列中的项数
int QueueItemCount(const Queue* pq);
// 向队列尾部添加项
bool EnQueue(Item item, Queue* pq);
// 从队列头部删除项
bool DeQueue(Item* pitem, Queue* pq);
// 清空队列
void EmptyTheQueue(Queue* pq);

#endif