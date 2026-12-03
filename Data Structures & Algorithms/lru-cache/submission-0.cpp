class LRUCache {
public:

    class Node{
    public:
        int key, val; // 1. make DLL
        Node* next;
        Node* prev;
        Node(int k, int v){
            key = k;
            val = v;
            next = prev = NULL;
        }
    };

    unordered_map<int, Node*> mp; // 2. mp of {key->Node*}

    int cap; // 3. to access capacity

    Node* head; // 4. DUMMY head and tail
    Node* tail;

    LRUCache(int capacity) {
        cap = capacity; // uni val assigned to cap

        head = new Node(-1, -1);
        tail = new Node(-1, -1); // assigned head tail
        head->next = tail;
        tail->prev = head;
    }

    //5. void remove func() to remove any node from its posn
    void remove(Node* node){
        node->prev->next = node->next;
        node->next->prev = node->prev;
    }
    
    //6. insert func () end mein add karenge
    void insert(Node* node){
        Node* prevNode = tail->prev; // tail ke peeche wala

        prevNode->next = node;
        tail->prev = node;

        node->prev = prevNode;
        node->next = tail;
    }
    
    int get(int key) {
        if(mp.find(key) == mp.end()) return -1; //a. key not found
        
        Node* node = mp[key]; //b. get Node* ptr
        remove(node); // nikalo
        insert(node); // add to end
        return node->val;
    }
    
    void put(int key, int value) {
        //a. if key exists
        if(mp.find(key) != mp.end()){
            Node* node = mp[key];
            node->val = value; // update val
            remove(node);
            insert(node);

            return;
        }

        // b. key doesnt exist and capacity alr full
        if(mp.size() == cap){
            Node* lru = head->next;
            remove(lru); // isse hata do (sabse peeche wala)
            mp.erase(lru->key); // remove from mp
            delete lru; // delete node
        }

        //c. add the new node now
        Node* node = new Node(key, value); 
        mp[key] = node; // add to mp
        insert(node); // insert at end
    }
};