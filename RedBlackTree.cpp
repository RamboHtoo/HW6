#include "RedBlackTree.h"
#include <stdexcept>

using namespace std;



// I used ChatGPT to discuss red-black tree structure,
// traversal, insertion, removal, memory management,
// testing, and the SpeedTest program.


RedBlackTree::RedBlackTree()
{
    root = nullptr;
    numItems = 0;
}

RedBlackTree::RedBlackTree(int value)
{
    root = nullptr;
    numItems = 0;

    Insert(value);
}

/*
 * SpeedTest results on my machine:
 * Insert generally took a few microseconds per operation
 * with approximately 3.7 million IDs in the tree.
 */
void RedBlackTree::Insert(int value)
{
    // First node becomes the black root.
    if(root == nullptr)
    {
        root = new RBTNode;

        root->data = value;
        root->color = COLOR_BLACK;

        numItems++;

        return;
    }

    RBTNode* current = root;

    while(true)
    {
        if(value == current->data)
        {
            throw invalid_argument("Duplicate value.");
        }

        if(value < current->data)
        {
            if(current->left == nullptr)
            {
                RBTNode* newNode = new RBTNode;

                newNode->data = value;
                newNode->color = COLOR_RED;

                current->left = newNode;

                numItems++;

                FixInsert(newNode);

                return;
            }

            current = current->left;
        }

        else
        {
            if(current->right == nullptr)
            {
                RBTNode* newNode = new RBTNode;

                newNode->data = value;
                newNode->color = COLOR_RED;

                current->right = newNode;

                numItems++;

                FixInsert(newNode);

                return;
            }

            current = current->right;
        }
    }
}

string RedBlackTree::ToInfixString(RBTNode* n) const
{
    if(n == nullptr)
    {
        return "";
    }

    string result = "";

    result += ToInfixString(n->left);

    if(n->color == COLOR_BLACK)
    {
        result += " B" + to_string(n->data) + " ";
    }
    else
    {
        result += " R" + to_string(n->data) + " ";
    }

    result += ToInfixString(n->right);

    return result;
}

string RedBlackTree::ToPrefixString(RBTNode* n) const
{
    if(n == nullptr)
    {
        return "";
    }

    string result = "";

    if(n->color == COLOR_BLACK)
    {
        result += " B" + to_string(n->data) + " ";
    }
    else
    {
        result += " R" + to_string(n->data) + " ";
    }

    result += ToPrefixString(n->left);
    result += ToPrefixString(n->right);

    return result;
}

string RedBlackTree::ToPostfixString(RBTNode* n) const
{
    if(n == nullptr)
    {
        return "";
    }

    string result = "";

    result += ToPostfixString(n->left);
    result += ToPostfixString(n->right);

    if(n->color == COLOR_BLACK)
    {
        result += " B" + to_string(n->data) + " ";
    }
    else
    {
        result += " R" + to_string(n->data) + " ";
    }

    return result;
}


bool RedBlackTree::Contains(int value) const
{
    RBTNode* current = root;

    while(current != nullptr)
    {
        if(value == current->data)
        {
            return true;
        }

        if(value < current->data)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }

    return false;
}

unsigned long long int RedBlackTree::Size() const
{
    return numItems;
}

RBTNode* RedBlackTree::GetParent(
    RBTNode* child,
    RBTNode* current) const
{
    // The root has no parent.
    if(child == root || current == nullptr)
    {
        return nullptr;
    }

    // Check whether current directly owns child.
    if(current->left == child ||
       current->right == child)
    {
        return current;
    }

    // Use BST ordering to continue down only one side.
    if(child->data < current->data)
    {
        return GetParent(child, current->left);
    }

    return GetParent(child, current->right);
}

void RedBlackTree::RotateLeft(RBTNode* n)
{
    /*
     * Before:
     *
     *       n
     *        \
     *         newTop
     *         /
     *      middle
     *
     * After:
     *
     *        newTop
     *        /
     *       n
     *        \
     *       middle
     */

    RBTNode* oldParent = GetParent(n, root);

    RBTNode* newTop = n->right;

    // Move the middle subtree.
    n->right = newTop->left;

    // Put n underneath newTop.
    newTop->left = n;


    // Reconnect this rotated subtree to the rest of the tree.
    if(oldParent == nullptr)
    {
        root = newTop;
    }
    else if(oldParent->left == n)
    {
        oldParent->left = newTop;
    }
    else
    {
        oldParent->right = newTop;
    }
}

void RedBlackTree::RotateRight(RBTNode* n)
{
    /*
     * Before:
     *
     *         n
     *        /
     *    newTop
     *       \
     *      middle
     *
     * After:
     *
     *      newTop
     *          \
     *           n
     *          /
     *       middle
     */

    RBTNode* oldParent = GetParent(n, root);

    RBTNode* newTop = n->left;

    // Move the middle subtree.
    n->left = newTop->right;

    // Put n underneath newTop.
    newTop->right = n;


    // Reconnect the rotated subtree.
    if(oldParent == nullptr)
    {
        root = newTop;
    }
    else if(oldParent->left == n)
    {
        oldParent->left = newTop;
    }
    else
    {
        oldParent->right = newTop;
    }
}

void RedBlackTree::FixInsert(RBTNode* n)
{
    /*
     * A newly inserted node is red.
     *
     * We only have a problem when its parent is also red,
     * because a red node may not have a red child.
     */
    while(n != root)
    {
        RBTNode* parent = GetParent(n, root);

        // If the parent is black, the tree is already valid.
        if(parent == nullptr ||
           parent->color == COLOR_BLACK)
        {
            break;
        }


        RBTNode* grandparent =
            GetParent(parent, root);


        // Parent is on the LEFT side of grandparent.
        if(parent == grandparent->left)
        {
            RBTNode* uncle = grandparent->right;


            /*
             * Parent and uncle are both red:
             * recolor them black and move the red problem upward.
             */
            if(uncle != nullptr &&
               uncle->color == COLOR_RED)
            {
                parent->color = COLOR_BLACK;
                uncle->color = COLOR_BLACK;

                grandparent->color = COLOR_RED;

                n = grandparent;
            }

            else
            {
                /*
                 * LEFT-RIGHT case:
                 *
                 *       G
                 *      /
                 *     P
                 *      \
                 *       N
                 */
                if(n == parent->right)
                {
                    n = parent;
                    RotateLeft(n);

                    parent = GetParent(n, root);
                    grandparent =
                        GetParent(parent, root);
                }


                /*
                 * LEFT-LEFT case.
                 */
                parent->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;

                RotateRight(grandparent);
            }
        }


        // Parent is on the RIGHT side of grandparent.
        else
        {
            RBTNode* uncle = grandparent->left;


            if(uncle != nullptr &&
               uncle->color == COLOR_RED)
            {
                parent->color = COLOR_BLACK;
                uncle->color = COLOR_BLACK;

                grandparent->color = COLOR_RED;

                n = grandparent;
            }

            else
            {
                /*
                 * RIGHT-LEFT case.
                 */
                if(n == parent->left)
                {
                    n = parent;
                    RotateRight(n);

                    parent = GetParent(n, root);
                    grandparent =
                        GetParent(parent, root);
                }


                /*
                 * RIGHT-RIGHT case.
                 */
                parent->color = COLOR_BLACK;
                grandparent->color = COLOR_RED;

                RotateLeft(grandparent);
            }
        }
    }


    // The root must always be black.
    root->color = COLOR_BLACK;
}

int RedBlackTree::GetMin() const
{
    if(root == nullptr)
    {
        throw invalid_argument("Tree is empty.");
    }

    RBTNode* current = root;

    // The smallest BST value is the farthest-left node.
    while(current->left != nullptr)
    {
        current = current->left;
    }

    return current->data;
}

int RedBlackTree::GetMax() const
{
    if(root == nullptr)
    {
        throw invalid_argument("Tree is empty.");
    }

    RBTNode* current = root;

    // The largest BST value is the farthest-right node.
    while(current->right != nullptr)
    {
        current = current->right;
    }

    return current->data;
}

RBTNode* RedBlackTree::CopyTree(RBTNode* n) const
{
    if(n == nullptr)
    {
        return nullptr;
    }

    RBTNode* copy = new RBTNode;

    copy->data = n->data;
    copy->color = n->color;

    copy->left = CopyTree(n->left);
    copy->right = CopyTree(n->right);

    return copy;
}

RedBlackTree::RedBlackTree(const RedBlackTree& other)
{
    numItems = other.numItems;

    root = CopyTree(other.root);
}

void RedBlackTree::DeleteTree(RBTNode* n)
{
    if(n == nullptr)
    {
        return;
    }

    // Delete both subtrees before deleting this node
    // so the child pointers remain valid during recursion.
    DeleteTree(n->left);
    DeleteTree(n->right);

    delete n;
}


/*
 * SpeedTest results on my machine:
 * Remove generally took a few to a few dozen microseconds
 * per operation with approximately 3.7 million IDs in the tree.
 */
void RedBlackTree::Remove(int data)
{
    RBTNode* current = root;


    // Find the requested node using BST ordering.
    while(current != nullptr &&
          current->data != data)
    {
        if(data < current->data)
        {
            current = current->left;
        }
        else
        {
            current = current->right;
        }
    }


    if(current == nullptr)
    {
        throw invalid_argument(
            "Value not found."
        );
    }


    /*
     * If there are two children, use the
     * in-order successor.
     *
     * The successor is the smallest value
     * in the right subtree.
     */
    if(current->left != nullptr &&
       current->right != nullptr)
    {
        RBTNode* successor =
            current->right;

        while(successor->left != nullptr)
        {
            successor = successor->left;
        }

        current->data = successor->data;

        // Physically remove the successor.
        current = successor;
    }


    /*
     * current now has at most one child.
     */
    RBTNode* parent =
        GetParent(current, root);

    bool wasLeftChild =
        parent != nullptr &&
        parent->left == current;


    RBTNode* child =
        (current->left != nullptr)
        ? current->left
        : current->right;


    unsigned short int removedColor =
        current->color;


    // Reconnect around the node being removed.
    if(parent == nullptr)
    {
        root = child;
    }

    else if(wasLeftChild)
    {
        parent->left = child;
    }

    else
    {
        parent->right = child;
    }


    delete current;
    numItems--;


    /*
     * Removing a black node can change
     * the black-height.
     */
    if(removedColor == COLOR_BLACK)
    {
        /*
         * A red child can simply replace
         * the removed black node and
         * become black.
         */
        if(child != nullptr &&
           child->color == COLOR_RED)
        {
            child->color = COLOR_BLACK;
        }

        else
        {
            FixRemove(
                child,
                parent,
                wasLeftChild
            );
        }
    }


    if(root != nullptr)
    {
        root->color = COLOR_BLACK;
    }
}

// Restore the red-black properties after removing a black node.
// A nullptr child represents a black leaf. isLeftChild records
// which side the missing child occupied when node is nullptr.
void RedBlackTree::FixRemove(
    RBTNode* node,
    RBTNode* parent,
    bool isLeftChild)
{
    while(node != root &&
          (node == nullptr ||
           node->color == COLOR_BLACK))
    {
        if(parent == nullptr)
        {
            break;
        }

        bool left = (node != nullptr)
            ? (node == parent->left)
            : isLeftChild;

        RBTNode* sibling = left
            ? parent->right
            : parent->left;


        // Red sibling:
        // recolor and rotate to turn it into
        // a black-sibling situation.
        if(sibling != nullptr &&
           sibling->color == COLOR_RED)
        {
            sibling->color = COLOR_BLACK;
            parent->color = COLOR_RED;

            if(left)
            {
                RotateLeft(parent);
            }
            else
            {
                RotateRight(parent);
            }

            sibling = left
                ? parent->right
                : parent->left;
        }


        bool siblingLeftBlack =
            sibling == nullptr ||
            sibling->left == nullptr ||
            sibling->left->color == COLOR_BLACK;

        bool siblingRightBlack =
            sibling == nullptr ||
            sibling->right == nullptr ||
            sibling->right->color == COLOR_BLACK;


        // Black sibling with two black children:
        // recolor the sibling and move the
        // extra black up to the parent.
        if(siblingLeftBlack &&
           siblingRightBlack)
        {
            if(sibling != nullptr)
            {
                sibling->color = COLOR_RED;
            }

            node = parent;
            parent = GetParent(node, root);

            if(parent != nullptr)
            {
                isLeftChild =
                    parent->left == node;
            }
        }

        else
        {
            if(left)
            {
                // Near child red, far child black.
                if(siblingRightBlack)
                {
                    if(sibling->left != nullptr)
                    {
                        sibling->left->color =
                            COLOR_BLACK;
                    }

                    sibling->color = COLOR_RED;

                    RotateRight(sibling);

                    sibling = parent->right;
                }


                sibling->color = parent->color;
                parent->color = COLOR_BLACK;

                if(sibling->right != nullptr)
                {
                    sibling->right->color =
                        COLOR_BLACK;
                }

                RotateLeft(parent);
            }

            else
            {
                // Mirror image.
                if(siblingLeftBlack)
                {
                    if(sibling->right != nullptr)
                    {
                        sibling->right->color =
                            COLOR_BLACK;
                    }

                    sibling->color = COLOR_RED;

                    RotateLeft(sibling);

                    sibling = parent->left;
                }


                sibling->color = parent->color;
                parent->color = COLOR_BLACK;

                if(sibling->left != nullptr)
                {
                    sibling->left->color =
                        COLOR_BLACK;
                }

                RotateRight(parent);
            }


            node = root;
            break;
        }
    }


    if(node != nullptr)
    {
        node->color = COLOR_BLACK;
    }
}

RedBlackTree::~RedBlackTree()
{
    // Free every node allocated by the tree.
    DeleteTree(root);

    root = nullptr;
    numItems = 0;
}