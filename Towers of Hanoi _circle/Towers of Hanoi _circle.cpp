#include <iostream>
#include <stack>   // 使用 stack 來模擬三根柱子
#include <cmath>   // pow() 計算 2^n
using namespace std;

// 移動盤子的輔助函式
// from: 出發柱名字
// to:   目標柱名字
// src:  出發柱的 stack
// dest: 目標柱的 stack
void moveDisk(char from, char to, stack<int> &src, stack<int> &dest) {
    // 如果出發柱空了，就只能把目標柱的盤子移到出發柱
    if (src.empty()) {
        cout << "Move disk " << dest.top() << " from " << to << " to " << from << endl;
        src.push(dest.top());
        dest.pop();
    } 
    // 如果目標柱空了，就把出發柱的盤子移過去
    else if (dest.empty()) {
        cout << "Move disk " << src.top() << " from " << from << " to " << to << endl;
        dest.push(src.top());
        src.pop();
    } 
    // 如果出發柱的盤子比目標柱大 → 只能把目標柱的盤子移回出發柱
    else if (src.top() > dest.top()) {
        cout << "Move disk " << dest.top() << " from " << to << " to " << from << endl;
        src.push(dest.top());
        dest.pop();
    } 
    // 如果出發柱的盤子比較小 → 正常移到目標柱
    else {
        cout << "Move disk " << src.top() << " from " << from << " to " << to << endl;
        dest.push(src.top());
        src.pop();
    }
}

// 非遞迴版本的河內塔
void iterativeHanoi(int n, char A, char B, char C) {
    stack<int> src, aux, dest; // src=A, aux=B, dest=C

    // 初始化，把 n 個盤子放到 A 柱 (大的在下，小的在上)
    for (int i = n; i >= 1; i--) src.push(i);

    // 總共需要 2^n - 1 步
    int totalMoves = pow(2, n) - 1;

    // 如果 n 是偶數 → 交換輔助柱 B 和目標柱 C
    // 這是因為最小盤的移動方向不同
    if (n % 2 == 0) swap(B, C);

    // 依序進行 totalMoves 步
    for (int i = 1; i <= totalMoves; i++) {
        if (i % 3 == 1) 
            moveDisk(A, C, src, dest); // 第 1,4,7,... 步：在 A 和 C 之間移動
        else if (i % 3 == 2) 
            moveDisk(A, B, src, aux);  // 第 2,5,8,... 步：在 A 和 B 之間移動
        else 
            moveDisk(B, C, aux, dest); // 第 3,6,9,... 步：在 B 和 C 之間移動
    }
}

int main() {
    int n;
    cout << "Enter number of disks: ";
    cin >> n;

    // 呼叫非遞迴河內塔演算法
    iterativeHanoi(n, 'A', 'B', 'C');

    return 0;
}
