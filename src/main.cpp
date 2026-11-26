#include <iostream>
#include "BTS.h"
using namespace std;

int main()
{
    Tree t;

    t.add(50);
    t.add(40);
    t.add(30);
    t.add(45);
    t.add(60);
    t.add(70);
    t.add(65);

    cout << "Original Tree: ";
    t.displayLDR();

    cout << "DFS Height: " << t.getHeightDFS() << endl;
    cout << "BFS Height: " << t.getHeightBFS() << endl;

    // Delete leaf
    t.removeNode(30);

    cout << "\nAfter deleting 30: ";
    t.displayLDR();

    // Delete node with one child
    t.removeNode(60);

    cout << "After deleting 60: ";
    t.displayLDR();

    // Delete node with two children
    t.removeNode(40);

    cout << "After deleting 40: ";
    t.displayLDR();

    // Delete root
    t.removeNode(50);

    cout << "After deleting root (50): ";
    t.displayLDR();

    cout << "\nDFS Height: " << t.getHeightDFS() << endl;
    cout << "BFS Height: " << t.getHeightBFS() << endl;

    return 0;
}