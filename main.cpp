#include "seq.cpp"
#include <windows.h>
using namespace std;

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    cout << "========================================" << endl;
    cout << "          链表序列交互式操作程序          " << endl;
    cout << "========================================" << endl;
    cout << "支持功能：" << endl;
    cout << "1. 单序列操作：前后补零、延迟（提前）、反转、上下采样、差分、累加、按索引读写元素" << endl;
    cout << "2. 多序列操作：加法、乘法、卷积、相似性比对" << endl;
    cout << "========================================\n" << endl;

    int mainChoice;
    while (true) {
        cout << "===== 主菜单 =====" << endl;
        cout << "1. 单序列操作（输入一个序列）" << endl;
        cout << "2. 多序列操作（输入两个序列）" << endl;
        cout << "0. 退出程序" << endl;
        cout << "请选择功能（输入数字）：";
        
        if (!(cin >> mainChoice) || mainChoice < 0 || mainChoice > 2) {
            cout << "输入错误！请输入 0-2 之间的数字～" << endl;
            clearInput();
            continue;
        }

        switch (mainChoice) {
            case 1: {
                Seq seq = inputSeq();
                singleSeqMenu(seq);
                break;
            }
            case 2:
                multiSeqMenu();
                break;
            case 0:
                cout << "\n👋 程序已退出，感谢使用！" << endl;
                return 0;
        }
    }
}