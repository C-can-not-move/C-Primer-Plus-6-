/* tree.h -- 二叉查找数 */
/* 树中不允许有重复的项 */
#ifndef _TREE_H_
#define _TREE_H_
#include <stdbool.h>
/* 根据具体情况重新定义 Item */
#define SLEN 20
typedef struct item
{
	char petname[SLEN];
	char petkind[SLEN];
} Item;
#define MAXITEMS 10
typedef struct trnode
{
	Item item;
	struct trnode* left;
	/* 指向左分支的指针 */
	struct trnode* right; /* 指向右分支的指针 */
} Trnode;
typedef struct tree
{
	Trnode* root;
	int size;
} Tree;

// 初始化树为一个空树
void InitializeTree(Tree* ptree);

// 判断树是否为空
bool TreeIsEmpty(const Tree* ptree);

// 判断树是否已满（达到最大项数）
bool TreeIsFull(const Tree* ptree);

// 返回树中项的数量
int TreeItemCount(const Tree* ptree);

// 向树中添加一个项，成功返回true，失败返回false
bool AddItem(const Item* pi, Tree* ptree);

// 判断某项是否在树中
bool InTree(const Item* pi, const Tree* ptree);

// 从树中删除一个项，成功返回true，失败返回false
bool DeleteItem(const Item* pi, Tree* ptree);

// 对树中的每一项执行pfun指向的函数
void Traverse(const Tree* ptree, void(*pfun)(Item item));

// 删除树中的所有项
void DeleteAll(Tree* ptree);
#endif