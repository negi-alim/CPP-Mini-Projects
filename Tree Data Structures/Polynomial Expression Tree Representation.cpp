
#include <iostream>
#include <string>
#include <cctype>
using namespace std;

class Node {
public:
    union p1 {
        char coof;
        char var;
        Node* down;
    };

    p1* part1;
    char p2;             // Degree
    Node* p3;            // Right sibling
    char type;           // V: Variable, C: Coefficient, O: Operator
    char op;             // Operator character
    Node* child;          // First child

    Node() {
        part1 = new p1();
        p2 = '1';
        p3 = NULL;
        type = ' ';
        op = ' ';
        child = NULL;
    }
};

class process {
private:
    string expression;
    int pos;

    Node* makeOperator(char operation, Node* left, Node* right) {
        Node* node = new Node();

        node->type = 'O';
        node->op = operation;
        node->child = left;

        left->p3 = right;

        return node;
    }

    Node* parseExpression() {
        Node* left = parseTerm();

        while (pos < expression.length()) {
            char operation = expression[pos];

            if (operation != '+' && operation != '-')
                break;

            pos++;

            Node* right = parseTerm();
            left = makeOperator(operation, left, right);
        }

        return left;
    }

    Node* parseTerm() {
        Node* left = parseFactor();

        while (pos < expression.length()) {
            char ch = expression[pos];

            if (ch == ')' || ch == '+' || ch == '-')
                break;

            Node* right = parseFactor();
            left = makeOperator('*', left, right);
        }

        return left;
    }

    Node* parseFactor() {
        if (pos >= expression.length())
            return NULL;

        char ch = expression[pos];

        if (ch == '(') {
            pos++;

            Node* node = parseExpression();

            if (pos < expression.length() && expression[pos] == ')')
                pos++;

            return node;
        }

        if (isdigit(ch)) {
            Node* node = new Node();

            node->type = 'C';
            node->part1->coof = ch;

            pos++;
            return node;
        }

        if (ch >= 'a' && ch <= 'z') {
            Node* node = new Node();

            node->type = 'V';
            node->part1->var = ch;

            pos++;

            if (pos < expression.length() &&
                isdigit(expression[pos])) {
                node->p2 = expression[pos];
                pos++;
            }

            return node;
        }

        return NULL;
    }

public:
    Node* parse(string str) {
        expression = str;
        pos = 0;

        return parseExpression();
    }
};

void visit(Node* node, int level = 0) {
    while (node != NULL) {

        for (int i = 0; i < level; i++)
            cout << "  ";

        if (node->type == 'V') {
            cout << "Variable: "
                 << node->part1->var
                 << ", Degree: " << node->p2 << endl;
        }

        else if (node->type == 'C') {
            cout << "Coefficient: "
                 << node->part1->coof << endl;
        }

        else if (node->type == 'O') {
            cout << "Operator: "
                 << node->op << endl;

            visit(node->child, level + 1);
        }

        node = node->p3;
    }
}

void clearTree(Node* node) {
    while (node != NULL) {
        Node* next = node->p3;

        if (node->type == 'O')
            clearTree(node->child);

        delete node->part1;
        delete node;

        node = next;
    }
}

int main() {
    process obj1;
    string expression;

    cout << "Input rules:\n";
    cout << "- Use lowercase letters for variables.\n";
    cout << "- Write coefficients before variables (e.g. 5a).\n";
    cout << "- Write degrees after variables (e.g. a3 means a^3).\n";
    cout << "- Use parentheses for nested expressions.\n";
    cout << "- Use + and - for addition and subtraction.\n";
    cout << "- Multiplication can be written implicitly (e.g. ab).\n\n";

    cout << "Example: 5b+7(ac+c2)\n";
    cout << "Enter your expression: ";


    cin >> expression;

    Node* first = obj1.parse(expression);

    if (first == NULL) {
        cout << "Invalid expression." << endl;
        return 0;
    }

    cout << "\nExpression Tree:\n";
    visit(first);

    clearTree(first);

    return 0;
}
