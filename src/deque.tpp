template <typename T>
DEQUE<T>::Node::Node() : Val(), next(nullptr), prev(nullptr) {}

template <typename T>
DEQUE<T>::Node::Node(const T &VAL) : Val(VAL), next(nullptr), prev(nullptr) {}

template <typename T>
DEQUE<T>::DEQUE() : head(nullptr), tail(nullptr), size(0) {}

template <typename T>
bool DEQUE<T>::IsEmpty() const{
    return head == nullptr;
}

template <typename T>
int DEQUE<T>::Size() const{
    return size;
}

template <typename T>
void DEQUE<T>::PushBack(const T &Val){
    Node* New = new Node(Val);
    if(head == nullptr && tail == nullptr){
        head = tail = New;
        size++;
        return;
    }
    tail->next=New;
    New->prev=tail;
    tail=New;
    size++;
}

template <typename T>
void DEQUE<T>::PushFront(const T &Val){
    Node* New = new Node(Val);
    if(head == nullptr && tail == nullptr){
        head = tail = New;
        size++;
        return;
    }
    New->next=head;
    head->prev=New;
    head=New;
    size++;
}

template <typename T>
T DEQUE<T>::Front() const{
    if(IsEmpty()) return T();
    return head->Val;
}

template <typename T>
T DEQUE<T>::Back() const{
    if(IsEmpty()) return T();
    return tail->Val;
}

template <typename T>
void DEQUE<T>::PopBack(){
    if(IsEmpty()) return;
    Node* tmp = tail;
    tail=tail->prev;
    if(tail!=nullptr){
        tail->next=nullptr;
    }
    else head=nullptr;
    delete tmp;
    size--;
}

template <typename T>
void DEQUE<T>::PopFront(){
    if(IsEmpty()) return;
    Node* tmp = head;
    head=head->next;
    if(head!=nullptr){
        head->prev=nullptr;
    }
    else tail=nullptr;
    delete tmp;
    size--;
}

template <typename T>
void DEQUE<T>::deleteNode(NodePtr p){
    if(p == nullptr) {
        return;
    }
    if(p->prev){
        p->prev->next = p->next;
    }else{
        head = p->next;
    }
    if(p->next){
        p->next->prev = p->prev;
    }else{
        tail = p->prev;
    }
    delete p;
    size--;
}

template <typename T>
typename DEQUE<T>::NodePtr DEQUE<T>::GetHead(){
    return head;
}

template <typename T>
typename DEQUE<T>::NodePtr DEQUE<T>::GetTail(){
    return tail;
}

template <typename T>
typename DEQUE<T>::NodePtr DEQUE<T>::GetNextNode(NodePtr node){
    return node->next;
}

template <typename T>
typename DEQUE<T>::NodePtr DEQUE<T>::GetPrevNode(NodePtr node){
    return node->prev;
}

template <typename T>
DEQUE<T>::~DEQUE(){
    while(!IsEmpty()){
        PopBack();
    }
}
