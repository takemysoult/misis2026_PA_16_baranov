#include <iostream>
#include "tree.h"

using namespace std;

int main()
{
	setlocale(LC_ALL, "Russian");
	tree *root = get_tree(10);
	print_tree(root);
	cout << "Количество листьев: " << leaves_count(root) << endl;
	delete_tree(root);

	return 0;
}