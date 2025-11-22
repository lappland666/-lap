#include "seq.h"
#include <sstream>
#include <iostream>
#include<cmath>
using namespace std;
// Seq类成员函数实现
Seq::Seq(int s) : head(nullptr), tail(nullptr), start(s), length(0) {}

Seq::~Seq() {
    Node* curr = head;
    while (curr) {
        Node* temp = curr;
        curr = curr->next;
        delete temp;
    }
}

Seq::Seq(const Seq& other) : head(nullptr), tail(nullptr), start(other.start), length(0) {
    Node* curr = other.head;
    while (curr) {
        appendZero(1);
        tail->data = curr->data;
        curr = curr->next;
    }
}

Seq& Seq::operator=(const Seq& other) {
    if (this == &other) return *this;
    Node* curr = head;
    while (curr) {
        Node* tmp = curr;
        curr = curr->next;
        delete tmp;
    }
    head = tail = nullptr;
    start = other.start;
    length = 0;
    curr = other.head;
    while (curr) {
        appendZero(1);
        tail->data = curr->data;
        curr = curr->next;
    }
    return *this;
}

Seq::Seq(Seq&& other) noexcept : head(other.head), tail(other.tail), start(other.start), length(other.length) {
    other.head = other.tail = nullptr;
    other.length = 0;
}

Seq& Seq::operator=(Seq&& other) noexcept {
    if (this == &other) return *this;
    Node* curr = head;
    while (curr) {
        Node* tmp = curr;
        curr = curr->next;
        delete tmp;
    }
    head = other.head;
    tail = other.tail;
    start = other.start;
    length = other.length;
    other.head = other.tail = nullptr;
    other.length = 0;
    return *this;
}

int Seq::getStart() const {
    return start;
}

int Seq::getLength() const {
    return length;
}

void Seq::set(int n, int val) {
    int offset = n - start;
    if (offset < 0) {
        prependZero(-offset);
        offset = 0;
    }

    if (!head) {
        head = new Node(val);
        tail = head;
        tail->next = nullptr;
        length = 1;
        return;
    }

    Node* curr = head;
    for (int i = 0; i < offset; ++i) {
        if (!curr->next) {
            Node* newNode = new Node(0);
            newNode->prev = curr;
            newNode->next = nullptr;
            curr->next = newNode;
            tail = newNode;
            length++;
        }
        curr = curr->next;
    }

    curr->data = val;
    tail->next = nullptr;
    if (offset >= length) {
        length = offset + 1;
    }
}

int Seq::get(int n) const {
    int offset = n - start;
    if (offset < 0 || offset >= length) return 0;
    Node* curr = head;
    for (int i = 0; i < offset; ++i) curr = curr->next;
    return curr->data;
}

void Seq::appendZero(int len) {
    for (int i = 0; i < len; ++i) {
        Node* newNode = new Node(0);
        newNode->prev = tail;
        newNode->next = nullptr;
        if (!head) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        length++;
    }
    tail->next = nullptr;
}

void Seq::prependZero(int len) {
    for (int i = 0; i < len; ++i) {
        Node* newNode = new Node(0);
        if (!head) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        start--;
        length++;
    }
}

void Seq::delay(int k) {
    start += k;
}

void Seq::advance(int k) {
    start -= k;
}

void Seq::reverse() {
    if (!head || !head->next) return;
    Node* curr = head;
    Node* temp = nullptr;
    while (curr) {
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        curr = curr->prev;
    }
    temp = head;
    head = tail;
    tail = temp;
}

void Seq::upsample() {
    if (!head) return;
    Node* curr = head;
    while (curr) {
        Node* nextNode = curr->next;
        Node* zeroNode = new Node(0);
        curr->next = zeroNode;
        zeroNode->prev = curr;
        zeroNode->next = nextNode;
        if (nextNode) nextNode->prev = zeroNode;
        else tail = zeroNode;
        curr = nextNode;
        length++;
    }
}

void Seq::downsample() {
    if (!head || !head->next) return;
    Node* curr = head;
    while (curr && curr->next) {
        Node* temp = curr->next;
        curr->next = temp->next;
        if (temp->next) temp->next->prev = curr;
        else tail = curr;
        delete temp;
        length--;
        curr = curr->next;
    }
}

void Seq::diff() {
    if (!head || !head->next) return;
    Node* curr = head->next;
    int prevVal = head->data;
    while (curr) {
        int oldData = curr->data;
        curr->data = oldData - prevVal;
        prevVal = oldData;
        curr = curr->next;
    }
}

void Seq::accumulate() {
    if (!head || !head->next) return;
    Node* curr = head->next;
    int prefixSum = head->data;
    while (curr) {
        prefixSum += curr->data;
        curr->data = prefixSum;
        curr = curr->next;
    }
}

Seq Seq::add(const Seq& other) const {
    Seq res(min(start, other.start));
    int maxEnd = max(start + length - 1, other.start + other.length - 1);
    for (int n = res.start; n <= maxEnd; ++n) {
        res.set(n, get(n) + other.get(n));
    }
    return res;
}

Seq Seq::multiply(const Seq& other) const {
    Seq res(min(start, other.start));
    int maxEnd = max(start + length - 1, other.start + other.length - 1);
    for (int n = res.start; n <= maxEnd; ++n) {
        res.set(n, get(n) * other.get(n));
    }
    return res;
}

Seq Seq::conv(const Seq& other) const {
    Seq res(start + other.start);
    int end1 = start + length - 1;
    int end2 = other.start + other.length - 1;
    int resEnd = end1 + end2;

    for (int n = res.start; n <= resEnd; ++n) {
        int sum = 0;
        for (int k = start; k <= end1; ++k) {
            int m = n - k;
            if (m >= other.start && m <= end2) {
                sum += get(k) * other.get(m);
            }
        }
        res.set(n, sum);
    }
    return res;
}

double Seq::similarity(const Seq& other, int winSize) const {
    if (winSize <= 0) return 0.0;
    int startWin = max(start, other.start);
    int endWin = min(start + length - 1, other.start + other.length - 1) - winSize + 1;
    if (startWin > endWin) return 0.0;
    double maxSim = 0.0;
    for (int n = startWin; n <= endWin; ++n) {
        double sum = 0.0;
        for (int i = 0; i < winSize; ++i) {
            int k = n + i;
            sum += get(k) * other.get(k);
        }
        if (sum > maxSim) maxSim = sum;
    }
    return maxSim;
}

double Seq::normalizedSimilarity(const Seq& other, int winSize) const {
    if (winSize <= 0) return 0.0;
    int startWin = max(start, other.start);
    int endWin = min(start + length - 1, other.start + other.length - 1) - winSize + 1;
    if (startWin > endWin) return 0.0;

    double maxNormSim = 0.0;
    for (int n = startWin; n <= endWin; ++n) {
        double dotProduct = 0.0;
        double norm1 = 0.0, norm2 = 0.0;
        for (int i = 0; i < winSize; ++i) {
            int k = n + i;
            int val1 = get(k);
            int val2 = other.get(k);
            dotProduct += val1 * val2;
            norm1 += val1 * val1;
            norm2 += val2 * val2;
        }
        if (norm1 == 0 || norm2 == 0) continue;
        double cosSim = dotProduct / (sqrt(norm1) * sqrt(norm2));
        if (cosSim > maxNormSim) maxNormSim = cosSim;
    }
    return maxNormSim;
}

void Seq::print() const {
    if (!head) {
        cout << "Seq [start=" << start << ", length=" << length << "]: (空序列)" << endl;
        return;
    }
    cout << "Seq [start=" << start << ", length=" << length << "]: ";
    Node* curr = head;
    int count = 0;
    while (curr && count < length) {
        cout << curr->data << " ";
        curr = curr->next;
        count++;
    }
    cout << endl;
    if (count != length) {
        cout << "[警告] 链表长度与实际节点数不一致，可能存在结构断裂！" << endl;
    }
}

// 辅助函数实现
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void showValidIndexRange(const Seq& seq) {
    int start = seq.getStart();
    int len = seq.getLength();
    int end = start + len - 1;
    cout << "📌 当前序列有效索引范围：[" << start << ", " << end << "]" << endl;
}

void readElemByIndex(const Seq& seq) {
    cout << "\n===== 按索引读取元素 =====" << endl;
    showValidIndexRange(seq);
    
    int idx;
    while (true) {
        cout << "请输入要读取的索引：";
        if (cin >> idx) break;
        cout << "输入错误！请输入整数索引～" << endl;
        clearInput();
    }

    int start = seq.getStart();
    int end = start + seq.getLength() - 1;
    if (idx < start || idx > end) {
        cout << "❌ 索引无效！有效范围是 [" << start << ", " << end << "]" << endl;
        return;
    }

    int val = seq.get(idx);
    cout << "✅ 索引 " << idx << " 对应的元素值：" << val << endl;
}

void writeElemByIndex(Seq& seq) {
    cout << "\n===== 按索引写入元素 =====" << endl;
    showValidIndexRange(seq);
    
    int idx, val;
    while (true) {
        cout << "请输入要写入的索引：";
        if (cin >> idx) break;
        cout << "输入错误！请输入整数索引～" << endl;
        clearInput();
    }

    int start = seq.getStart();
    int end = start + seq.getLength() - 1;
    if (idx < start || idx > end) {
        cout << "❌ 索引无效！有效范围是 [" << start << ", " << end << "]" << endl;
        return;
    }

    while (true) {
        cout << "请输入要写入索引 " << idx << " 的元素值：";
        if (cin >> val) break;
        cout << "输入错误！请输入整数元素～" << endl;
        clearInput();
    }

    seq.set(idx, val);
    cout << "✅ 成功将索引 " << idx << " 的元素更新为：" << val << endl;
    
    cout << "\n📊 更新后序列：" << endl;
    seq.print();
}

Seq inputSeq() {
    int start, len;
    cout << "\n===== 输入序列信息 =====" << endl;

    while (true) {
        cout << "请输入序列起始索引（如 -3、0、2）：";
        if (cin >> start) break;
        cout << "输入错误！请输入整数索引～" << endl;
        clearInput();
    }

    while (true) {
        cout << "请输入序列长度（必须大于0）：";
        if (cin >> len && len > 0) break;
        cout << "输入错误！请输入正整数长度～" << endl;
        clearInput();
    }

    Seq seq(start);
    cout << "请输入 " << len << " 个序列元素（用空格分隔）：";
    for (int i = 0; i < len; ++i) {
        int val;
        while (!(cin >> val)) {
            cout << "元素输入错误！请重新输入第 " << i+1 << " 个元素：";
            clearInput();
        }
        seq.set(start + i, val);
    }

    cout << "\n✅ 序列创建成功！" << endl;
    seq.print();
    return seq;
}

void singleSeqMenu(Seq& seq) {
    int choice;
    while (true) {
        cout << "\n===== 单序列操作菜单 =====" << endl;
        cout << "1. 前补零    2. 后补零    3. 延迟操作" << endl;
        cout << "4. 提前操作  5. 反转序列  6. 上采样" << endl;
        cout << "7. 下采样    8. 差分操作  9. 累加操作" << endl;
        cout << "10. 按索引读取元素  11. 按索引写入元素  0. 返回主菜单" << endl;
        cout << "请选择操作（输入数字）：";
        
        if (!(cin >> choice) || choice < 0 || choice > 11) {
            cout << "输入错误！请输入 0-11 之间的数字～" << endl;
            clearInput();
            continue;
        }

        int param;
        switch (choice) {
            case 1:
                cout << "请输入前补零的个数：";
                while (!(cin >> param) || param < 0) {
                    cout << "输入错误！请输入非负整数：";
                    clearInput();
                }
                seq.prependZero(param);
                break;
            case 2:
                cout << "请输入后补零的个数：";
                while (!(cin >> param) || param < 0) {
                    cout << "输入错误！请输入非负整数：";
                    clearInput();
                }
                seq.appendZero(param);
                break;
            case 3:
                cout << "请输入延迟步数（正整数）：";
                while (!(cin >> param) || param < 0) {
                    cout << "输入错误！请输入非负整数：";
                    clearInput();
                }
                seq.delay(param);
                break;
            case 4:
                cout << "请输入提前步数（正整数）：";
                while (!(cin >> param) || param < 0) {
                    cout << "输入错误！请输入非负整数：";
                    clearInput();
                }
                seq.advance(param);
                break;
            case 5:
                seq.reverse();
                cout << "✅ 序列已反转" << endl;
                break;
            case 6:
                seq.upsample();
                cout << "✅ 序列已上采样（每个元素后插零）" << endl;
                break;
            case 7:
                seq.downsample();
                cout << "✅ 序列已下采样（删除插入的零）" << endl;
                break;
            case 8:
                seq.diff();
                cout << "✅ 序列已执行差分操作" << endl;
                break;
            case 9:
                seq.accumulate();
                cout << "✅ 序列已执行累加操作" << endl;
                break;
            case 10:
                readElemByIndex(seq);
                continue;
            case 11:
                writeElemByIndex(seq);
                continue;
            case 0:
                return;
        }

        cout << "\n📊 操作后序列：" << endl;
        seq.print();
    }
}

void multiSeqMenu() {
    cout << "\n===== 多序列操作（需输入两个序列） =====" << endl;
    Seq seq1 = inputSeq();
    Seq seq2 = inputSeq();

    int choice;
    while (true) {
        cout << "\n===== 多序列操作菜单 =====" << endl;
        cout << "1. 序列加法    2. 序列乘法    3. 线性卷积" << endl;
        cout << "4. 滑动窗口相似性    5. 归一化相似性" << endl;
        cout << "0. 返回主菜单" << endl;
        cout << "请选择操作（输入数字）：";
        
        if (!(cin >> choice) || choice < 0 || choice > 5) {
            cout << "输入错误！请输入 0-5 之间的数字～" << endl;
            clearInput();
            continue;
        }

        int winSize;
        Seq res;
        double sim;
        switch (choice) {
            case 1:
                res = seq1.add(seq2);
                cout << "\n📊 序列1 + 序列2 结果：" << endl;
                res.print();
                break;
            case 2:
                res = seq1.multiply(seq2);
                cout << "\n📊 序列1 × 序列2 结果：" << endl;
                res.print();
                break;
            case 3:
                res = seq1.conv(seq2);
                cout << "\n📊 序列1 与 序列2 线性卷积结果：" << endl;
                res.print();
                break;
            case 4:
                cout << "请输入窗口大小（正整数）：";
                while (!(cin >> winSize) || winSize <= 0) {
                    cout << "输入错误！请输入正整数：";
                    clearInput();
                }
                sim = seq1.similarity(seq2, winSize);
                cout << "\n📊 滑动窗口相似性（窗口大小" << winSize << "）：" << sim << endl;
                break;
            case 5:
                cout << "请输入窗口大小（正整数）：";
                while (!(cin >> winSize) || winSize <= 0) {
                    cout << "输入错误！请输入正整数：";
                    clearInput();
                }
                sim = seq1.normalizedSimilarity(seq2, winSize);
                cout << "\n📊 归一化相似性（窗口大小" << winSize << "）：" << sim << endl;
                break;
            case 0:
                return;
        }
    }
}