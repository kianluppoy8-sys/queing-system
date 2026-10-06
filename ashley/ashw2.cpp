#include <iostream>
#include <string>
using namespace std;

int main() {
   string ticketsnum[3] = {"D001", "D002", "D003"};
   
   for (int i = 0; i < 3; i++) {
   
   cout << "Position " << (i + 1) << ": " << ticketsnum[i] << "\n";
   }
    return 0;
}
