#include <iostream>
using namespace std;

int main ()
{
     int n = 0;
     long long result = 1;
     cout << "Enter a positive integer: ";
     cin >> n;
 
     if (n < 0){
        cout << "Error! Factorial of a negative number doesn't exist." << endl;
     }
     for (int i=1;i <= n; i++){
        result = result * i;
     }
     cout << n <<"! =" << result << endl;
     return 0;
}