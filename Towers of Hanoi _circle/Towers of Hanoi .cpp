#include <iostream>
using namespace std;

// 遞迴函式：把 n 個盤子從 from 移到 to，輔助柱是 aux
void hanoi(int n, char from, char aux, char to) {
    // 基底條件：只剩 1 個盤子，直接搬到目標柱
    if (n == 1) {
        cout << "Move disk 1 from " << from << " to " << to << endl;
    } else {
        // Step 1️⃣：先把上面 n-1 個盤子搬到輔助柱 aux
        hanoi(n - 1, from, to, aux);

        // Step 2️⃣：再把最大的第 n 號盤子搬到目標柱 to
        cout << "Move disk " << n << " from " << from << " to " << to << endl;

        // Step 3️⃣：最後把輔助柱上的 n-1 個盤子搬到目標柱 to
        hanoi(n - 1, aux, from, to);
    }
}

int main() {
    int n;
    cout << "Enter number of disks: ";
    cin >> n;

    // 呼叫遞迴解法，把 n 個盤子從 A → C，B 作為輔助
    hanoi(n, 'A', 'B', 'C');

    return 0;
}
