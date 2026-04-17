#ifndef AVL_H
#define AVL_H

#include "IBST.h"

#include <list>
#include <string>
#include <sstream>

template <typename K, typename V>
class AVL : public IBST<K, V>
{
public:
    struct Node
    {
        K key;
        V value;

        int bfactor;
        int ht;    //  Chiều cao của node
        int count; //  Kích thước cây con

        Node *pLeft;
        Node *pRight;

        Node(const K &k, const V &v)
            : key(k), value(v), bfactor(0), ht(1), count(1),
              pLeft(nullptr), pRight(nullptr) {}

        virtual ~Node() = default;

        int balance() const { return bfactor; }

        // Default formatter must compile for any K,V.
        static std::string defaultEntry2Str(const K &, const V &)
        {
            return "<key, value>";
        }

        std::string toString(std::string (*entry2str)(const K &, const V &) = nullptr) const
        {
            auto entryStr = [&](const K &kk, const V &vv) -> std::string
            {
                return entry2str ? entry2str(kk, vv) : defaultEntry2Str(kk, vv);
            };

            std::ostringstream out;
            // AVL luôn in kèm balance cho debug
            if (!pLeft && !pRight)
            {
                out << "[" << entryStr(key, value) << ":" << balance() << "]";
            }
            else if (!pLeft && pRight)
            {
                out << " (" << entryStr(key, value) << ":" << balance()
                    << "[.]" << pRight->toString(entry2str) << ")";
            }
            else if (pLeft && !pRight)
            {
                out << " (" << entryStr(key, value) << ":" << balance()
                    << pLeft->toString(entry2str) << "[.]" << ")";
            }
            else
            {
                out << " (" << entryStr(key, value) << ":" << balance()
                    << pLeft->toString(entry2str)
                    << pRight->toString(entry2str)
                    << ") ";
            }
            return out.str();
        }
    };

protected:
    Node *pRoot;
    int _size; // biến lưu tổng số lượng node trong cây
protected:
    // =======================
    // Hooks for ThreadedAVL
    // =======================
    // Base AVL does nothing. ThreadedAVL overrides these to maintain prev/next threading.

    virtual void onInserted(Node * /*newNode*/, Node * /*pred*/, Node * /*succ*/) {}
    virtual void onErasing(Node * /*delNode*/, Node * /*pred*/, Node * /*succ*/) {}
    virtual void onReplaceBySuccessor(Node * /*target*/, Node * /*successor*/, Node * /*successorNext*/) {}

    // Factory for subclasses to create extended node types
    virtual Node *createNode(const K &key, const V &value) { return new Node(key, value); }

    int getHeight(Node *n) const { return n ? n->ht : 0; }
    int getCount(Node *n) const { return n ? n->count : 0; }

    void update(Node *n)
    {
        if (n)
        {
            int lh = getHeight(n->pLeft);
            int rh = getHeight(n->pRight);
            n->ht = 1 + (lh > rh ? lh : rh); // max(lh, rh)
            n->bfactor = lh - rh;
            n->count = 1 + getCount(n->pLeft) + getCount(n->pRight);
        }
    }

    Node *rightRotate(Node *y)
    {
        Node *x = y->pLeft;
        Node *T2 = x->pRight;
        x->pRight = y;
        y->pLeft = T2;
        update(y);
        update(x);
        return x;
    }

    Node *leftRotate(Node *x)
    {
        Node *y = x->pRight;
        Node *T2 = y->pLeft;
        y->pLeft = x;
        x->pRight = T2;
        update(x);
        update(y);
        return y;
    }

    Node *balanceNode(Node *n)
    {
        update(n);
        if (n->bfactor > 1)
        {
            if (n->pLeft && n->pLeft->bfactor < 0)
            {
                n->pLeft = leftRotate(n->pLeft); // LR
            }
            return rightRotate(n); // LL
        }
        if (n->bfactor < -1)
        {
            if (n->pRight && n->pRight->bfactor > 0)
            {
                n->pRight = rightRotate(n->pRight); // RL
            }
            return leftRotate(n); // RR
        }
        return n;
    }

    // Tìm node nhỏ nhất trong cây con (dùng khi xóa node có 2 con)
    Node *getMin(Node *node) const
    {
        while (node && node->pLeft)
            node = node->pLeft;
        return node;
    }

    // Đệ quy chèn node (đồng thời xác định predecessor và successor cho ThreadedAVL)
    Node *insertRec(Node *node, Node *newNode, bool &added, Node *&pred, Node *&succ)
    {
        if (!node)
        {
            added = true;
            return newNode;
        }
        if (newNode->key < node->key)
        {
            succ = node; // Đi sang trái: node hiện tại là successor tiềm năng
            node->pLeft = insertRec(node->pLeft, newNode, added, pred, succ);
        }
        else if (node->key < newNode->key)
        {
            pred = node; // Đi sang phải: node hiện tại là predecessor tiềm năng
            node->pRight = insertRec(node->pRight, newNode, added, pred, succ);
        }
        else
        {
            added = false; // Key đã tồn tại
            return node;
        }
        return balanceNode(node);
    }

    // Đệ quy xóa node
    Node *eraseRec(Node *node, const K &key, bool &removed)
    {
        if (!node)
            return nullptr;

        if (key < node->key)
        {
            node->pLeft = eraseRec(node->pLeft, key, removed);
        }
        else if (node->key < key)
        {
            node->pRight = eraseRec(node->pRight, key, removed);
        }
        else
        {
            removed = true;
            if (!node->pLeft || !node->pRight)
            { // Node có 0 hoặc 1 con
                Node *temp = node->pLeft ? node->pLeft : node->pRight;
                // Gọi hook trước khi xóa thực sự
                onErasing(node, nullptr, nullptr);
                delete node;
                return temp;
            }
            else
            { // Node có 2 con
                Node *succ = getMin(node->pRight);

                // Gọi hook để bỏ qua nút successor trong ThreadedAVL
                onReplaceBySuccessor(node, succ, nullptr);

                // Copy dữ liệu từ successor lên node cần xóa
                node->key = succ->key;
                node->value = succ->value;

                // Xóa successor ở cây con phải
                bool dummy = false;
                node->pRight = eraseRec(node->pRight, succ->key, dummy);
            }
        }
        if (!node)
            return nullptr;
        return balanceNode(node);
    }

    // Đệ quy tìm kiếm
    Node *findRec(Node *node, const K &key) const
    {
        if (!node)
            return nullptr;
        if (key < node->key)
            return findRec(node->pLeft, key);
        if (node->key < key)
            return findRec(node->pRight, key);
        return node;
    }

    // Đệ quy xóa toàn bộ cây
    void clearRec(Node *node)
    {
        if (!node)
            return;
        clearRec(node->pLeft);
        clearRec(node->pRight);
        delete node;
    }

    // Đệ quy duyệt In-order (từ nhỏ đến lớn)
    void inOrder(Node *node, std::list<K> &lst) const
    {
        if (!node)
            return;
        inOrder(node->pLeft, lst);
        lst.push_back(node->key);
        inOrder(node->pRight, lst);
    }

    // Đệ quy duyệt Reverse In-order (từ lớn đến nhỏ)
    void reverseInOrder(Node *node, std::list<K> &lst) const
    {
        if (!node)
            return;
        reverseInOrder(node->pRight, lst);
        lst.push_back(node->key);
        reverseInOrder(node->pLeft, lst);
    }

    // Lấy node tại vị trí thứ K (Dựa vào biến count, độ phức tạp O(log n))
    Node *getKthRec(Node *node, int k) const
    {
        if (!node)
            return nullptr;
        int leftCount = node->pLeft ? node->pLeft->count : 0;
        if (k < leftCount)
            return getKthRec(node->pLeft, k);
        else if (k > leftCount)
            return getKthRec(node->pRight, k - leftCount - 1);
        else
            return node; // Bằng đúng k
    }

public:
    AVL() : pRoot(nullptr), _size(0) {}
    virtual ~AVL() { clear(); }

    // =======================
    // IBST implementation
    // =======================

    bool insert(const K &key, const V &value) override
    {
        bool added = false;
        Node *pred = nullptr;
        Node *succ = nullptr;

        Node *newNode = createNode(key, value);
        pRoot = insertRec(pRoot, newNode, added, pred, succ);

        if (added)
        {
            onInserted(newNode, pred, succ);
            _size++;
        }
        else
        {
            delete newNode; // Nếu trùng key không chèn, xóa node vừa tạo
        }
        return added;
    }

    bool erase(const K &key) override
    {
        bool removed = false;
        pRoot = eraseRec(pRoot, key, removed);
        if (removed)
            _size--;
        return removed;
    }

    V *find(const K &key) override
    {
        Node *res = findRec(pRoot, key);
        return res ? &(res->value) : nullptr;
    }

    bool contains(const K &key) const override
    {
        return findRec(pRoot, key) != nullptr;
    }

    int size() const override
    {
        return _size;
    }

    bool empty() const override
    {
        return _size == 0;
    }

    void clear() override
    {
        clearRec(pRoot);
        pRoot = nullptr;
        _size = 0;
    }

    int height() const override
    {
        return getHeight(pRoot);
    }

    std::list<K> ascendingList() const override
    {
        std::list<K> lst;
        inOrder(pRoot, lst);
        return lst;
    }

    std::list<K> descendingList() const override
    {
        std::list<K> lst;
        reverseInOrder(pRoot, lst);
        return lst;
    }

    Node *getNodeByIndex(int index) const
    {
        return getKthRec(pRoot, index);
    }

    std::string toString(std::string (*entry2str)(const K &, const V &) = nullptr) const override
    {
        if (!pRoot)
            return "(NULL)";
        return pRoot->toString(entry2str);
    }
};

#endif /* AVL_H */
