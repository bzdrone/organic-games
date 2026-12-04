#include "Common.h"
#include "Tree.h"

Tree::Tree(void)
{
	classId = 'TREE';
	spriteName = "tree";
}

Object *CreateTree(void)
{
	return new Tree();
}
