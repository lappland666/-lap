#ifndef SEQ_H
#define SEQ_H

#include <iostream>
#include <algorithm>
#include <limits>

class Seq {
private:
    struct Node {
        int data;
        Node* prev;
        Node* next;
        Node(int val) : data(val), prev(nullptr), next(nullptr) {}
    };
    Node* head;
    Node* tail;
    int start;
    int length;

public:
    // 构造/析构/赋值运算符
    Seq(int s = -3);
    ~Seq();
    Seq(const Seq& other);
    Seq& operator=(const Seq& other);
    Seq(Seq&& other) noexcept;
    Seq& operator=(Seq&& other) noexcept;

    // 核心成员函数
    int getStart() const;
    int getLength() const;
    void set(int n, int val);
    int get(int n) const;
    void appendZero(int len);
    void prependZero(int len);
    void delay(int k);
    void advance(int k);
    void reverse();
    void upsample();
    void downsample();
    void diff();
    void accumulate();
    Seq add(const Seq& other) const;
    Seq multiply(const Seq& other) const;
    Seq conv(const Seq& other) const;
    double similarity(const Seq& other, int winSize) const;
    double normalizedSimilarity(const Seq& other, int winSize) const;
    void print() const;
};

// 全局辅助函数（供主程序调用）
void clearInput();
void showValidIndexRange(const Seq& seq);
void readElemByIndex(const Seq& seq);
void writeElemByIndex(Seq& seq);
Seq inputSeq();
void singleSeqMenu(Seq& seq);
void multiSeqMenu();

#endif // SEQ_H