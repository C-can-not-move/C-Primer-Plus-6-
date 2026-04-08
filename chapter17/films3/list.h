/* list.h -- 简单链表类型的头文件 */
/* 特定程序的声明 */
#ifndef LIST_H_
#define LIST_H_
#include <stdbool.h> /* C99特性 */
/* 储存电影名的数组大小 */
#define TSIZE 45
/* 一般类型定义 */
struct film
{
	char title[TSIZE];
	int rating;
};
typedef struct film Item;
typedef struct node
{
	Item item;
	struct node* next;
} Node;
typedef Node* List;
// 初始化链表
void InitializeList(List * plist);

// 判断链表是否为空
bool ListIsEmpty(const List * plist);

// 判断链表是否已满（通常用于内存分配失败的情况）
bool ListIsFull(const List * plist);

// 统计链表中的节点数量
unsigned int ListItemCount(const List* plist);

// 向链表末尾添加一个元素
bool AddItem(Item item, List * plist);

// 遍历链表，对每个元素执行pfun指向的函数
void Traverse(const List * plist, void(*pfun)(Item item));

// 释放链表中所有节点
void EmptyTheList(List * plist);
#endif