/*
Name: Aaron Michael M. Ariedo
Section: CMSC 123 D-1L
Exercise 7
*/

#include "AVL.h"
#include <stdio.h>
#include <stdlib.h>

/* ADD your functions here
*/
// given a root node, rotate avl tree to the left
void leftRotate(AVL *A, AVL_NODE *node) {

	AVL_NODE *new_root = NULL;

	// CASE 1: root node has no left child
	if (node->left == NULL) {

		// CASE 1a: subtree only has right children
		if (node->right->right != NULL) {
			new_root = node->right;
			node->right = NULL;

			node->height = node->height - 2;
		}

		// CASE 1b: inserted node is a left child
		else {
			new_root = node->right->left;
			node->right->left = NULL;
			new_root->right = node->right;
			new_root->left = node;
			node->right = NULL;
			
			// update parent and heights
			new_root->right->parent = new_root;

			node->height = node->height - 2;
			(new_root->height)++;
			(new_root->right->height)--;
		}

		// update new root parent accordingly
		if (A->root == node) {
			new_root->parent = NULL;
			A->root = new_root;
		} 
		
		// attach new root to correct parent
		else {
			new_root->parent = node->parent;
			printf("node: %d, parent: %d\n", node->key, node->parent->key);
			if (node->parent->right = node) node->parent->right = new_root;
			else node->parent->left = new_root;
		}

		node->parent = new_root;
		new_root->left = node;
		updateHeight(new_root);
	}

	// CASE 2: imbalanced at root, root has children
	else {
		// right leaning avl tree
		new_root = node->right;

		// exchange children
		node->right = new_root->left;
		new_root->left = node;

		A->root = new_root;
		new_root->parent = NULL;
		new_root->left->parent = new_root;
		new_root->right->parent = new_root;
		node->height = node->height - 2;
		
		node->right->parent = node;
	}
}

// given a root node, rotate avl tree to the right
void rightRotate(AVL *A, AVL_NODE *node) {
	AVL_NODE *new_root = NULL;

	// CASE 1: root node has no right child
	if (node->right == NULL) {

		// CASE 1a: subtree only has left children
		if (node->left->left != NULL) {
			new_root = node->left;
			node->left = NULL;

			node->height = node->height - 2;
		}

		// CASE 1b: inserted node is a right child
		else {
			new_root = node->left->right;
			node->left->right = NULL;
			new_root->left = node->left;
			new_root->right = node;
			node->left = NULL;
			
			// update parent and heights
			new_root->left->parent = new_root;

			node->height = node->height - 2;
			(new_root->height)++;
			(new_root->left->height)--;
		}

		// update new avl root parent accordingly
		if (A->root == node) {
			new_root->parent = NULL;
			A->root = new_root;
		} 
		
		// attach new root to correct parent
		else {
			new_root->parent = node->parent;
			printf("node: %d, parent: %d\n", node->key, node->parent->key);
			if (node->parent->right = node) node->parent->right = new_root;
			else if (node->parent->left = node) node->parent->left = new_root;
		}

		node->parent = new_root;
		new_root->right = node;
		updateHeight(new_root);
	}

	// CASE 2: imbalanced at root, root has children
	else {
		// left leaning avl tree
		new_root = node->left;

		// exchange children
		node->left = new_root->right;
		new_root->right = node;

		A->root = new_root;
		new_root->parent = NULL;
		new_root->right->parent = new_root;
		new_root->left->parent = new_root;
		node->height = node->height - 2;
		
		node->left->parent = node;
	}
}

void AVLInsert(AVL *A, AVL_NODE *node) {

	// do normal bst insert
	insert(A, node);

	// check if balanced
	AVL_NODE *root = A->root;

	if (A->size < 3) return; // just insert when size < 3

	// imbalanced at subtree (grandparent)
	AVL_NODE *grandparent = node->parent->parent;
	if (grandparent != NULL) {

		// left child of grandparent does not exist
		if (grandparent->left == NULL) {
			leftRotate(A, grandparent);
			return;
		}

		// right child of grandparent does not exist
		else if (grandparent->right == NULL) {
			rightRotate(A, grandparent);
			return;
		}

	}

	// imbalanced at root
	// right leaning
	if (root->left->height + 1 < root->right->height) {
		leftRotate(A, root);
	}

	// left leaning
	else if (root->right->height + 1 < root->left->height) {
		rightRotate(A, root);
	}
}

// DO NOT CHANGE ANYTHING FROM HERE BELOW
AVL_NODE * createAVLNode(int key){
    return createBSTNode(key, NULL, NULL, NULL);
}

AVL * createAVL(int max){
    return createBST(max);
}

int main(){

	char command;
	int key, result, size;

	scanf("%d", &size); 

	AVL *A = createAVL(size);
	AVL_NODE* node;
	while(1){
		scanf(" %c", &command);

		switch(command){
			case '+':
				scanf("%d", &key);
				printf("Inserting key: %d\n", key);
				AVLInsert(A, createAVLNode(key));
				break;
			case 'P':
				printf("Tree (rotated +90 degrees): \n");
				showTree(A);
				printf("\n");
				break;
			case 'Q':
				return 0;
            default:
                printf("Unknown command %c\n", command);
       }
    }
}
