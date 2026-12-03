// TreeMap.tpp -- implementation of TreeMap<K, V>. Included at the end of TreeMap.h.
//
// Name: Markelle Angelo Castro
// SDSU ID: 133550388
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation. Most of these are easiest to
// write with recursive private helpers that you declare in TreeMap.h.

#include <memory>
#include <stdexcept>

//recursive private helpers

// Private helper for put function
// Reason: Fixes for insertions are done from the leaf nodes. A separate function allows for more efficient recursion.
template <std::totally_ordered K, class V>
TreeMap<K, V>::Node* TreeMap<K, V>::insert(Node* currentNode, const K& key, const V& value, bool& checkInsert)
{
    // Returns a new node if the current node being inserted at is null
    if (currentNode == nullptr)
    {
        checkInsert = true;
        return new Node{key, value, Color::Red, nullptr, nullptr};
    }

    // Checks each comparison case for the key
    // If the inputted key is less than the current node's key, call insert function starting at left child
    if (key < currentNode->key)
    {
        currentNode->left = insert(currentNode->left, key, value, checkInsert);
    } // If the inputted key is more than the current node's key, call insert function starting at right child
    else if (key > currentNode->key)
    {
        currentNode->right = insert(currentNode->right, key, value, checkInsert);
    } else // If the inputted key and equal to the current node's key, the current node's value is replaced with the inputted value
    {
        currentNode->value = value;
        return currentNode;
    }

    // Skips violation checks and makes sure that checkInsert is false to avoid incrementing size in put function
    if (!checkInsert)
    {
        return currentNode; // Returns currentNode
    }

    // Checks if the right child is red and the left child is black
    // Violation: Red node is on right and not left
    if (isRed(currentNode->right) && !isRed(currentNode->left))
    {
        // Fix: Left rotation
        // Position rearrangements
        Node* rightChild = currentNode->right; // Temporary storage for current node's right child
        currentNode->right = rightChild->left; // Left child is now right child
        rightChild->left = currentNode; // Current node becomes left child of original right child's

        // Color changes
        rightChild->color = currentNode->color; // Original right child takes current node's color
        currentNode->color = Color::Red; // Becomes red as it's now the left child of the original right child

        currentNode = rightChild; // Original right child is now the current node
    }
    // Checks if the left child and that node's left child is red
    // Violation: Two red nodes in a row (red-red violation)
    if (isRed(currentNode->left) && isRed(currentNode->left->left))
    {
        // Fix: Right rotation
        // Position rearrangements
        Node* leftChild = currentNode->left; // Temporary storage for current node's left child
        currentNode->left = leftChild->right; // Right child is now left child
        leftChild->right = currentNode; // Current node becomes right child of original left child

        // Color changes
        leftChild->color = currentNode->color; // Original left child takes current node's color
        currentNode->color = Color::Red; // Becomes red as it's now the right child of the original left child

        currentNode = leftChild; // Original left child is now the current node
    }
    // Checks if both children of the current node are red
    // Violation: Two red children
    if (isRed(currentNode->left) && isRed(currentNode->right))
    {
        // Fix: Color flip
        // Parent node becomes red
        // Child nodes become black
        currentNode->color = Color::Red;
        currentNode->left->color = Color::Black;
        currentNode->right->color = Color::Black;
    }

    return currentNode;
}

// Private helper for deconstructor
// Reason: Better format for recursion. Children nodes need to be deleted before parent nodes or there will be leaks in memory.
template <std::totally_ordered K, class V>
void TreeMap<K, V>::destroy(Node* currentNode)
{
    // Goes back to the previous recursion if the current node is null
    if (currentNode == nullptr)
    {
        return;
    }

    // Goes through the current node's children before deleting the current node
    destroy(currentNode->left);
    destroy(currentNode->right);
    delete currentNode;
}

// Private helper for height function
// Note: Identical code to height function
// Reason: Needed for recursion
template <std::totally_ordered K, class V>
int TreeMap<K, V>::recursiveHeight(const Node* currentNode)
{
    // Returns -1 if the tree is empty at the currentNode
    if (currentNode == nullptr)
    {
        return -1;
    }

    // Calls recursiveHeight for left and right subtrees of current node
    int leftSide = recursiveHeight(currentNode->left);
    int rightSide = recursiveHeight(currentNode->right);

    // Returns the height of the larger subtree
    int height = 1; // Initialized to 1 as it's the minimum height that a non-empty tree can be
    if (leftSide > rightSide)
    {
        height += leftSide;
    } else
    {
        height += rightSide;
    }
    return height;
}

// Private helper for insert private helper
// Reason: Called multiple times throughout the helper
template <std::totally_ordered K, class V>
bool TreeMap<K, V>::isRed(const Node* currentNode)
{
    // Simple red color check
    // Returns true if the current node isn't null and it's color is red
    return currentNode != nullptr && currentNode->color == Color::Red;
}

// Private helper for keys function
// Reason: Better for recursion
template <std::totally_ordered K, class V>
void TreeMap<K, V>::recursiveKeys(const Node* currentNode, std::vector<K>& keys)
{
    // Safety check. Ends program if currentNode is null
    if (currentNode == nullptr)
    {
        return;
    }

    // Recursive algorithm
    // In-order traversal: Visits left subtree, current node, then right subtree
    // Each item visit is added to the inputted vector in ascending order
    recursiveKeys(currentNode->left, keys);
    keys.push_back(currentNode->key);
    recursiveKeys(currentNode->right, keys);
}

// public functions

// Deconstructor
template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {
    //
    destroy(root_);
    root_ = nullptr;
}

// Creates a new node with the inputted key and value and inserts it into the tree
template <std::totally_ordered K, class V>
bool TreeMap<K, V>::put(const K& key, const V& value) {
    //
    bool checkInsert = false; // Role of checkInsert: determines if the insertion of a new node was successful or not
    root_ = insert(root_, key, value, checkInsert);
    root_->color = Color::Black; // Fixes a red-red violation after insertion

    // Increments the size of the tree if the insertion was successful
    if (checkInsert)
    {
        ++size_;
    }

    return checkInsert;
}

// Retrieve the value at node that has the inputted key
template <std::totally_ordered K, class V>
std::optional<V> TreeMap<K, V>::get(const K& key) const {
    //
    Node* currentNode = root_; // Starts at root

    // Searches tree for the inputted key. Returns the value of the node that has that key
    while (currentNode != nullptr)
    {
        if (key < currentNode->key)
        {
            currentNode = currentNode->left;
        } else if (key > currentNode->key)
        {
            currentNode = currentNode->right;
        } else
        {
            return currentNode->value;
        }
    }

    // If no such key exists, return null
    return std::nullopt;
}

// Determines if the inputted key is in the tree or not
template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
    //
    Node* currentNode = root_; // Starts a root

    // Search the tree for the inputted key. Return true if there exists a node that has the key
    while (currentNode != nullptr)
    {
        if (key < currentNode->key)
        {
            currentNode = currentNode->left;
        } else if (key > currentNode->key)
        {
            currentNode = currentNode->right;
        } else
        {
            return true;
        }
    }

    // If no such node exists, return false
    return false;
}

template <std::totally_ordered K, class V>
std::size_t TreeMap<K, V>::size() const {
    return size_;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::empty() const {
    return size_ == 0;
}

// Returns the height of the tree
template <std::totally_ordered K, class V>
int TreeMap<K, V>::height() const {
    Node* currentNode = root_; // Starts from root

    // Safety check. If the tree is empty, return -1
    if (currentNode == nullptr)
    {
        return -1;
    }

    // Recursively check the left and right subtrees of the tree
    int leftSide = recursiveHeight(currentNode->left);
    int rightSide = recursiveHeight(currentNode->right);

    // Selects the height of the larger subtree and adds 1
    int height = 1; // Initialized to 1 as it's the minimum height that a non-empty tree can be
    if (leftSide > rightSide)
    {
        height += leftSide;
    } else
    {
        height += rightSide;
    }

    // Returns the full height of the tree
    return height;
}

// Returns the largest key that is less than the given key
template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
    //
    Node* largestKey = nullptr;
    Node* currentNode = root_; // Starts at root

    // Searches tree for the inputted key. Returns the largest
    while (currentNode != nullptr)
    {
        if (key < currentNode->key) // Current node is too big. Check through left subtree
        {
            currentNode = currentNode->left;
        } else if (key > currentNode->key) // Current node is less than key, so it qualifies as largestKey. Continue right if there is an even larger key.
        {
            largestKey = currentNode;
            currentNode = currentNode->right;
        } else // Current node is equal to key, so return key immediately
        {
            return currentNode->key;
        }
    }

    // Returns null if no qualifying key is found
    if (largestKey == nullptr)
    {
        return std::nullopt;
    }

    return largestKey->key;
}

// Returns a vector containing all the keys in the tree
template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
    //
    std::vector<K> allKeys; // New vector to store key values
    allKeys.reserve(size_); // Allocates memory space for key values
    recursiveKeys(root_, allKeys); // Private helper, recursive in-order traversal to obtain all keys in ascending order
    return allKeys;
}

// NOT DOING IT
template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}
