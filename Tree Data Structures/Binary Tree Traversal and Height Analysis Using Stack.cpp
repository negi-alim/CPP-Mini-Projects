
#include <iostream>

using namespace std;

class Node {
public:
	Node(Node* leftChild, Node* rightChild, int nodeValue)
		: right(rightChild), left(leftChild), value(nodeValue) {}

	int value;
	Node* right;
	Node* left;
};

class Stack {
public:
	int length;
	Node* list[20];

	Stack() {
		length = 0;
	}

	void push(Node* node) {
		if (length > 19) {
			cout << "\nError: Stack is full.\n";
		} else {
			list[length] = node;
			length++;
		}
		cout << "\nCurrent stack size: " << length;
	};

	Node* pop() {
		if (length == 0) {
			return NULL;
		}
		length--;
		return list[length];
	};
};

// Stores the visited nodes during tree traversal.
Stack tree;

// Visits all nodes using a recursive traversal.
void visit(Node* node) {
	if (node != NULL) {
		// Add the current node to the stack.
		// cout << node->value << "-";
		tree.push(node);

		// Visit the left and right subtrees.
		visit(node->left);
		visit(node->right);
	}
}

// Calculates the height of the binary tree recursively.
int heightCalc(Node* node) {
	if (node == NULL) {
		return 0;
	}

	int leftHeight = heightCalc(node->left);
	int rightHeight = heightCalc(node->right);

	if (rightHeight >= leftHeight) {
		return rightHeight + 1;
	}
	return leftHeight + 1;
};

int main() {
	// Create a binary tree with six nodes.
	Node* root = new Node(
		new Node(
			new Node(
				NULL,
				NULL,
				4
			),
			new Node(
				NULL,
				NULL,
				5
			),
			2
		),
		new Node(
			NULL,
			new Node(NULL, NULL, 6),
			3
		),
		1
	);

	cout << "========================================\n";
	cout << "       BINARY TREE ANALYSIS\n";
	cout << "========================================\n\n";

	cout << "1. BINARY TREE STRUCTURE\n\n";
	cout << "              1\n";
	cout << "             / \\\n";
	cout << "            2   3\n";
	cout << "           / \\   \\\n";
	cout << "          4   5   6\n\n";

	cout << "2. TREE TRAVERSAL\n\n";
	cout << "Traversal method: Preorder (Root - Left - Right)\n";
	cout << "Visiting nodes and adding them to the stack...\n";

	visit(root);

	cout << "\n\nTraversal completed successfully.\n\n";

	cout << "3. TREE STATISTICS\n\n";
	cout << "Total number of nodes: " << tree.length << endl;
	cout << "Tree height: " << heightCalc(root) << endl;

	cout << "\n4. TRAVERSAL RESULT\n\n";
	cout << "Preorder traversal sequence: ";

	for (int i = 0; i < tree.length; i++) {
		cout << tree.list[i]->value;
		if (i < tree.length - 1) {
			cout << " -> ";
		}
	}

	cout << "\n\n========================================\n";
	cout << "             END OF REPORT\n";
	cout << "========================================\n";
}
