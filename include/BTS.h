#include <iostream>
#include <queue>
#include <algorithm>

using namespace std;

class NodeTree
{
public:
    int data;
    NodeTree* left;
    NodeTree* right;

    NodeTree(int data)
    {
        this->data = data;
        left = NULL;
        right = NULL;
    }
};

class Tree
{
    NodeTree* root;

    NodeTree* getNodeByData(int data)
    {
        NodeTree* current = root;

        while (current != NULL)
        {
            if (data == current->data)
                return current;

            else if (data > current->data)
                current = current->right;

            else
                current = current->left;
        }

        return NULL;
    }

    void displayLDR(NodeTree* current)
    {
        if (current == NULL)
            return;

        displayLDR(current->left);
        cout << current->data << " ";
        displayLDR(current->right);
    }

    int getHeightDFS(NodeTree* current)
    {
        if (current == NULL)
            return 0;

        int leftHeight = getHeightDFS(current->left);
        int rightHeight = getHeightDFS(current->right);

        return 1 + max(leftHeight, rightHeight);
    }

public:

    Tree()
    {
        root = NULL;
    }

    void add(int data)
    {
        NodeTree* newNode = new NodeTree(data);

        if (root == NULL)
        {
            root = newNode;
            return;
        }

        NodeTree* current = root;
        NodeTree* parent = NULL;

        while (current != NULL)
        {
            parent = current;

            if (data < current->data)
                current = current->left;

            else if (data > current->data)
                current = current->right;

            else
            {
                delete newNode;
                return;
            }
        }

        if (data < parent->data)
            parent->left = newNode;
        else
            parent->right = newNode;
    }

    void removeNode(int data)
    {
        NodeTree* current = root;
        NodeTree* parent = NULL;

        while (current != NULL && current->data != data)
        {
            parent = current;

            if (data < current->data)
                current = current->left;
            else
                current = current->right;
        }

        if (current == NULL)
            return;

        if (current->left != NULL && current->right != NULL)
        {
            NodeTree* predecessorParent = current;
            NodeTree* predecessor = current->left;

            while (predecessor->right != NULL)
            {
                predecessorParent = predecessor;
                predecessor = predecessor->right;
            }

            current->data = predecessor->data;

            current = predecessor;
            parent = predecessorParent;
        }

        NodeTree* child = (current->left != NULL)
                          ? current->left
                          : current->right;

        if (parent == NULL)
            root = child;

        else if (parent->left == current)
            parent->left = child;

        else
            parent->right = child;

        delete current;
    }

    void displayLDR()
    {
        displayLDR(root);
        cout << endl;
    }

    int getHeightDFS()
    {
        return getHeightDFS(root);
    }

    int getHeightBFS()
    {
        if (root == NULL)
            return 0;

        queue<NodeTree*> q;
        q.push(root);

        int height = 0;

        while (!q.empty())
        {
            int levelSize = q.size();

            for (int i = 0; i < levelSize; i++)
            {
                NodeTree* current = q.front();
                q.pop();

                if (current->left != NULL)
                    q.push(current->left);

                if (current->right != NULL)
                    q.push(current->right);
            }

            height++;
        }

        return height;
    }
};