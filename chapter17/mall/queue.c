/* queue.c -- Queue类型的实现 */
#include <stdio.h>
#include <stdlib.h>
#include "queue.h"
/* 局部函数 */
// 将Item复制到节点
static void CopyToNode(Item item, Node* pn);
// 将节点内容复制到Item
static void CopyToItem(Node* pn, Item* pi);

// 初始化队列
void InitializeQueue(Queue* pq)
{
	pq->front = pq->rear = NULL;
	pq->items = 0;
}

// 判断队列是否已满
bool QueueIsFull(const Queue* pq)
{
	return pq->items == MAXQUEUE;
}

// 判断队列是否为空
bool QueueIsEmpty(const Queue* pq)
{
	return pq->items == 0;
}

// 返回队列中的项数
int QueueItemCount(const Queue* pq)
{
	return pq->items;
}

// 向队列尾部添加项，成功返回true，失败返回false
bool EnQueue(Item item, Queue* pq)
{
	Node* pnew;
	if (QueueIsFull(pq))
		return false;
	pnew = (Node*)malloc(sizeof(Node));
	if (pnew == NULL)
	{
		fprintf(stderr, "Unable to allocate memory!\n");
		exit(1);
	}
	CopyToNode(item, pnew);
	pnew->next = NULL;
	if (QueueIsEmpty(pq))
		pq->front = pnew;
	else
		pq->rear->next = pnew;
	pq->rear = pnew;
	pq->items++;
	return true;
}

// 从队列头部删除项，并将其值存入pitem，成功返回true，失败返回false
bool DeQueue(Item * pitem, Queue * pq)
{
	Node* pt;
	if(QueueIsEmpty(pq))
		return false;
	CopyToItem(pq->front, pitem);
	pt = pq->front;
	pq->front = pq->front->next;
	free(pt);
	pq->items--;
	if(pq->items == 0)
		pq->rear = NULL;
	return true;
}

/* 清空队列，移除所有项 */
void EmptyTheQueue(Queue* pq)
{
	Item dummy;
	while (!QueueIsEmpty(pq))
		DeQueue(&dummy, pq);
}

/* 局部函数 */
// 将Item复制到节点
static void CopyToNode(Item item, Node* pn)
{
	pn->item = item;
}
// 将节点内容复制到Item
static void CopyToItem(Node* pn, Item* pi)
{
	*pi = pn->item;
}