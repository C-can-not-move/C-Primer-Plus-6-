/* tree.c -- 树的支持函数 */
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include "tree.h"
/* 局部数据类型 */
typedef struct pair {
	Trnode* parent;
	Trnode* child;
} Pair;/* 这个结构用来返回一个节点和它的父节点的地址 */
/* 局部函数的原型 */
static Trnode* MakeNode(const Item* pi);
static bool ToLeft(const Item* i1, const Item* i2);
static bool ToRight(const Item* i1, const Item* i2);
static void AddNode(Trnode* new_node, Trnode* root);
static void InOrder(const Trnode* root, void(*pfun)(Item item));
static Pair SeekItem(const Item* pi, const Tree* ptree);
static void DeleteNode(Trnode** ptr);
static void DeleteAllNodes(Trnode* ptr);
/* 函数定义 */
// 初始化树为一个空树
void InitializeTree(Tree* ptree)
{
	ptree->root = NULL;
	ptree->size = 0;
}
// 判断树是否为空
bool TreeIsEmpty(const Tree* ptree)
{
	if (ptree->root == NULL)
		return true;
	else
		return false;
}
// 判断树是否已满（达到最大项数）
bool TreeIsFull(const Tree* ptree)
{
	if (ptree->size == MAXITEMS)
		return true;
	else
		return false;
}
// 返回树中项的数量
int TreeItemCount(const Tree* ptree)
{
	return ptree->size;
}
// 向树中添加一个项，成功返回true，失败返回false
bool AddItem(const Item* pi, Tree* ptree)
{
	Trnode* new_node;
	if (TreeIsFull(ptree))
	{
		fprintf(stderr, "Tree is full\n");
		return false;/* 提前返回  */
	}
	if (SeekItem(pi, ptree).child != NULL)
	{
		fprintf(stderr, "Attempted to add duplicate item\n");
		return false;/* 提前返回  */
	}
	new_node = MakeNode(pi);  /* 指向新节点 */
	if (new_node == NULL)
	{
		fprintf(stderr, "Couldn't create node\n");
		return false;/* 提前返回  */
	}
	/* 成功创建了一个新节点 */
	ptree->size++;
	if (ptree->root == NULL)/* 情况1：树为空 */
		ptree->root = new_node;/* 新节点为树的根节点 */
	else/* 情况2：树不为空*/
		AddNode(new_node, ptree->root);/* 在树中添加新节点 */
	return true;/* 成功返回 */
}
// 判断某项是否在树中
bool InTree(const Item* pi, const Tree* ptree)
{
	return (SeekItem(pi, ptree).child == NULL) ? false : true;
}
// 从树中删除一个项，成功返回true，失败返回false
bool DeleteItem(const Item* pi, Tree* ptree)
{
	Pair look;
	look = SeekItem(pi, ptree);
	if (look.child == NULL)
		return false;
	if (look.parent == NULL)
		DeleteNode(&ptree->root);/* 删除根节点项 */
	else if (look.parent->left == look.child)
		DeleteNode(&look.parent->left);
	else
		DeleteNode(&look.parent->right);
	ptree->size--;
	return true;
}
// 对树中的每一项执行pfun指向的函数
void Traverse(const Tree* ptree, void(*pfun)(Item item))
{
	if (ptree != NULL)
		InOrder(ptree->root, pfun);
}
// 删除树中的所有项
void DeleteAll(Tree* ptree)
{
	if (ptree != NULL)
		DeleteAllNodes(ptree->root);
	ptree->root = NULL;
	ptree->size = 0;
}
/* 局部函数 */
// 中序遍历树，对每个节点调用pfun
static void InOrder(const Trnode* root, void(*pfun)(Item item))
{
	if (root != NULL)
	{
		InOrder(root->left, pfun);
		(*pfun)(root->item);
		InOrder(root->right, pfun);
	}
}
// 递归删除所有节点
static void DeleteAllNodes(Trnode* root)
{
	Trnode* pright;
	if (root != NULL)
	{
		pright = root->right;
		DeleteAllNodes(root->left);
		free(root);
		DeleteAllNodes(pright);
	}
}
// 在树中添加新节点
static void AddNode(Trnode* new_node, Trnode* root)
{
	if (ToLeft(&new_node->item, &root->item))
	{
		if (root->left == NULL)/* 空子树 */
			root->left = new_node;
		else
			/* 把节点添加到此处 */
			AddNode(new_node, root->left); /* 否则处理该子树 */
	}
	else if (ToRight(&new_node->item, &root->item))
	{
		if
			(root->right == NULL)
			root->right = new_node;
		else
			AddNode(new_node, root->right);
	}
	else
	{
		fprintf(stderr, "location error in AddNode()\n");
		exit(1);
	}
}
// 判断i1是否应该在i2左侧
static bool ToLeft(const Item* i1, const Item* i2)/* 如果 i1 在 i2 之前，返回 true */
{
	int comp1;
	if((comp1 = strcmp(i1->petname, i2->petname)) < 0)
		return true;
	else if (comp1 == 0 && strcmp(i1->petkind, i2->petkind) < 0)
		return true;
	else
		return false;
}
// 判断i1是否应该在i2右侧
static bool ToRight(const Item* i1, const Item* i2)/* 如果 i1 在 i2 之后，返回 true */
{
	int comp1;
	if((comp1 = strcmp(i1->petname, i2->petname) > 0))
		return true;
	else if (comp1 == 0 &&
		strcmp(i1->petkind, i2->petkind) > 0)
		return true;
	else
		return false;
}
// 创建一个新节点，内容为pi
static Trnode* MakeNode(const Item* pi)
{
	Trnode* new_node;
	new_node = (Trnode*)malloc(sizeof(Trnode));
	if (new_node != NULL)
	{
		new_node->item = *pi;
		new_node->left = NULL;
		new_node->right = NULL;
	}
	return new_node;
}
// 在树中查找pi，返回父节点和目标节点
static Pair SeekItem(const Item* pi, const Tree* ptree)
{
	Pair look;
	look.parent = NULL;
	look.child = ptree->root;
	if (look.child == NULL)
		return look;
	while (look.child != NULL)
	{
		if (ToLeft(pi, &(look.child->item)))	
		{
			look.parent = look.child;
			look.child = look.child->left;
		}
		else if (ToRight(pi, &(look.child->item)))
		{
			look.parent = look.child;
			look.child = look.child->right;
		}
		else
			break;
	}
	return look;
}
// 删除指定节点
static void DeleteNode(Trnode** ptr)
/* ptr 是指向目标节点的父节点指针成员的地址 */
{
	Trnode* temp;
	if ((*ptr)->left == NULL)
	{
		temp = *ptr;
		*ptr = (*ptr)->right;
		free(temp);
	}
	else if ((*ptr)->right == NULL)
	{
		temp = *ptr;
		*ptr = (*ptr)->left;
		free(temp);
	}
	else
	{
		for (temp = (*ptr)->left; temp->right != NULL; temp = temp->right)
			continue;
		temp->right = (*ptr)->right;
		temp = *ptr;
		*ptr = (*ptr)->left;
		free(temp);
	}
}