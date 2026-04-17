#ifndef THREADED_AVL_H
#define THREADED_AVL_H

#include "AVL.h"

#include <list>

// =======================
// ThreadedAVL (SKELETON - BONUS)
// =======================
// TODO (bonus):
// - Add inorder threading (prev/next) to support O(1) next/previous navigation.
// - ThreadedAVL inherits AVL and uses hooks to maintain threads.
// - Rotation does NOT change inorder order, so threading is updated mainly in insert/erase hooks.

template <typename K, typename V>
class ThreadedAVL : public AVL<K, V>
{
private:
    using Base = AVL<K, V>;
    using AVLNode = typename Base::Node;

    struct TNode : public AVLNode
    {
        TNode *prev;
        TNode *next;

        TNode(const K &k, const V &v)
            : AVLNode(k, v), prev(nullptr), next(nullptr) {}
    };

    TNode *head_; // smallest
    TNode *tail_; // largest

public:
    // ----
    TNode *getHead() const { return head_; }
    TNode *getTail() const { return tail_; }
    // -------------------------------------------------------
    class Iterator
    {
        friend class ThreadedAVL<K, V>;
        TNode *p_;
        explicit Iterator(TNode *p) : p_(p) {}

    public:
        Iterator() : p_(nullptr) {}

        bool operator==(const Iterator &other) const { return p_ == other.p_; }
        bool operator!=(const Iterator &other) const { return p_ != other.p_; }

        Iterator &operator++()
        {
            if (p_)
                p_ = p_->next;
            return *this;
        }
        Iterator &operator--()
        {
            if (p_)
                p_ = p_->prev;
            return *this;
        }

        const K &key() const { return p_->key; }
        V &value() { return p_->value; }
        const V &value() const { return p_->value; }
        bool isNull() const { return p_ == nullptr; }
    };

public:
    ThreadedAVL() : Base(), head_(nullptr), tail_(nullptr) {}
    ~ThreadedAVL() override { this->clear(); }

    std::list<K> ascendingList() const override
    {
        std::list<K> lst;
        TNode *curr = head_;
        while (curr)
        {
            lst.push_back(curr->key);
            curr = curr->next;
        }
        return lst;
    }

    std::list<K> descendingList() const override
    {
        std::list<K> lst;
        TNode *curr = tail_;
        while (curr)
        {
            lst.push_back(curr->key);
            curr = curr->prev;
        }
        return lst;
    }

    void clear() override
    {
        // call Base::clear() + reset head_/tail_
        Base::clear();
        head_ = tail_ = nullptr;
    }

    // Iteration helpers
    Iterator beginIt() const { return Iterator(head_); }
    Iterator endIt() const { return Iterator(nullptr); }
    Iterator rbeginIt() const { return Iterator(tail_); }

    Iterator findIt(const K &key)
    {
        // Tái sử dụng hàm findRec protected từ class cha
        AVLNode *n = this->findRec(this->pRoot, key);
        return Iterator(static_cast<TNode *>(n));
    }

protected:
    AVLNode *createNode(const K &key, const V &value) override
    {
        return new TNode(key, value);
    }

    // Kết nối danh sách liên kết đôi khi có Node mới
    void onInserted(AVLNode *newNode, AVLNode *pred, AVLNode *succ) override
    {
        TNode *n = static_cast<TNode *>(newNode);
        TNode *p = static_cast<TNode *>(pred);
        TNode *s = static_cast<TNode *>(succ);

        n->prev = p;
        n->next = s;

        if (p)
            p->next = n;
        else
            head_ = n;
        if (s)
            s->prev = n;
        else
            tail_ = n;
    }

    // Bỏ qua Node bị xóa (trường hợp Node có 0 hoặc 1 con)
    void onErasing(AVLNode *delNode, AVLNode * /*pred*/, AVLNode * /*succ*/) override
    {
        TNode *d = static_cast<TNode *>(delNode);
        TNode *p = d->prev;
        TNode *s = d->next;

        if (p)
            p->next = s;
        else
            head_ = s;
        if (s)
            s->prev = p;
        else
            tail_ = p;
    }

    // Xử lý danh sách liên kết khi xóa Node có 2 con (cực kỳ quan trọng)
    // Vì node "target" lấy dữ liệu của node "succ" và node "succ" bị xóa vật lý,
    // ta chỉ việc nối "target" trực tiếp với "succNext", bỏ qua "succ".
    void onReplaceBySuccessor(AVLNode *target, AVLNode *succ, AVLNode * /*successorNext*/) override
    {
        TNode *t = static_cast<TNode *>(target);
        TNode *s = static_cast<TNode *>(succ);

        TNode *sNext = s->next;
        t->next = sNext;
        if (sNext)
            sNext->prev = t;
        else
            tail_ = t;
    }
};

#endif /* THREADED_AVL_H */
