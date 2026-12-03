// HashMap.tpp -- implementation of HashMap<V>. Included at the end of HashMap.h.
//
// Name: Markelle Angelo Castro
// SDSU ID: 133550388
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation.

template <class V>
HashMap<V>::HashMap() : HashMap(DEFAULT_BUCKETS) {}

template <class V>
HashMap<V>::HashMap(std::size_t initialBuckets) { // Constructor
    //
    // Utilizes names from header file's private fields.
    buckets_.assign(initialBuckets, nullptr); // Creates the body of the hash map.
    size_ = 0; //size of hash map.
}

template <class V>
HashMap<V>::~HashMap() { // Deconstructor
    //
    // Goes through each item in the hash map
    for (int i = 0; i < buckets_.size(); i++)
    {
        Node* currentNode = buckets_[i];

        while (currentNode != nullptr)
        {
            // Points to the current node's next node, deletes the current node, then advances to the next node.
            Node* nextNode = currentNode->next;
            delete currentNode;
            currentNode = nextNode;
        }
        buckets_[i] = nullptr; //
    }
    size_ = 0; // Makes the size zero
}

template <class V>
bool HashMap<V>::put(const std::string& key, const V& value) {
    //
    int index = hashString(key) % buckets_.size(); // Index of items a hash map always calculated by their hash code modulo the size of the map
    Node* currentNode = buckets_[index]; // Accesses the bucket at calculated index

    // If the key being used already exists, the function will replace the value at that key and return false.
    while (currentNode != nullptr)
    {
        if (currentNode->key == key)
        {
            currentNode->value = value;
            return false;
        }
        currentNode = currentNode->next;
    }

    // Resize if new data will make load factor >= 70%
    // Just doing (size_ + 1) / buckets_.size() would yield 0 as size_ and buckets_.size() are integers
    if (10 * (size_ + 1) >= 7 * buckets_.size())
    {
        if (buckets_.size() == 1) // If the size is only 1, immediately rehash with a size of 3.
        {
            rehash(3);
        } else // Multiply the hash map size by 1.7
        {
            rehash(buckets_.size() * 1.7);
        }
        index = hashString(key) % buckets_.size(); // Calculates an index with the rehashed map
    }

    // Inserting the new key
    Node* newNode = new Node{key, value, buckets_[index]}; // Create a new node with the inputted key and value
    buckets_[index] = newNode; // Input the new node into the hash map
    ++size_;

    return true;
}

template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {
    //
    int index = hashString(key) % buckets_.size();

    // If the inputted key is found, return its value
    Node* currentNode = buckets_[index];
    while (currentNode != nullptr)
    {
        if (currentNode->key == key)
        {
            return currentNode->value;
        }
        currentNode = currentNode->next;
    }

    // If no such key is found, return null
    return std::nullopt;
}

template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    //
    int index = hashString(key) % buckets_.size();

    // If the inputted key exists, return true.
    Node* currentNode = buckets_[index];
    while (currentNode != nullptr)
    {
        if (currentNode->key == key)
        {
            return true;
        }
        currentNode = currentNode->next;
    }

    // Ff no such key is found, return false
    return false;
}

template <class V>
bool HashMap<V>::remove(const std::string& key) {
    //
    int index = hashString(key) % buckets_.size();

    // Makes note of both the current and last nodes for safe removal.
    Node* currentNode = buckets_[index];
    Node* lastNode = nullptr;
    while (currentNode != nullptr)
    {
        // Deletes node if inputted key is found
        if (currentNode->key == key)
        {
            // If the previous node is null, then the current node in the hash map is replaced by the next one
            if (lastNode == nullptr)
            {
                buckets_[index] = currentNode->next;
            } else // If the previous node isn't null, the previous node's next pointer points to the node after the current node
            {
                lastNode->next = currentNode->next;
            }

            // Actual action of deleting the node
            delete currentNode;
            --size_; // Updates the amount of nodes in the hash map
            return true;
        }

        // iterates through hash map
        lastNode = currentNode;
        currentNode = currentNode->next;
    }

    // If the inputted key is not found, return false
    return false;
}

template <class V>
std::size_t HashMap<V>::size() const {
    return size_;
}

template <class V>
bool HashMap<V>::empty() const {
    return size_ == 0;
}

template <class V>
std::size_t HashMap<V>::bucketCount() const {
    return buckets_.size();
}

template <class V>
double HashMap<V>::loadFactor() const {
    //
    // Slightly longer program as casting in the expression caused the IDE to yield an error
    // Fix: type name for both variables changed to auto.
    // Reason: Avoid duplicating the type name.
    auto tempSize = static_cast<double>(size_);
    auto tempBucketSize = static_cast<double>(buckets_.size());

    // Load factor is the amount of space taken up in the table
    // So storedData / totalSpace = loadFactor%
    double loadFactor = tempSize / tempBucketSize;
    return loadFactor;
}

template <class V>
std::size_t HashMap<V>::longestChain() const {
    //
    std::size_t longestChain = 0;

    // Goes through the entire hash map
    int count;
    for (int i = 0; i < buckets_.size(); i++)
    {
        count = 0; // Always resets the count with each loop.

        // Chain-counting loop
        Node* currentNode = buckets_[i];
        while (currentNode != nullptr)
        {
            count++;
            currentNode = currentNode->next;
        }

        // If the currently counted chain is longer than the current longest chain, replace the longest chain with the current one
        if (count > longestChain)
        {
            longestChain = count;
        }
    }

    return longestChain;
}

template <class V>
std::size_t HashMap<V>::hashString(const std::string& s) {
    //
    // Justify your choice in your report.
    std::size_t hash = 241; //random prime number
    for (int i = 0; i < s.length(); i++)
    {
        char c = s[i];
        hash = hash * 29 + c; //first prime number after 26 (number of letters in alphabet)
    }
    return hash;
}

template <class V>
void HashMap<V>::rehash(std::size_t newBucketCount) {
    //
    if (newBucketCount < 1) // Safety check. If a new size is 0 or a negative number, immediately set it to 1.
    {
        newBucketCount = 1;
    }

    // Initialization and declaration of the new hash map
    std::vector<Node*> newBuckets_(newBucketCount, nullptr);

    // Goes through the entire hash map and rehashes each node
    for (int i = 0; i < buckets_.size(); i++)
    {
        Node* currentNode = buckets_[i]; // Pulls a node from the old hash map

        // Rehashes the current node and adds it to the new hash map
        while (currentNode != nullptr)
        {
            Node* nextNode = currentNode->next; // Records the next node of the current node
            int index = hashString(currentNode->key) % newBucketCount; // Calculates new index of the current node
            currentNode->next = newBuckets_[index]; // Current node now points to
            newBuckets_[index] = currentNode; // Adds the current node to the new hash map

            currentNode = nextNode; // Iterates to next node
        }
    }

    // Copies the new hash map over the old one
    buckets_ = newBuckets_;
}
