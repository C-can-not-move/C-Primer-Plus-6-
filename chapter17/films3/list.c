/* list.c -- 支持链表操作的函数 */
#include <stdio.h>
#include <stdlib.h>
#include "list.h"

// 拷贝一个Item到节点的静态辅助函数
static void CopyToNode(Item item, Node* pnode);

// 初始化链表，将链表指针设为NULL
void InitializeList(List* plist)
{
	*plist = NULL;/* 使链表指针指向空(指针的值为空) */
}

// 判断链表是否为空
bool ListIsEmpty(const List* plist)
{
	if (*plist == NULL)
		return true;
	else
		return false;
}

// 判断链表是否已满（尝试分配新节点判断内存是否耗尽）
bool ListIsFull(const List* plist)
{
	Node* pt;
	bool full;
	pt = (Node*)malloc(sizeof(Node));
	if (pt == NULL)
		full = true;
	else
		full = false;
	free(pt);
	return full;
}

// 统计链表中的节点数量
unsigned int ListItemCount(const List* plist)
{
	unsigned int count = 0;
	Node* pnode = *plist;
	while (pnode != NULL)
	{
		++count;
		pnode = pnode->next;
	}
	return count;
}

// 向链表末尾添加一个元素
bool AddItem(Item item, List* plist)
{
	Node* pnew;
	Node* scan = *plist;
	pnew = (Node*)malloc(sizeof(Node));
	if (pnew == NULL)// 内存分配失败
		return false;
	CopyToNode(item, pnew);
	pnew->next = NULL;
	if (scan == NULL)
		*plist = pnew;
	else
	{
		while (scan->next != NULL)
			scan = scan->next;
		scan->next = pnew;
	}
	return true;
}

// 遍历链表，对每个元素执行pfun指向的函数
void Traverse(const List* plist, void(*pfun)(Item item))
{
	Node* pnode = *plist;
	while (pnode != NULL)
	{
		(*pfun)(pnode->item);
		pnode = pnode->next;
	}
}

// 释放链表中所有节点
void EmptyTheList(List* plist)
{
	Node* psave;
	while (*plist != NULL)
	{
		psave = (*plist)->next;
		free(*plist);
		*plist = psave;
	}
}

// 拷贝结构体Item到节点的静态辅助函数
static void CopyToNode(Item item, Node* pnode)
{
	pnode->item = item; /* 拷贝结构 */
}