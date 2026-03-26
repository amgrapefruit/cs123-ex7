#include "BST.h"
#include <stdio.h>
#include <stdlib.h>

// a recursive subroutine to display the BST in tree mode
void showTreeHelper(BST_NODE* node, int tabs){
	if(!node) return; // node is null, do nothing
	showTreeHelper(node->right, tabs + 1);
	for(int i=0; i<tabs; i++) printf("\t");
	printf("%d(%d)\n", node->key, node->height);
	showTreeHelper(node->left, tabs + 1);
}

void showTree(BST* B){
	showTreeHelper(B->root, 0);
}

// creates BST node
BST_NODE* createBSTNode(int key, BST_NODE* L, BST_NODE* R, BST_NODE* P) {

	// allocate pointer memory
	BST_NODE* node = (BST_NODE*) malloc(sizeof(BST_NODE));

	// initialize fields
	node->left = L;
	node->right = R;
	node->parent = P;

	node->key = key;
	node->height = 0;

	return node;
}

// creates an empty BST
BST* createBST(int max) {

	// allocate memory
	BST* bst = (BST*) malloc(sizeof(BST));

	// initialize fields
	bst->root = NULL;
	bst->maxSize = max;
	bst->size = 0;

	return bst;
}

// checks if BST is empty
int isEmpty(BST* B) {

	// null root means empty bst
	if (B->root == NULL) return 1;
	else return 0;
}

// check if BST is full
int isFull(BST* B) {

	// compare size to maxSize
	if (B->size == B->maxSize) return 1;
	else return 0;
}

// insert a node to bst
void insert(BST* B, BST_NODE* node) {

	// check if root node
	if (isEmpty(B)) {
		B->root = node; // new node is now the root
	}

	// check if BST is full
	else if (isFull(B)) {
		printf("\nERROR: Cannot insert node. BST is already full.\n");
		return;
	}

	else {

		// traverse the BST
		BST_NODE* temp = B->root;

		while(1) {

			// check if node already exists
			if (node->key == temp->key) {
				printf("\nERROR: Cannot insert node. Node already exists.\n");
				return;
			}

			// check if node key is less than temp key
			else if (node->key < temp->key) {

				// check if left child is null
				if (temp->left == NULL) {

					// add new node to left child
					temp->left = node;
					node->parent = temp;
					break;
				} 

				// traverse left
				else temp = temp->left;
			}

			// check if node key is greater than temp key
			else if (node->key > temp->key) {

				// check if right child is null
				if (temp->right == NULL) {

					// add new node to right child
					temp->right = node;
					node->parent = temp;
					break;
				} 

				// traverse right
				else temp = temp->right;
			}
		}
	}

	updateHeight(node);

	(B->size)++;
}

// search node in BST
BST_NODE* search(BST* B, int key) {

	// traverse BST
	BST_NODE* temp = B->root;

	while(temp != NULL) {

		// compare temp to key
		if (temp->key == key) return temp;

		// go left
		else if (key < temp->key) temp = temp->left;

		// go right
		else if (key > temp->key) temp = temp->right;
	}

	// node was not found
	if (temp == NULL) return NULL;
}

// recursive function for preorder traversal
void preorderTraverse(BST_NODE* node) {

	// check if node is null
	if (node != NULL) {
		printf("%i -> ", node->key);
		preorderTraverse(node->left);
		preorderTraverse(node->right);
	}
}

// print preorder traversal of BST
void preorderWalk(BST* B) {

	// print root
	preorderTraverse(B->root);
	printf("END");
}

// recursive function for preorder traversal
void inorderTraverse(BST_NODE* node) {

	// check if node is null
	if (node != NULL) {
		inorderTraverse(node->left);

		// formatting
		printf("%i -> ", node->key);
		
		inorderTraverse(node->right);
	}
}

// print inorder traversal of BST
void inorderWalk(BST* B) {

	// print root
	inorderTraverse(B->root);
	printf("END");
}

// recursive function for preorder traversal
void postorderTraverse(BST_NODE* node) {

	// check if node is null
	if (node != NULL) {
		postorderTraverse(node->left);
		postorderTraverse(node->right);

		// formatting
		printf("%i -> ", node->key);
	}
}

// print postorder traversal of BST
void postorderWalk(BST* B) {

	// print root
	postorderTraverse(B->root);
	printf("END");
}

// find minimum node given a tree/subtree
BST_NODE* minimum(BST_NODE* node) {
	
	// find the farthest left child of node
	BST_NODE* pointer = node;

	while (pointer->left != NULL) pointer = pointer->left;

	return pointer;
}

// find maximum node given a tree/subtree
BST_NODE* maximum(BST_NODE* node) {

	// find the farthest right child of node
	BST_NODE* pointer = node;

	while (pointer->right != NULL) pointer = pointer->right;

	return pointer;
}

// find successor of BST node
BST_NODE* successor(BST_NODE* node) {

	// find minimum node in right child subtree
	if (node->right != NULL) return minimum(node->right);

	// find first ancestor greater than node
	BST_NODE* child = node;
	BST_NODE* parent = node->parent;

	while (parent != NULL && child == parent->right) {
		child = parent;
		parent = parent->parent;
	}

	return parent;
}

// delete a node from bst
int delete(BST* B, int key) {

	// find node
	BST_NODE* node = search(B, key);
	BST_NODE* temp = NULL;
	BST_NODE* height_pointer = NULL;

	if (node == NULL) {
		printf("\nERROR: key and node does not exist!\n");
		return -1; // key not found
	}

	// check for children
	// CASE 3: node has two children
	if (node->left != NULL && node->right != NULL) {
		
		// find successor
		int successor_key = (successor(node))->key;

		delete(B, successor_key);
		node->key = successor_key; // update node key
		return successor_key;
	}

	// CASE 1: node has no children
	if (node->left == NULL && node->right == NULL) {

		// node  is not root
		if (node != B->root) {
			temp = node->parent;
			// determine which child of parent the node is
			if (temp->left == node) temp->left = NULL; // node is left child
			else temp->right = NULL; // node is right child

			// update height if necessary
			if (temp->left == NULL && temp->right == NULL) {
				temp->height = 0;
				height_pointer = temp;
				
				// update heights
				updateHeight(temp);
			}
		}

		else B->root = NULL;
	}

	// CASE 2: node has one child
	if (node->left != NULL || node->right != NULL) {

		// find node's sole child
		if (node->left == NULL) temp = node->right;
		else temp = node->left;

		// node is not root
		if (B->root != node) {
			// determine which child of parent the node is
			if (node->parent->left == node) node->parent->left = temp; // node is left child
			else node->parent->right = temp; // node is right child

			temp->parent = node->parent;
			height_pointer = temp;
				
			updateHeight(temp);
		} 

		else B->root = temp;
	}

	int return_key = node->key;
	free(node);
	(B->size)--;
	return return_key;
}

// clear bst
void clear(BST* B) {

	// delete root repeatedly until it points to null
	while (B->root != NULL) delete(B, B->root->key);
}

// check height of Node
int heightOf(BST_NODE *child) {
	return child->height;
}

// update height of node
void updateHeight(BST_NODE* node) {

	// node is root
	if (node->parent == NULL) return;

	BST_NODE* parent = node->parent;

	// check if necessary to update

	// CASE 1: child height is equal to parent
	// from addition
	if (node->height + 1 > parent->height) {

		(parent->height)++;
		updateHeight(parent); 
	}

	// CASE 2: child height is less than at least 2 than parent's
	// can be an error from deletion
	if (node->height + 1 < parent->height) {

		// check if a sibling exist
		if (parent->left != NULL && parent->right != NULL) {

			// check if a child's height is exactly 1 less than parent
			// if so, return because heights are correct
			if (parent->left->height + 1 == parent->height ||
				parent->right->height + 1 == parent->height) return;
		}

		(parent->height)--;
		updateHeight(parent);
	}
}